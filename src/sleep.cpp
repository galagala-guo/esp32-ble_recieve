#include <Arduino.h>
#include <sleep.h>
TimerHandle_t lightsleep_timer;
TimerHandle_t deepsleep_timer;
bool lightsleep_flag = 0;

void deepsleep()
{
    digitalWrite(GFX_BL, 0);
    gpio_hold_en(GFX_BL);
    gpio_deep_sleep_hold_en();
    vTaskDelay(100);
    esp_deep_sleep_start();
}

void lightsleepCallback(TimerHandle_t xTimer)
{
    xTimerStop(lightsleep_timer, portMAX_DELAY);
    xTimerStart(deepsleep_timer, portMAX_DELAY);
    lightsleep_flag = 1;
}

void deepsleepCallback(TimerHandle_t xTimer)
{
    deepsleep();
}

void sleep_init()
{
    gpio_hold_dis(GFX_BL);
    gpio_deep_sleep_hold_dis();

    // 创建lightsleep定时器
    lightsleep_timer = xTimerCreate(
        "LightSleepTimer", // 定时器名称
        60 * 1000,         // 超时时间
        pdFALSE,           // 单次定时器
        (void *)1,         // 定时器ID
        lightsleepCallback // 回调函数
    );
    // 创建deep sleep定时器
    deepsleep_timer = xTimerCreate(
        "DeepSleepTimer",
        90 * 1000,
        pdFALSE,
        (void *)2,
        deepsleepCallback);

    if (lightsleep_timer)
    {
        xTimerStart(lightsleep_timer, 0);
    }
}

void lightsleep_timer_reset(void)
{
    xTimerReset(lightsleep_timer, 0);
}

void lightsleep_timer_PeriodChange(uint8_t sleep_time)
{
    xTimerChangePeriod(lightsleep_timer, sleep_time * 1000, 0);
}

bool get_lightsleep_flag(void)
{
    return lightsleep_flag;
}

void lightsleep_flag_reset(void)
{
    lightsleep_flag = 0;
}

void deepsleep_timer_reset(void)
{
    xTimerReset(deepsleep_timer, 0);
}

void deepsleep_timer_stop(void)
{
    xTimerStop(deepsleep_timer, 0);
}