#include <Arduino.h>
#include <Display.h>

// static QueueHandle_t g_xQueueEncoder;

Arduino_DataBus *QSPI_Bus = new Arduino_ESP32QSPI(QSPI_CS, QSPI_SCK, QSPI_MOSI, QSPI_MISO, QSPI_WP, QSPI_HD, false);
Arduino_GFX *ST77916_gfx = new Arduino_ST77916(QSPI_Bus, GFX_RST, 0, true, SCREEN_WIDTH, SCREEN_HIGHT);

static lv_disp_draw_buf_t draw_buf;

static lv_color_t *disp_draw_buf = (lv_color_t *)heap_caps_malloc(BUF_PIXELS * 2, MALLOC_CAP_8BIT);

// 编码器设备
static lv_indev_drv_t encoder_drv; // 创建结构体变量

// 触摸屏设备
// CST816S Touch_Screen(T_SDA, T_SCL, T_RST, T_IRQ);
static lv_indev_drv_t touch_drv; // 创建结构体变量

//* Display flushing  显示刷新的执行
void my_disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p)
{
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);
    ST77916_gfx->startWrite();
    ST77916_gfx->draw16bitRGBBitmap(area->x1, area->y1, (uint16_t *)&color_p->full, w, h);
    ST77916_gfx->endWrite();
    lv_disp_flush_ready(disp_drv);
}

static void encoder_read(lv_indev_drv_t *indev_drv, lv_indev_data_t *data)
{
    int8_t Encoder_diff;
    Encoder_diff = key_get();
    if (get_lightsleep_flag())
    {
        digitalWrite(GFX_BL, 1);
        lightsleep_flag_reset();
        lightsleep_timer_reset();
        deepsleep_timer_reset();
        deepsleep_timer_stop();
    }
    else
    {
        if (Encoder_diff != 0)
        {
            lightsleep_timer_reset();
            // 触发ui_event_volumearc函数
            lv_event_send(ui_volumearc, LV_EVENT_VALUE_CHANGED, &Encoder_diff);
        }
    }
}

static void touch_read(lv_indev_drv_t *indev_drv, lv_indev_data_t *data)
{
    static bool touch_state_last = LV_INDEV_STATE_RELEASED;
    if (get_lightsleep_flag())
    {
        if (touch_get())
        {
            digitalWrite(GFX_BL, 1);
            lightsleep_flag_reset();
            lightsleep_timer_reset();
            deepsleep_timer_reset();
            deepsleep_timer_stop();
        }
    }
    else
    {
        if (touch_get())
        {
            lightsleep_timer_reset();
            data->point.x = get_touch_data(X_Axis);
            data->point.y = get_touch_data(Y_Axis);
            data->state = LV_INDEV_STATE_PRESSED;
            touch_state_last = LV_INDEV_STATE_PRESSED;
        }
        else if (touch_state_last == LV_INDEV_STATE_PRESSED)
        {
            data->state = LV_INDEV_STATE_RELEASED;
            touch_state_last = LV_INDEV_STATE_RELEASED;
        }
    }
}

void Screen_init(void)
{
    pinMode(GFX_BL, OUTPUT);
    ST77916_gfx->begin();        // gfx init
    ST77916_gfx->setRotation(0); //[横屏设置2-2] 设置为1*90或3*90   2是180度  上下颠倒
    ST77916_gfx->fillScreen(RGB565_BLACK);
    digitalWrite(GFX_BL, 1);
}

void Display_init(void)
{
    Screen_init();
    lv_init();

    key_init(); //! 编码器和按键初始化 pin设置为输入
    // g_xQueueEncoder = xQueueCreate(ENCODER_QUEUE_LEN, sizeof(int8_t));
    // Touch_Screen.begin();
    touch_init();
    lv_disp_draw_buf_init(&draw_buf, disp_draw_buf, NULL, BUF_PIXELS);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = SCREEN_WIDTH;
    disp_drv.ver_res = SCREEN_HIGHT;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);

    // Initialize the input device,编码器（圆环）设备
    lv_indev_drv_init(&encoder_drv);
    encoder_drv.type = LV_INDEV_TYPE_ENCODER; // 编码器模式驱动按键更好用
    encoder_drv.read_cb = encoder_read;       // 回调函数：通过这个函数读取输入设备的值
    lv_indev_drv_register(&encoder_drv);      // 返回的指针保留为全局变量设置group要用到
    // indev_encoder = lv_indev_drv_register(&encoder_drv); // 返回的指针保留为全局变量设置group要用到

    // Initialize the input device,触摸屏设备
    lv_indev_drv_init(&touch_drv);
    touch_drv.type = LV_INDEV_TYPE_POINTER;
    touch_drv.read_cb = touch_read; // 回调函数：通过这个函数读取输入设备的值
    lv_indev_drv_register(&touch_drv);
}

// QueueHandle_t GetQueueEncoder(void)
// {
//     return g_xQueueEncoder;
// }