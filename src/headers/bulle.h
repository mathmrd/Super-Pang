#ifndef BULLE_H
#define BULLE_H

#include <allegro.h>
#include "jeu.h"

void deplacement_bulle(Balle *b); 
void diviser_bulle(Balle tab_bulles[30], int index, BITMAP *img_bulle[3][4], int niveau); 

typedef struct {
    float x;
    float y;
    float dy;
    int active;
    int frame_anim; //numero de l'image
    int compteur;
} eclair;

//pour eclair
void initialiser_eclair(BITMAP *img_eclair[10], BITMAP *img_eclair_flip[10]);
void deplacement_eclair(eclair *e);



#endif