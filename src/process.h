#ifndef process_h
#define process_h

#include "battery.h"
#include "ble.h"
#include "Display.h"

#define PROCESS_QUEUE_LEN (UIEVENT_QUEUE_LEN + bleReceive_QUEUE_LEN + battery_QUEUE_LEN)

void process_init(void);
void process(void);

#endif