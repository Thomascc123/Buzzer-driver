#ifndef TIME_H
#define TIME_H
#include<time.h>

extern struct timespec time_sleep, remaining_time;

void delay(int milli_seconds);
void delayMicroseconds(int micro_seconds);
int millis();

#endif
