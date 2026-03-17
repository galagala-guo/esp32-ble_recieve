#include <Arduino.h>
#include "process.h"
/////////////////////////////变量区////////////////////////////////////////
TaskHandle_t lvglHandle;
////////////////////////////////////////////////////////////////////////////

void lvgl_task(void *pt);
void ble_task(void *pt);
void process_task(void *pt);
void battery_task(void *pt);


void setup()
{
  Serial.begin(115200); /* prepare for possible serial debug */
                          
  sleep_init();//睡眠初始化
  
  battery_init();//battery初始化

  ble_init(bleServerName);

  process_init();

  xTaskCreatePinnedToCore(lvgl_task, "lvgl_task", 1024 * 20, NULL, 2, &lvglHandle, 1);//创建lvgl任务
  ///////////////xTaskCreatePinnedToCore(lvgl_task, "lvgl_task", 1024 * 20, NULL, 2, NULL, 1);
  xTaskCreatePinnedToCore(process_task, "process_task", 1024 * 10, NULL, 3, NULL, 0);//创建集中处理任务
  xTaskCreatePinnedToCore(battery_task, "battery_task", 1024 * 2, NULL, 1, NULL, 0);//创建battery任务
  //xTaskCreatePinnedToCore(ble_task, "ble_task", 1024 * 10, NULL, 2, NULL, 0);//创建ble让任务

}
void loop()
{
    
}

// void ble_task(void *pt)
// {
//   while (1)
//   {
//     ble_connect();
//   }
// }

void lvgl_task(void *pt)
{
  while (1)
  {
    lv_timer_handler();
    vTaskDelay(30);
  }
}

void battery_task(void *pt)
{
  while (1)
  {
    battery_updata();
    vTaskDelay(500);
  }
}

void process_task(void *pt)
{
  while (1)
  {
    process();
  }
}