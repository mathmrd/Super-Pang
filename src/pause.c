#include "headers/pause.h"
#include <allegro.h>

void filtre_gris(BITMAP *bmp) {
    int x, y, couleur, r, g, b, gris;
    for (y = 0; y < bmp->h; y++) {
        for (x = 0; x < bmp->w; x++) {
          couleur = getpixel(bmp, x, y);            
          gris = (getr(couleur) + getg(couleur) + getb(couleur)) / 3;    //on calcule la moyenne des trois couleurs 
          putpixel(bmp, x, y, makecol(gris, gris, gris));
        }
    }
}

int afficher_pause(BITMAP *page, BITMAP *screen) {

  BITMAP *case1 = load_bitmap("assets/sprites_pause/reprendre_game.bmp", NULL);
  BITMAP *case1a = load_bitmap("assets/sprites_pause/reprendre_game_overview.bmp", NULL);
  BITMAP *case2 = load_bitmap("assets/sprites_pause/sauvegarder_game.bmp", NULL);
  BITMAP *case2a = load_bitmap("assets/sprites_pause/sauvegarder_game_overview.bmp", NULL);
  BITMAP *case3 = load_bitmap("assets/sprites_pause/quit.bmp", NULL);
  BITMAP *case3a = load_bitmap("assets/sprites_pause/quit_overview.bmp", NULL);

  BITMAP *fond_pause = create_bitmap(SCREEN_W, SCREEN_H);
  blit(page, fond_pause, 0, 0, 0, 0, SCREEN_W, SCREEN_H);
  filtre_gris(fond_pause);

  BITMAP *buffer = create_bitmap(SCREEN_W, SCREEN_H);
  int choix = 1;
  int en_pause = 1;


  while (en_pause) {
    if(key[KEY_DOWN]){
      choix++;
      if(choix > 3) choix = 1;
      while (key[KEY_DOWN]);
    }
    if(key[KEY_UP]){
      choix--;
      if(choix < 1) choix = 3;
      while (key[KEY_UP]);
    }
    if(key[KEY_ENTER]){
      en_pause = 0;
    }
  
    blit(fond_pause, buffer, 0, 0, 0, 0, buffer->w, buffer->h);

    switch(choix){
      case 1 :
        stretch_sprite(buffer, case1a, 450, 100,400,80);
        stretch_sprite(buffer, case2, 450, 300,400,80);
        stretch_sprite(buffer, case3, 450, 500,400,80);
        break;
      case 2 :
        stretch_sprite(buffer, case1, 450, 100,400,80);
        stretch_sprite(buffer, case2a, 450, 300,400,80);
        stretch_sprite(buffer, case3, 450, 500,400,80);
        break;
      case 3 :
        stretch_sprite(buffer, case1, 450, 100,400,80);
        stretch_sprite(buffer, case2, 450, 300,400,80);
        stretch_sprite(buffer, case3a, 450, 500,400,80);
        break;
    }

      
      
    blit(buffer, screen, 0, 0, 0, 0, buffer->w, buffer->h);
  }

  destroy_bitmap (fond_pause) ;
  destroy_bitmap (buffer) ;
  destroy_bitmap (case1) ;
  destroy_bitmap (case2) ;
  destroy_bitmap (case3) ;
  destroy_bitmap (case1a) ;
  destroy_bitmap (case2a) ;
  destroy_bitmap (case3a) ;

  return choix;
}