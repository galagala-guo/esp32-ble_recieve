#ifndef InputDivice_H
#define InputDivice_H

#include "CST816S.h"

//编码器设备引脚
#define ENCODER_UP 19 // 与上键共享 MY_KEY_UP
#define ENCODER_DOWN 20  // 与下键共享 MY_KEY_DOWN
//#define ENCODER_PRESS 18  // 与中键共享 MY_KEY_MID

//触摸屏输入设备
#define T_SCL 2
#define T_SDA 3
#define T_RST 4
#define T_IRQ 5

#define X_Axis 1
#define Y_Axis 2

#define accelerationTimeout 50 //加速超时时间
#define accelerationStep 2 //加速步进
#define maxAcceleration 8 //最大加速步进
#define resetTimeout 180/30 //加速重置时间


void key_init(void);
void direction_set(uint8_t set);
int8_t key_get(void);
void touch_init(void);
bool touch_get(void);
int get_touch_data(uint8_t Axis);
#endif