#ifndef sleep_h
#define sleep_h

#define GFX_BL GPIO_NUM_21 //屏幕背光

void deepsleep();
void sleep_init();
void lightsleep_timer_reset(void);
void lightsleep_timer_PeriodChange(uint8_t sleep_time);
bool get_lightsleep_flag(void);
void lightsleep_flag_reset(void);
void deepsleep_timer_reset(void);
void deepsleep_timer_stop(void);
#endif