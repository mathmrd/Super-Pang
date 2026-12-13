#ifndef UI_H
#define UI_H

#include <allegro.h>
#include "main.h"

void texte_bo(BITMAP *page, char tab[], int x, int y, float taille);
void afficher_ui(BITMAP *page, Datajeu *data_jeu, int timer);
int afficher_liens(int niveau, int etat);
void decompte(BITMAP *page, BITMAP *img_decompte[3], BITMAP *decor, BITMAP *img_attente);
void afficher_vies(BITMAP *buffer, int vies);




#endif