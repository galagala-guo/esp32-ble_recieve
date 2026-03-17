#include <Arduino.h>
#include <InputDivice.h>

CST816S Touch_Screen(T_SDA, T_SCL, T_RST, T_IRQ);
// data_struct touch_data;
int8_t Encoder_Direction = 1;

void key_init(void)
{
  pinMode(ENCODER_UP, INPUT_PULLUP);   // 与上键共享 MY_KEY_UP
  pinMode(ENCODER_DOWN, INPUT_PULLUP); // 与下键共享 MY_KEY_DOWN
}

void direction_set(uint8_t set)
{
  if (set)
  {
    Encoder_Direction = -1;
  }
  else
  {
    Encoder_Direction = 1;
  }
}

int8_t key_get(void)
{
  unsigned long time_diff = 0;
  unsigned long current_time = 0;
  static unsigned long last_time = 0;
  static uint8_t accelerationFactor = 0;
  static uint8_t timeoutCount = 0;
  static bool _is_AB_all_HIGH = false;       // 只读取双高电平后的第一个波形
  uint8_t _ch_a = digitalRead(ENCODER_UP);   // 先存再判断,避免刚好两次读的不一样
  uint8_t _ch_b = digitalRead(ENCODER_DOWN); // 因为这些值要多次使用

  if (_is_AB_all_HIGH) // 只读取双双高电平后的第一个波形
  {
    if (_ch_a == 0 && _ch_b == 1)
    {
      // timeoutCount = 0;
      current_time = millis();
      time_diff = current_time - last_time;
      if (time_diff < accelerationTimeout && accelerationFactor < maxAcceleration)
      {
        accelerationFactor += accelerationStep;
      }
      last_time = current_time;
      _is_AB_all_HIGH = false;       // 一格旋转只读取一次就够了
      return Encoder_Direction * accelerationFactor; // 直接返回,编码器顺时针
    }
    if (_ch_a == 1 && _ch_b == 0)
    {
      // timeoutCount = 0;
      current_time = millis();
      time_diff = current_time - last_time;
      if (time_diff < accelerationTimeout && accelerationFactor < maxAcceleration)
      {
        accelerationFactor += accelerationStep;
      }
      last_time = current_time;
      _is_AB_all_HIGH = false;        // 一格旋转只读取一次就够了
      return Encoder_Direction * accelerationFactor; // 直接返回,编码器顺时针
    }
    timeoutCount++;
    if (timeoutCount >= resetTimeout) // accelerationTimeout/LV_INDEV_DEF_READ_PERIOD
    {
      accelerationFactor = 1;
      timeoutCount = 0;
    }
  }
  else
  {
    if (_ch_a == 1 && _ch_b == 1)
    {
      _is_AB_all_HIGH = true; // 都是高电平后,无旋转,进入可读状态
    }
  }
  return 0;
}

void touch_init(void)
{
  Touch_Screen.begin();
}

bool touch_get(void)
{
  if (Touch_Screen.available())
  {
    return true;
  }
  else
  {
    return false;
  }
}

int get_touch_data(uint8_t Axis)
{
  if (Axis == X_Axis)
  {
    return Touch_Screen.data.x;
  }
  else if (Axis == Y_Axis)
  {
    return Touch_Screen.data.y;
  }
}