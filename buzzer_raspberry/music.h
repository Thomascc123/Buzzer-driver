#ifndef MUSIC_H
#define MUSIC_H

#include"gpio.h"
#include"time.h"

#define BUZZER_PIN_1 2

enum timeDivs{
  half, two_third, quarter
};

typedef enum timeDivs timeDivs;

enum note{
  C_1, C_D_1, D_1, D_E_1, E_1, F_1, F_G_1, G_1, G_A_1, A_B_1, A_1, B_1,
  C_2, C_D_2, D_2, D_E_2, E_2, F_2, F_G_2, G_2, G_A_2, A_B_2, A_2, B_2, 
  C_3, C_D_3, D_3, D_E_3, E_3, F_3, F_G_3, G_3, G_A_3, A_B_3, A_3, B_3, 
  C_4, C_D_4, D_4, D_E_4, E_4, F_4, F_G_4, G_4, G_A_4, A_B_4, A_4, B_4, 
  C_5, C_D_5, D_5, D_E_5, E_5, F_5, F_G_5, G_5, G_A_5, A_B_5, A_5, B_5,
  C_6, C_D_6, D_6, D_E_6, E_6, F_6, F_G_6, G_6, G_A_6, A_B_6, A_6, B_6,
  END
};

typedef enum note note;

struct playedNote{
  note tone;
  int time;
};

typedef struct playedNote playedNote;

struct song{
  int black;
  int white;
  int eight;
  timeDivs interval_division; 
  int silence;
  playedNote* songNotes; // lista de las notas con su duración
};

typedef struct song song;

extern song bomberman;

song init_bomberman();
int note_to_period(note note_index);
int time_division(int time, timeDivs division);
void play_song(song song, int buzzer_pin);
void play_note(int buzzer_pin, note note_to_play, int time_millis, timeDivs up_percentage);

#endif
