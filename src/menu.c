#include "headers/menu.h"
#include "headers/ui.h"
#include <allegro.h>

int afficher_menu(BITMAP* screen, Mix_Music *musiquefond){
  Mix_PlayMusic(musiquefond, -1);
  
  BITMAP* back = load_bitmap("assets/sprites_menu/back.bmp", NULL);
  BITMAP* case1 = load_bitmap("assets/sprites_menu/new_game.bmp", NULL);
  BITMAP* case1a = load_bitmap("assets/sprites_menu/new_game_overview.bmp", NULL);
  BITMAP* case2 = load_bitmap("assets/sprites_menu/load_game.bmp", NULL);
  BITMAP* case2a = load_bitmap("assets/sprites_menu/load_game_overview.bmp", NULL);
  BITMAP* case3 = load_bitmap("assets/sprites_menu/quit.bmp", NULL);
  BITMAP* case3a = load_bitmap("assets/sprites_menu/quit_overview.bmp", NULL);
  BITMAP *buffer = create_bitmap(SCREEN_W, SCREEN_H);
  
  int choix = 1;

  while (!key[KEY_ENTER]){
    stretch_blit(back, buffer, 0, 0, back->w, back->h, 0, 0, SCREEN_W, SCREEN_H);
    if(key[KEY_DOWN]){
      choix++ ;
      if(choix > 3) choix = 1 ;
      while (key[KEY_DOWN]);
    }
    if(key[KEY_UP]){
      choix-- ;
      if(choix < 1) choix = 3 ;
      while (key[KEY_UP]);
    }

    texte_bo(buffer, "SUPER PANG !", 300, 100,2); 
    switch(choix){
      case 1 :
        stretch_sprite(buffer,case1a,430,225,400,80);
        stretch_sprite(buffer,case2,430,385,400,80);
        stretch_sprite(buffer,case3,430,545,400,80);
        break;
      case 2 :
        stretch_sprite(buffer,case1,430,225,400,80);
        stretch_sprite(buffer,case2a,430,385,402,79);
        stretch_sprite(buffer,case3,430,545,400,80);
        break;
      case 3 :
        stretch_sprite(buffer,case1,430,225,400,80);
        stretch_sprite(buffer,case2,430,385,400,80);
        stretch_sprite(buffer,case3a,430,545,400,80);
        break;
    }
    blit(buffer,screen,0,0,0,0,buffer->w,buffer->h);

  }

  destroy_bitmap(back);
  destroy_bitmap (case1) ;
  destroy_bitmap (case1a) ;
  destroy_bitmap (case2) ;
  destroy_bitmap (case2a) ;
  destroy_bitmap (case3) ;
  destroy_bitmap (case3a) ;

  return choix ;
}
