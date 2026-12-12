#ifndef FILE_H
#define FILE_H

#include <stdio.h>    
#include <fcntl.h>   
#include <unistd.h> 

enum file_modes{
	READ=1, WRITE=2 
};

typedef enum file_modes file_modes;

int openFile(char* path, int mode);

#endif
