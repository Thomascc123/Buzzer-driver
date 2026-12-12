#include"file.h"

int openFile(char* path, int mode){
	int file_descriptor = -1;
	
	if(mode == READ){
		file_descriptor = open(path,O_RDONLY);
	}else if(mode == WRITE){
		file_descriptor = open(path,O_WRONLY);
	}else if(mode == (READ|WRITE)){
		file_descriptor = open(path,O_RDWR);
	}else{
		printf("error, modo invalido.\n");
		return -1;
	}
	if (file_descriptor < 0){
		printf("Error al abrir el archivo %s",path); 
		return -1; 
	}
	return file_descriptor;
}

