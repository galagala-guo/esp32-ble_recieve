#ifndef battery_H
#define battery_H

#define battery_QUEUE_LEN 5
#define CHARGE_PORT 17
#define BAT_PORT 10

enum BAT_DataType
{
    BAT_CHARGE = 1,
    BAT_FULL = 2,
    BAT_MID = 3,
    BAT_LOW = 4
};

struct BAT_DataPacket_t
{
  BAT_DataType DataID;
  //uint8_t data[4];
};


void battery_init();
void battery_updata();
QueueHandle_t GetQueuebattery();
#endif