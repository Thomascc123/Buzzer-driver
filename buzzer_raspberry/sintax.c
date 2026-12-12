#include"sintax.h"

const char* SONG_PATH = "./songs/"; 

int get_song_fd(char* song_name){
	char full_path[1024] = "";
	strcat(full_path, SONG_PATH);
	strcat(full_path, song_name);
	int song_file = openFile(full_path, READ);
	if(song_file <0){
		return -1;
	}
	return song_file;
}

int verify_song_sintax(char* song_name, song* new_song){	
	int song_file = get_song_fd(song_name);
	if(song_file<0){
		return -1;
	}

	char string_buffer[1024] = {0};
	printf("%s",string_buffer);

	int ended_file = 0;
	int i=0; // current_byte
	int current_state = 0;
	int sub_state = 0;
	int lexemes_lenght = 0;
	char* buffer_lexeme = malloc(sizeof(char));
	playedNote* aux_note;

	int notes=0;

	while(ended_file == 0){
		if(i%1024 == 0){
			read(song_file, string_buffer, 1024);
		}if(string_buffer[i] == ' '){
			i++;
		}else{
			switch(current_state){
				case 0:
					
					// primera fila del archivo
					switch(sub_state){
						case 0:
							if(string_buffer[i] != 'b'){
								printf("error, se esperaba una 'b'");
								return -1;
							}
							sub_state++;
							break;
						case 1:
							if(string_buffer[i] != '='){
								printf("error, se esperaba un '='");
								return -1;
							}
							sub_state++;
							break;
						case 2:
							if(string_buffer[i] == '0'){
								// skip 0
							}else if(string_buffer[i] > '0' && string_buffer[i] <= '9'){
								lexemes_lenght++;
								buffer_lexeme = realloc(buffer_lexeme, sizeof(char)*lexemes_lenght);
								buffer_lexeme[lexemes_lenght - 1] = string_buffer[i];
								sub_state++;
							}else{
								printf("error, se esperaba un caracter numerico");
								return -1;
							}
							break;
						case 3:
							if(string_buffer[i] >= '0' && string_buffer[i] <= '9' && lexemes_lenght <= 9){
								lexemes_lenght++;
								buffer_lexeme = realloc(buffer_lexeme, sizeof(char)*lexemes_lenght);
								buffer_lexeme[lexemes_lenght - 1] = string_buffer[i];
							}else if(string_buffer[i] == '\n'){
								new_song->black = atoi(buffer_lexeme);
								free(buffer_lexeme);
								buffer_lexeme = malloc(sizeof(char));
								lexemes_lenght = 0;
								sub_state = 0;
								current_state++;
							}else if(lexemes_lenght > 9){
								printf("error, numero demasiado grande para la duración de la negra");
								return -1;
							}else{
								printf("error, se esperaba un caracter numerico o salto de linea");
								return -1;
							}
							break;

					}

					break;

				// segunda fila del archivo
				case 1:
					switch(sub_state){
						case 0:
							if(string_buffer[i] != 's'){
								printf("error, se esperaba una 's'");
								return -1;
							}
							sub_state++;
							break;
						case 1:
							if(string_buffer[i] != '='){
								printf("error, se esperaba un '='");
								return -1;
							}
							sub_state++;
							break;
						case 2:
							if(string_buffer[i] == '0'){
								// skip 0
							}else if(string_buffer[i] > '0' && string_buffer[i] <= '9'){
								lexemes_lenght++;
								buffer_lexeme = realloc(buffer_lexeme, sizeof(char)*lexemes_lenght);
								buffer_lexeme[lexemes_lenght - 1] = string_buffer[i];	
								sub_state++;
							}else{
								printf("error, se esperaba un caracter numerico");
								return -1;
							}
							break;
						case 3:
							if(string_buffer[i] >= '0' && string_buffer[i] <= '9' && lexemes_lenght <= 9){
								lexemes_lenght++;
								buffer_lexeme = realloc(buffer_lexeme, sizeof(char)*lexemes_lenght);
								buffer_lexeme[lexemes_lenght - 1] = string_buffer[i];
							}else if(string_buffer[i] == '\n'){
								new_song->silence = atoi(buffer_lexeme);
								free(buffer_lexeme);
								buffer_lexeme = malloc(sizeof(char));
								lexemes_lenght = 0;
								sub_state = 0;
								current_state++;
							}else if(lexemes_lenght > 9){
								printf("error, numero demasiado grande para la duracion del silencio");
								return -1;
							}else{
								printf("error, se esperaba un caracter numerico o salto de linea");
								return -1;
							}
							break;
					}

					break;
				case 2:

					// tercera fila del archivo


					switch(sub_state){
						case 0:
							if(string_buffer[i] != 'd'){
								printf("error, se esperaba una 'd'");
								return -1;
							}
							sub_state++;
							break;
						case 1:
							if(string_buffer[i] != '='){
								printf("error, se esperaba un '='");
								return -1;
							}
							sub_state++;
							break;
						case 2:
							if(string_buffer[i] == '2'){
								new_song->interval_division = half;
							}else if(string_buffer[i] == '3'){
								new_song->interval_division = two_third;
							}else if(string_buffer[i] == '4'){
								new_song->interval_division = quarter;
							}else{
								printf("error, se esperaba un valor de '2', '3' o '4'");
								return -1;
							}
							sub_state++;
							break;
						case 3:
							if(string_buffer[i] == '\n'){
								sub_state = 0;
								current_state++;
							}else{
								printf("error, se esperaba un salto de linea");
								return -1;
							}
							break;
					}

					break;

				case 3:
					while(string_buffer[i] == '\n'){
						i++;
					}

					// leer las notas
					switch(sub_state){
						case 0:
							if(string_buffer[i] >= 'A' && string_buffer[i] <= 'G'){
								sub_state++;	
								lexemes_lenght++;
								buffer_lexeme = realloc(buffer_lexeme, sizeof(char)*lexemes_lenght);
								buffer_lexeme[lexemes_lenght - 1] = string_buffer[i];
							}else{
								printf("error, se esperaba el valor de una nota musical A-G");
								return -1;
							}
							break;
						case 1:
							if(string_buffer[i] >= 'A' && string_buffer[i] <= 'G'){
								sub_state++;	
								lexemes_lenght++;
								buffer_lexeme = realloc(buffer_lexeme, sizeof(char)*lexemes_lenght);
								buffer_lexeme[lexemes_lenght - 1] = string_buffer[i];	
							}else if(string_buffer[i] >= '1' && string_buffer[i] <= '6'){
								sub_state+=2;	
								lexemes_lenght++;
								buffer_lexeme = realloc(buffer_lexeme, sizeof(char)*lexemes_lenght);
								buffer_lexeme[lexemes_lenght - 1] = string_buffer[i];	
							}else{
								printf("error,  se esperaba un numero dentro de las octavas o una nota musical");
								return -1;
							}
							break;
						case 2:
							if(string_buffer[i] >= '1' && string_buffer[i] <= '6'){
								sub_state++;	
								lexemes_lenght++;
								buffer_lexeme = realloc(buffer_lexeme, sizeof(char)*lexemes_lenght);
								buffer_lexeme[lexemes_lenght - 1] = string_buffer[i];
							}else{
								printf("error, se esperaba un numero dentro de las octavas '1-6'");
								return -1;
							}
							break;
						case 3:
							if(string_buffer[i] == ','){
								sub_state++;	
							}else{
								printf("error, se esperaba una ','\n");
								return -1;
							}
							break;
							
						case 4:
							if(string_buffer[i] == 'b' || string_buffer[i] == 'w' || string_buffer[i] == 'e'){
								int note_duration = new_song->black;
								switch(string_buffer[i]){
									case 'w':
										note_duration = note_duration << 1;
										break;
									case 'e':
										note_duration = note_duration >> 1;
										break;
								}

								aux_note = (playedNote *)malloc(sizeof(playedNote));
								aux_note->tone = parse_note(buffer_lexeme); 
								aux_note->time = note_duration;
								notes++;
								new_song->songNotes = realloc(new_song->songNotes, sizeof(playedNote)*notes);
								new_song->songNotes[notes-1] = *aux_note;

								free(buffer_lexeme);
								lexemes_lenght = 0;
								buffer_lexeme = malloc(sizeof(char));
								
								sub_state++;
							}else{
								printf("error, se esperaba la duración de la nota, 'b','w' o 'e'\n");
								return -1;
							}
							break;

						case 5:
							if(string_buffer[i] == '.'){
								aux_note = (playedNote *)malloc(sizeof(playedNote));
								aux_note->tone = END; 
								aux_note->time = new_song->black;
								notes++;
								new_song->songNotes = realloc(new_song->songNotes, sizeof(playedNote)*notes);
								new_song->songNotes[notes-1] = *aux_note;
								
								ended_file = 1;
							}else if(string_buffer[i] >= 'A' && string_buffer[i] <= 'G'){
								i--;
								sub_state = 0;
							}else{
								printf("error, se esperaba el final de la cancion o una nueva nota");
								return -1;
							}
							break;
					}
					
					break;
			}
		}
		i++;
	}
	
	return 1;
}

note parse_note(const char *s) {
    size_t len = strlen(s);
    if (len < 2 || len > 3) return END;

    int octave = s[len - 1] - '0';
    if (octave < 1 || octave > 6) return END;

    int idx;
    if (len == 2) {
        switch (toupper(s[0])) {
            case 'C': idx = 0;  break;
            case 'D': idx = 2;  break;
            case 'E': idx = 4;  break;
            case 'F': idx = 5;  break;
            case 'G': idx = 7;  break;
            case 'A': idx = 10; break;
            case 'B': idx = 11; break;
            default: return END;
        }
    } else {
        char c1 = toupper(s[0]), c2 = toupper(s[1]);
        if      (c1=='C' && c2=='D') idx = 1;
        else if (c1=='D' && c2=='E') idx = 3;
        else if (c1=='F' && c2=='G') idx = 6;
        else if (c1=='G' && c2=='A') idx = 8;
        else if (c1=='A' && c2=='B') idx = 9;
        else return END;
    }

    return (note)((octave - 1) * 12 + idx);
}
