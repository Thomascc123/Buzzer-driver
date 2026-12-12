#include"time.h"
#include<stdio.h>

struct timespec time_sleep, remaining_time;

void delay(int milli_seconds){
	time_sleep.tv_sec = (int)milli_seconds / 1000;
	time_sleep.tv_nsec = (unsigned int)((int)milli_seconds*1000000)%1000000000;

	nanosleep(&time_sleep,&remaining_time);
}

void delayMicroseconds(int micro_seconds){
	time_sleep.tv_sec = (int)micro_seconds / 1000000;
	time_sleep.tv_nsec = (unsigned int)(micro_seconds*1000)%1000000000;

	nanosleep(&time_sleep,&remaining_time);
}

int millis(){
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (int)((int)ts.tv_sec * 1000 + (int)ts.tv_nsec / 1000000);
}
