#ifndef GPIO_H
#define GPIO_H

#include<stdio.h>    
#include<fcntl.h>   
#include<sys/mman.h> 
#include<unistd.h> 
#include"file.h"

#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1

extern unsigned int* gpio;

int init_gpio();
void pinMode(int pin_number, int mode);
int digitalRead(int pin_number);
void digitalWrite(int pin_number, int digital_value);

#endif
