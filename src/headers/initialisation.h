#ifndef INITIALISATION_H
#define INITIALISATION_H

#include <allegro.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include "boss.h"


void initialisation_chargementSDL(Mix_Music **musiquefond, Mix_Music **musiquepartie); 
void initialiser_decor(BITMAP **decor, int niveau); 
void initialiser_bulle(BITMAP *img_bulle[3][4], int niveau); 
void initialiser_bullet(BITMAP *img_bullet[3]); 
void initialiser_decompte(BITMAP *img_decompte[3]);
void initialiser_personnage(BITMAP *img_mouv[4], BITMAP **img_victoire, BITMAP **img_attente, BITMAP *img_tire[2], BITMAP *img_mouv_inverse[4]); 
void initialisation_allegro();
void initialiser_img_boss(BITMAP *img_boss[10]);
void initialiser_boss(Boss *b);
void initialiser_bonus(BITMAP **img_bonus);


#endif