#include <allegro.h>
#include "headers/pseudo.h"
#include "headers/ui.h"

void ecrire_lettre(BITMAP *buffer,int x_lettre ,int lettre_int ,char lettre){
      textprintf_ex(buffer, font, x_lettre, 360, makecol(255,0,0), -1, "%c", lettre);
}

char* setup_pseudo(){
    BITMAP *back = load_bitmap("assets/sprites_menu/back.bmp", NULL);
    BITMAP *buffer = create_bitmap(SCREEN_W, SCREEN_H);
    clear_to_color(buffer, makecol(0, 0, 0));
  
    int score = 0 ;
    int index = 0;
    char *pseudo = malloc(20 * sizeof(char));
    memset(pseudo, 0, 20);
    int x_lettre = 520;

    while(!key[KEY_ENTER]){
      stretch_blit(back, buffer, 0, 0, back->w, back->h, 0, 0, SCREEN_W, SCREEN_H);
      texte_bo(buffer,"Entrez votre pseudo :",350,230,0.9);
      texte_bo(buffer,"Appuyer sur entrer pour valider votre pseudo",160,450,0.7);
      rectfill(buffer, 510, 350, 730, 380, makecol(255, 255, 255));
      for (int i = 0; i < index; i++){
            textprintf_ex(buffer, font, x_lettre + 10*i, 360, makecol(0,0,0), -1, "%c", pseudo[i]);
      }

      if (keypressed()){
        int lettre_int = readkey();
        char lettre = (char)(lettre_int & 0xFF); //pourquoi il a fait ca ?? va savoir
        if(lettre == 8 || lettre == 127){  
          if (index > 0){
            index--;
            pseudo[index] = '\0';
          }
        }
        else if (index < 20 && lettre >= 32){ 
          pseudo[index] = lettre;
          index++;
        }
      }
      blit(buffer, screen, 0, 0, 0, 0, SCREEN_W, SCREEN_H);
      rest(10); 
    }
    destroy_bitmap(back);
    destroy_bitmap(buffer);
  return pseudo ;
}
