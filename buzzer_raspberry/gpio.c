#include"gpio.h"    

unsigned int* gpio;

int init_gpio(){
	int fdgpio=openFile("/dev/gpiomem",READ|WRITE);
	if (fdgpio<0){  
		return -1; 
	}

	gpio=(unsigned int *)mmap(0, 4096, PROT_READ+PROT_WRITE, MAP_SHARED, fdgpio, 0);
	close(fdgpio);
	
	return 0;
}

void pinMode(int pin_number, int mode){
	if(mode != INPUT && mode != OUTPUT){
		printf("error, seleccione el modo INPUT u OUTPUT. \n");
	}else if(pin_number < 1 || pin_number > 27){
		printf("seleccione un pin valido. \n");
	}else{
		int register_offset = 0;	//accediendo al registro GPFSEL0
		if(pin_number > 9 && pin_number < 20){	
			register_offset = 1;	// accediendo al registro GPFSEL1
		}else if(pin_number>19 && pin_number < 30){
			register_offset = 2;	// accediendo al registro GPFSEL2
		}
		int octal_offset = (pin_number - (10*register_offset))*3;

		gpio[register_offset] = (gpio[register_offset]&(~(7<<octal_offset)))|(mode<<octal_offset); // cambiando solo los 3 bits del modo											   // del pin en su respectivo registro
	}
}

int digitalRead(int pin_number){
	if(pin_number < 0 || pin_number > 27){
		printf("erorr seleccione un pin valido.\n");
	}else{
		return (gpio[13]>>pin_number)&1;//Accediendo al registro GPLEV0
	}
}

void digitalWrite(int pin_number, int digital_value){
	if(pin_number < 0 || pin_number > 27){
		printf("erorr seleccione un pin valido.\n");
	}else if(digital_value == HIGH){ // accede al registro GPSET0
		gpio[7] = gpio[7]|(1<<pin_number);
	}else if(digital_value == LOW){ // accede al registro GPLR0
		gpio[10] = gpio[10]|(1<<pin_number);
	}else{
		printf("Error, seleccione un valor valido HIGH o LOW.\n");
	}
}
