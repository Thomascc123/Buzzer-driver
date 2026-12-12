#include"music.h"

song init_bomberman(){
  song bomberman;
  bomberman.black = 250;
  bomberman.white = bomberman.black*2;
  bomberman.eight = bomberman.black/2;
  bomberman.interval_division = quarter;
  bomberman.silence = 10;
  static playedNote notes[47]; 
    notes[0]  = (playedNote){B_3, bomberman.eight};
    notes[1]  = (playedNote){B_3, bomberman.eight};
    notes[2]  = (playedNote){B_4, bomberman.eight};
    notes[3]  = (playedNote){B_3, bomberman.eight};
    notes[4]  = (playedNote){D_4, bomberman.black};
    notes[5]  = (playedNote){F_G_4, bomberman.eight};
    notes[6]  = (playedNote){G_A_4, bomberman.eight};
    notes[7]  = (playedNote){A_4, bomberman.black};
    notes[8]  = (playedNote){A_4, bomberman.black};
    notes[9]  = (playedNote){G_A_4, bomberman.white};
    notes[10] = (playedNote){A_3, bomberman.eight};
    notes[11] = (playedNote){A_3, bomberman.eight};
    notes[12] = (playedNote){A_4, bomberman.eight};
    notes[13] = (playedNote){A_3, bomberman.eight};
    notes[14] = (playedNote){C_D_4, bomberman.black};
    notes[15] = (playedNote){E_4, bomberman.eight};
    notes[16] = (playedNote){F_G_4, bomberman.eight};
    notes[17] = (playedNote){G_4, bomberman.black};
    notes[18] = (playedNote){F_G_4, bomberman.eight};
    notes[19] = (playedNote){G_4, bomberman.eight};
    notes[20] = (playedNote){A_3, bomberman.eight};
    notes[21] = (playedNote){G_A_3, bomberman.eight};
    notes[22] = (playedNote){A_3, bomberman.black};
    notes[23] = (playedNote){F_G_3, bomberman.eight};
    notes[24] = (playedNote){F_G_3, bomberman.eight};
    notes[25] = (playedNote){F_G_4, bomberman.eight};
    notes[26] = (playedNote){F_G_3, bomberman.eight};
    notes[27] = (playedNote){E_4, bomberman.black};
    notes[28] = (playedNote){D_E_4, bomberman.eight};
    notes[29] = (playedNote){E_4, bomberman.eight};
    notes[30] = (playedNote){F_G_3, bomberman.black};
    notes[31] = (playedNote){F_G_4, bomberman.black};
    notes[32] = (playedNote){F_G_3, bomberman.white};
    notes[33] = (playedNote){F_G_3, bomberman.eight};
    notes[34] = (playedNote){F_G_3, bomberman.eight};
    notes[35] = (playedNote){F_G_4, bomberman.eight};
    notes[36] = (playedNote){F_G_3, bomberman.eight};
    notes[37] = (playedNote){E_4, bomberman.black};
    notes[38] = (playedNote){D_E_4, bomberman.eight};
    notes[39] = (playedNote){E_4, bomberman.eight};
    notes[40] = (playedNote){F_G_3, bomberman.black};
    notes[41] = (playedNote){F_G_4, bomberman.black};
    notes[42] = (playedNote){F_G_3, bomberman.eight};
    notes[43] = (playedNote){F_G_3, bomberman.eight};
    notes[44] = (playedNote){G_A_3, bomberman.eight};
    notes[45] = (playedNote){A_B_3, bomberman.eight};
    notes[46] = (playedNote){END, 0};
  bomberman.songNotes = notes;
  return bomberman;
}

void play_song(song song, int buzzer_pin){
  int ended_song = 0;
  int i=0;
  while(ended_song == 0){
    playedNote current_note = song.songNotes[i];
    if(current_note.tone != END){
      play_note(buzzer_pin, current_note.tone, current_note.time, song.interval_division);
      delay(song.silence);
    }else{
      ended_song = 1;
    }
    i++;
  }
}

int note_to_period(note note_index){ // retorna el periodo de la nota en microsegundos ((1/frecuencia)*(10^6))
  switch(note_index){
    case C_1:
      return 31250; 
      break;
    case C_D_1:
      return 29411; 
      break;
    case D_1:
      return 27777; 
      break;
    case D_E_1:
      return 26315; 
      break;
    case E_1:
      return 24390; 
      break;
    case F_1:
      return 23255; 
      break;
    case F_G_1:
      return 21739; 
      break;
    case G_1:
      return 20833; 
      break;
    case G_A_1:
      return 19607; 
      break;
    case A_1:
      return 18181; 
      break;
    case A_B_1:
      return 17241; 
      break;
    case B_1:
      return 16393; 
      break;
    case C_2:
      return 15384; 
      break;
    case C_D_2:
      return 14492; 
      break;
    case D_2:
      return 13698; 
      break;
    case D_E_2:
      return 12987; 
      break;
    case E_2:
      return 12195; 
      break;
    case F_2:
      return 11494; 
      break;
    case F_G_2:
      return 10869; 
      break;
    case G_2:
      return 10309; 
      break;
    case G_A_2:
      return 9708; 
      break;
    case A_2:
      return 9009; 
      break;
    case A_B_2:
      return 8620; 
      break;
    case B_2:
      return 8130; 
      break;
    case C_3:
      return 7692; 
      break;
    case C_D_3:
      return 7246; 
      break;
    case D_3:
      return 6849; 
      break;
    case D_E_3:
      return 6451; 
      break;
    case E_3:
      return 6097; 
      break;
    case F_3:
      return 5747; 
      break;
    case F_G_3:
      return 5434; 
      break;
    case G_3:
      return 5128; 
      break;
    case G_A_3:
      return 4830; 
      break;
    case A_3:
      return 4545; 
      break;
    case A_B_3:
      return 4291; 
      break;
    case B_3:
      return 4065; 
      break;
    case C_4:
        return 3831;
        break;
    case C_D_4:
        return 3610;
        break;
    case D_4:
        return 3412;
        break;
    case D_E_4:
        return 3215;
        break;
    case E_4:
        return 3039;
        break;
    case F_4:
        return 2865;
        break;
    case F_G_4:
        return 2710;
        break;
    case G_4:
        return 2557;
        break;
    case G_A_4:
        return 2409;
        break;
    case A_4:
        return 2272;
        break;
    case A_B_4:
        return 2145;
        break;
    case B_4:
        return 2028;
        break;
    case C_5:
        return 1912;
        break;
    case C_D_5:
        return 1805;
        break;
    case D_5:
        return 1703;
        break;
    case D_E_5:
        return 1607;
        break;
    case E_5:
        return 1517;
        break;
    case F_5:
        return 1432;
        break;
    case F_G_5:
        return 1353;
        break;
    case G_5:
        return 1277;
        break;
    case G_A_5:
        return 1204;
        break;
    case A_5:
        return 1136;
        break;
    case A_B_5:
        return 1072;
        break;
    case B_5:
        return 1013;
        break;
    case C_6:
        return 956;
        break;
    case C_D_6:
        return 902;
        break;
    case D_6:
        return 851;
        break;
    case D_E_6:
        return 803;
        break;
    case E_6:
        return 758;
        break;
    case F_6:
        return 716;
        break;
    case F_G_6:
        return 676;
        break;
    case G_6:
        return 638;
        break;
    case G_A_6:
        return 602;
        break;
    case A_6:
        return 568;
        break;
    case A_B_6:
        return 536;
        break;
    case B_6:
        return 506;
        break;
    default:
      return 10000000;
  }
}

void play_note(int buzzer_pin, note note_to_play, int time_millis, timeDivs up_percentage){
  int init_time = millis();
  int delay_period = note_to_period(note_to_play);

  int up_time = time_division(delay_period, up_percentage);
  int down_time = delay_period - up_time;
  while((millis() - init_time) <= time_millis){
    delayMicroseconds(down_time);
    digitalWrite(buzzer_pin, HIGH);
    delayMicroseconds(up_time);
    digitalWrite(buzzer_pin, LOW);
  }
}

int time_division(int time, timeDivs division){
  /* 2 => 1/2 del tiempo arriba
   * 3 => 2/3 del tiempo arriba
   * 4 => 3/4 del tiempo arriba
  */
  switch(division){
    case half:
    default:
      return time>>1;
      break;
    case two_third:
      return (time>>1)+(time>>3)+(time>>5)+(time>>7)+(time>>9);
      break;
    case quarter:
      return (time>>1) + (time>>2);
      break;
  }
}
