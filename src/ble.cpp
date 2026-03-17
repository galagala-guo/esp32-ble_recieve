#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <ble.h>

BLEService *pService = nullptr;

BLECharacteristic *pTemperatureCharacteristic;
BLECharacteristic *pVoltageCharacteristic;
BLECharacteristic *pAudioFFTCharacteristic;
BLECharacteristic *pAudioVolumeCharacteristic;

static QueueHandle_t g_xQueueblesend;
static QueueHandle_t g_xQueueblereceive;

bool deviceConnected = false;
// 回调函数：连接状态变化
class MyServerCallbacks : public BLEServerCallbacks
{
    void onConnect(BLEServer *pServer)
    {
        deviceConnected = true;
        Serial.println("设备已连接");
    }

    void onDisconnect(BLEServer *pServer)
    {
        if (pServer)
        {
            vTaskDelay(200);
            BLEDevice::startAdvertising();
        }
        deviceConnected = false;
        Serial.println("设备已断开连接");
    }
};

// 特征回调函数
class CharacteristicCallbacks : public BLECharacteristicCallbacks
{
private:
    String characteristicName;

public:
    CharacteristicCallbacks(String name) : characteristicName(name) {}

    void onWrite(BLECharacteristic *pCharacteristic)
    {

        // std::string value = pCharacteristic->getValue();
        uint8_t *pdata = pCharacteristic->getData();
        uint8_t length = pCharacteristic->getLength();
        if (length > 0)
        {
            processReceivedData(characteristicName, pdata, length);
        }
    }

private:
    void processReceivedData(String charName, uint8_t *pdata, uint8_t length)
    {
        BLE_DataPacket_t BLE_DataPacket;
        for (int i = 0; i < length; i++)
        {
            BLE_DataPacket.data[i] = pdata[i];
        }
        // 根据特征处理不同数据
        if (charName == CHAR_TEMPERATURE_UUID)
        {
            // 处理A数据
            BLE_DataPacket.BleState = deviceConnected;
            BLE_DataPacket.DataID = TYPE_TEMPERATURE;
            xQueueSend(g_xQueueblereceive, &BLE_DataPacket, 0);
        }
        else if (charName == CHAR_VOLTAGE_UUID)
        {
            // 处理B数据
            BLE_DataPacket.BleState = deviceConnected;
            BLE_DataPacket.DataID = TYPE_VOLTAGE;
            xQueueSend(g_xQueueblereceive, &BLE_DataPacket, 0);
        }
        else if (charName == CHAR_AUDIO_FFT_UUID)
        {
            // 处理C数据
            BLE_DataPacket.BleState = deviceConnected;
            BLE_DataPacket.DataID = TYPE_AUDIO_FFT;
            xQueueSend(g_xQueueblereceive, &BLE_DataPacket, 0);
        }
    }
};

void ble_init(std::string server_name)
{
    g_xQueueblesend = xQueueCreate(bleSend_QUEUE_LEN, sizeof(BLE_DataPacket_t));
    g_xQueueblereceive = xQueueCreate(bleReceive_QUEUE_LEN, sizeof(BLE_DataPacket_t));
    // 初始化BLE设备
    BLEDevice::init(server_name);
    // 创建BLE服务器
    BLEServer *pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());
    // 创建BLE服务
    pService = pServer->createService(SERVICE_UUID);

    // 创建特征A（客户端写入，服务端接收）
    pTemperatureCharacteristic = pService->createCharacteristic(
        CHAR_TEMPERATURE_UUID,
        BLECharacteristic::PROPERTY_WRITE);
    pTemperatureCharacteristic->setCallbacks(new CharacteristicCallbacks(CHAR_TEMPERATURE_UUID));

    // 创建特征B（客户端写入，服务端接收）
    pVoltageCharacteristic = pService->createCharacteristic(
        CHAR_VOLTAGE_UUID,
        BLECharacteristic::PROPERTY_WRITE);
    pVoltageCharacteristic->setCallbacks(new CharacteristicCallbacks(CHAR_VOLTAGE_UUID));

    // 创建特征C（客户端写入，服务端接收）
    pAudioFFTCharacteristic = pService->createCharacteristic(
        CHAR_AUDIO_FFT_UUID,
        BLECharacteristic::PROPERTY_WRITE);
    pAudioFFTCharacteristic->setCallbacks(new CharacteristicCallbacks(CHAR_AUDIO_FFT_UUID));

    // 创建特征D（服务端可写、可读、可通知，客户端接收）
    pAudioVolumeCharacteristic = pService->createCharacteristic(
        CHAR_AUDIO_VOLUME_UUID,
        BLECharacteristic::PROPERTY_NOTIFY);

    // 添加描述符
    pAudioVolumeCharacteristic->addDescriptor(new BLE2902());

    // 启动服务
    pService->start();

    // 开始广播
    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->setScanResponse(true);
    BLEDevice::startAdvertising();
}

void ble_send(BLE_DataPacket_t datapcket,const char *uuid)
{
    BLECharacteristic *pCharacteristic = nullptr;
    if (datapcket.BleState)
    {
        pCharacteristic = pService->getCharacteristic(uuid);
        pCharacteristic->setValue(datapcket.data,sizeof(datapcket.data));
        pCharacteristic->notify();
    }
}

QueueHandle_t GetQueueblesend(void)
{
    return g_xQueueblesend;
}

QueueHandle_t GetQueueblereceive(void)
{
    return g_xQueueblesend;
}