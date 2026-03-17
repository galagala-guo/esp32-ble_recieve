#ifndef Display_H
#define Display_H

#include <InputDivice.h>
#include <Arduino_GFX_Library.h>
#include <sleep.h>
#include "D:\arduino project\rtos_1.8inch_st77916_touch2\src\UI_Resources\ui.h"

//QSPI引脚
#define QSPI_CS 39
#define QSPI_SCK 40
#define QSPI_MOSI 38
#define QSPI_MISO 37
#define QSPI_WP 36
#define QSPI_HD 35

#define GFX_RST 34 //屏幕重启
//#define GFX_BL 35 //屏幕背光
#define GFX_TE 33 //屏幕防撕裂

#define SCREEN_WIDTH 360 //屏幕宽
#define SCREEN_HIGHT 360//屏幕高

#define BUF_PIXELS SCREEN_WIDTH*SCREEN_HIGHT/20 //屏幕刷新缓冲数组

//#define ENCODER_QUEUE_LEN 4


void Display_init(void);
//QueueHandle_t GetQueueEncoder(void);


#endif