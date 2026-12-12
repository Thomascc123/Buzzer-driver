#ifndef SINTAX_H
#define SINTAX_H

#include<unistd.h>
#include<fcntl.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include"file.h"
#include"music.h"

int get_song_fd(char* song_name);
int verify_song_sintax(char* song_name, song* new_song);	
note parse_note(const char *s);
#endif
