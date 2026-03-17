#include "Arduino.h"
#include "process.h"

static QueueSetHandle_t g_xQueueSetProcess;

static QueueHandle_t g_xQueueBlereceive;
static QueueHandle_t g_xQueuebattery;
static QueueHandle_t g_xQueueUiEvent;

bool Temper_Unit;
int16_t Temperature;

void ProcessBleReceiveData(void)
{
    struct BLE_DataPacket_t BLE_DataPacket;
    xQueueReceive(g_xQueueBlereceive, &BLE_DataPacket, 0);
    if (screen_id == 1)
    {
        switch (BLE_DataPacket.DataID)
        {
        case TYPE_TEMPERATURE:
            memcpy(&Temperature, BLE_DataPacket.data, sizeof(int16_t));
            if (Temper_Unit)
            {
                lv_label_set_text_fmt(ui_tnumber, "%.2f C", Temperature + 273.15);
            }
            else
            {
                lv_label_set_text_fmt(ui_tnumber, "%.2f C", Temperature);
            }
            break;
        case TYPE_VOLTAGE:
            break;
        default:
            break;
        }
    }
    else if (screen_id == 6)
    {
        if (BLE_DataPacket.DataID == TYPE_VOLTAGE)
        {
        }
    }
    else if (screen_id == 7)
    {
        if (BLE_DataPacket.DataID == TYPE_AUDIO_FFT)
        {
        }
    }
}

void ProcessBatteryData(void)
{
    struct BAT_DataPacket_t BAT_DataPacket;
    xQueueReceive(g_xQueuebattery, &BAT_DataPacket, 0);
    switch (BAT_DataPacket.DataID)
    {
    case BAT_CHARGE:
        lv_img_set_src(ui_battery, &ui_img_batcharge_png);
        break;
    case BAT_FULL:
        lv_img_set_src(ui_battery, &ui_img_batfull_png);
        break;
    case BAT_MID:
        lv_img_set_src(ui_battery, &ui_img_batmid_png);
        break;
    case BAT_LOW:
        lv_img_set_src(ui_battery, &ui_img_batlow_png);
        break;
    default:
        break;
    }
}

void ProcessUiEventData(void)
{
    struct UI_DataPacket_t UI_DataPacket;
    xQueueReceive(g_xQueueBlereceive, &UI_DataPacket, 0);
    switch (UI_DataPacket.DataID)
    {
    case VolumeSet:
        // ble发送到client端
        BLE_DataPacket_t BLE_DataPacket;
        BLE_DataPacket.data[0] = UI_DataPacket.data[0];
        ble_send(BLE_DataPacket, CHAR_AUDIO_VOLUME_UUID);
        break;
    case Close:
        // 关机
        deepsleep();
        break;
    case SleepSet:
        // 重置定时器设定时间
        lightsleep_timer_PeriodChange(UI_DataPacket.data[0]);
        break;
    case TemperSet:
        Temper_Unit = UI_DataPacket.data[0];
        if (Temper_Unit)
        {
            lv_label_set_text_fmt(ui_tnumber, "%.2f C", Temperature + 273.15);
        }
        else
        {
            lv_label_set_text_fmt(ui_tnumber, "%.2f C", Temperature);
        }
        break;
    case ClockwiseSet:
        direction_set(UI_DataPacket.data[0]);
        break;
    default:
        break;
    }
}

void process_init()
{

    g_xQueueSetProcess = xQueueCreateSet(PROCESS_QUEUE_LEN);

    g_xQueueBlereceive = GetQueueblereceive();
    g_xQueuebattery = GetQueuebattery();
    g_xQueueUiEvent = GetQueueUiEvent();

    xQueueAddToSet(g_xQueueBlereceive, g_xQueueSetProcess);
    xQueueAddToSet(g_xQueuebattery, g_xQueueSetProcess);
    xQueueAddToSet(g_xQueueUiEvent, g_xQueueSetProcess);
}

void process(void)
{
    QueueSetMemberHandle_t xQueueHandle;
    while (1)
    {
        xQueueHandle = xQueueSelectFromSet(g_xQueueSetProcess, portMAX_DELAY);
        if (xQueueHandle)
        {
            if (xQueueHandle == g_xQueueBlereceive)
            {
                ProcessBleReceiveData();
            }
            else if (xQueueHandle == g_xQueuebattery)
            {
                ProcessBatteryData();
            }
            else if (xQueueHandle == g_xQueueUiEvent)
            {
                ProcessUiEventData();
            }
        }
    }
}