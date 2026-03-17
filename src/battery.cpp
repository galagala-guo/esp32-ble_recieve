#include "Arduino.h"
#include "battery.h"

static QueueHandle_t g_xQueuebattery;

void battery_init()
{
    // pinMode(CHARGE, INPUT_PULLUP);

    pinMode(BAT_PORT, INPUT);
    analogReadResolution(12); // 设置12位adc分辨率
    g_xQueuebattery = xQueueCreate(battery_QUEUE_LEN, sizeof(BAT_DataPacket_t));
}

void battery_updata()
{
    struct BAT_DataPacket_t BAT_DataPacket;
    float bat_voltage = 0, voltage = 0;

    if (digitalRead(CHARGE_PORT))
    {
        BAT_DataPacket.DataID = BAT_CHARGE;
    }
    else
    {
        for (int i = 0; i < 20; i++)
        {
            voltage = analogRead(BAT_PORT) * 3.3 / 4095;
            bat_voltage = bat_voltage + voltage / 150 * 197;
            vTaskDelay(25);
        }
        bat_voltage = bat_voltage / 20;
        if (bat_voltage > 3.9)
        {
            BAT_DataPacket.DataID = BAT_FULL;
        }
        else if (bat_voltage > 3.6)
        {
            BAT_DataPacket.DataID = BAT_MID;
        }
        else
        {
            BAT_DataPacket.DataID = BAT_LOW;
        }
    }
    xQueueSend(g_xQueuebattery, &BAT_DataPacket, 0);
}

QueueHandle_t GetQueuebattery(void)
{
    return g_xQueuebattery;
}