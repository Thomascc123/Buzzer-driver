#include"music.h"
#include"time.h"
#include"gpio.h"
#include"sintax.h"
#include<stdlib.h>

song bomberman_song;

int main(){
	song* new_song = malloc(sizeof(song));
	
	verify_song_sintax("bomberman.txt", new_song);	
	init_gpio();

	printf("negra: %d\n", new_song->black);
	printf("silencio: %d\n", new_song->silence);	
	printf("intervalo: %d\n", new_song->interval_division);	

	printf("nota1: %d\n", new_song->songNotes[0].tone);	
	printf("nota1: %d\n", new_song->songNotes[0].time);	
	printf("nota2: %d\n", new_song->songNotes[1].tone);	
	printf("nota2: %d\n", new_song->songNotes[1].time);	

	bomberman_song = init_bomberman();
	pinMode(23, OUTPUT);
	
	for(int i=0; i<1024; i++){
		play_song(*new_song, 23);
		play_song(bomberman_song, 23);
		delay(100);
	}
	return 0;
}
