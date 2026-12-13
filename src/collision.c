#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "headers/jeu.h"
#include "headers/initialisation.h"
#include "headers/sauvegarde.h"
#include "headers/ui.h"
#include "headers/perso.h"
#include "headers/bulle.h"
#include "headers/pause.h"
#include "headers/boss.h"
#include "headers/collision.h"
int collision_boss(Boss *boss, Munition *balle){
    int x1_boss = boss->x + (5 * 3);      
    int y1_boss = boss->y + (0 * 3);
    int x2_boss = boss->x + (69 * 3);
    int y2_boss = boss->y + (69 * 3);

    int x1_balle = balle->x - 15;        
    int y1_balle = balle->y - 40;
    int x2_balle = x1_balle + 11;
    int y2_balle = y1_balle + 22;

    if (x1_boss < x2_balle && x2_boss > x1_balle && y1_boss  < y2_balle &&  y2_boss > y1_balle) {
        boss->timer_toucher = 30;
        boss->toucher = 1 ;  
        return 1;
     
    }
  return 0;

}

int collision_joueur_boss(Boss *boss , Joueur *joueur){
    int x1_joueur = joueur->x + 4 ;
    int x2_joueur = joueur->x + 25;
    int y1_joueur = joueur->y + 2 ;
    int y2_joueur = joueur->y + 32;
    int x1_boss = boss->x + 25 * 3;
    int x2_boss = boss->x + 49 * 3;
    int y1_boss = boss->y + 62 * 3;
    int y2_boss = boss->y + 101 * 3;

    if (x1_boss < x2_joueur && x2_boss > x1_joueur && y1_boss < y2_joueur && y2_boss > y1_joueur) {
        return 1;
    }
    return 0;

}


int collision_ellipse(Balle *bulle, Munition *munition, BITMAP *img_bullet) {
    float rayon_x = bulle->tx/2.0;
    float rayon_y = bulle->tx/2.0;
    
    float centre_x = bulle->x + rayon_x;
    float centre_y = bulle->y + rayon_y;

    float projectile_x = munition->x - 15.0 + (img_bullet->w/2.0);
    float projectile_y = munition->y - 40.0 + (img_bullet->h/4.0);

    if (pow((projectile_x - centre_x)/rayon_x, 2) + pow((projectile_y - centre_y)/rayon_y, 2) <=1) {
        return 1;
    }
    return 0;
}
int collision_eclaire(Joueur *joueur, eclair *e, BITMAP *img_eclair) {
  float eclair_left = e->x;
  float eclair_right = e->x + (img_eclair->w * 2); // *2 car on stretch en x2
  float eclair_top = e->y;
  float eclair_bottom = e->y + (img_eclair->h * 2); // *2 car on stretch en y2

  int joueur_left = joueur->x;
  int joueur_right = joueur->x + (28*3);
  int joueur_top = joueur->y;
  int joueur_bottom = joueur->y + (34*3);

  if (eclair_left < joueur_right && eclair_right > joueur_left &&
      eclair_top < joueur_bottom && eclair_bottom > joueur_top) {
    return 1;
  }
  return 0;
}

int collision_joueur(Balle *bulle, Joueur *joueur) {
  float rayon_x_bulles = bulle->tx / 2.0 ;
  float rayon_y_bulles = bulle->ty / 2.0 ;
  if(bulle->etat < 2){ 
    float rayon_x_bulles = bulle->tx / 2.0 * 1.3;
    float rayon_y_bulles = bulle->ty / 2.0 * 1.3;
  }

  float centre_x_bulles = bulle->x + rayon_x_bulles;
  float centre_y_bulles = bulle->y + rayon_y_bulles;

  int joueur_p1_x = joueur->x + (13*3);
  int joueur_p1_y = joueur->y + (4*3);
  float dx1 = joueur_p1_x - centre_x_bulles;
  float dy1 = joueur_p1_y - centre_y_bulles;
  if (pow(dx1 / rayon_x_bulles, 2) + pow(dy1 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }

  int joueur_p2_x = joueur->x + (18*3);
  int joueur_p2_y = joueur->y + (4*3);
  float dx2 = joueur_p2_x - centre_x_bulles;
  float dy2 = joueur_p2_y - centre_y_bulles;
  if (pow(dx2 / rayon_x_bulles, 2) + pow(dy2 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }

  int joueur_p3_x = joueur->x + (6*3);
  int joueur_p3_y = joueur->y + (6*3);
  float dx3 = joueur_p3_x - centre_x_bulles;
  float dy3 = joueur_p3_y - centre_y_bulles;
  if (pow(dx3 / rayon_x_bulles, 2) + pow(dy3 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }

  int joueur_p4_x = joueur->x + (22*3);
  int joueur_p4_y = joueur->y + (7*3);
  float dx4 = joueur_p4_x - centre_x_bulles;
  float dy4 = joueur_p4_y - centre_y_bulles;
  if (pow(dx4 / rayon_x_bulles, 2) + pow(dy4 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }

  int joueur_p5_x = joueur->x + (6*3);
  int joueur_p5_y = joueur->y + (12*3);
  float dx5 = joueur_p5_x - centre_x_bulles;
  float dy5 = joueur_p5_y - centre_y_bulles;
  if (pow(dx5 / rayon_x_bulles, 2) + pow(dy5 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }

  int joueur_p6_x = joueur->x + (24*3);
  int joueur_p6_y = joueur->y + (12*3);
  float dx6 = joueur_p6_x - centre_x_bulles;
  float dy6 = joueur_p6_y - centre_y_bulles;
  if (pow(dx6 / rayon_x_bulles, 2) + pow(dy6 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }
  int joueur_p7_x = joueur->x + (8*3);
  int joueur_p7_y = joueur->y + (16*3);
  float dx7 = joueur_p7_x - centre_x_bulles;
  float dy7 = joueur_p7_y - centre_y_bulles;
  if (pow(dx7 / rayon_x_bulles, 2) + pow(dy7 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }
  int joueur_p8_x = joueur->x + (25*3);
  int joueur_p8_y = joueur->y + (16*3);
  float dx8 = joueur_p8_x - centre_x_bulles;
  float dy8 = joueur_p8_y - centre_y_bulles;
  if (pow(dx8 / rayon_x_bulles, 2) + pow(dy8 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }
  int joueur_p9_x = joueur->x + (3*3);
  int joueur_p9_y = joueur->y + (18*3);
  float dx9 = joueur_p9_x - centre_x_bulles;
  float dy9 = joueur_p9_y - centre_y_bulles;
  if (pow(dx9 / rayon_x_bulles, 2) + pow(dy9 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }
  int joueur_p10_x = joueur->x + (25*3);
  int joueur_p10_y = joueur->y + (18*3);
  float dx10 = joueur_p10_x - centre_x_bulles;
  float dy10 = joueur_p10_y - centre_y_bulles;
  if (pow(dx10 / rayon_x_bulles, 2) + pow(dy10 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }
  int joueur_p11_x = joueur->x + (5*3);
  int joueur_p11_y = joueur->y + (22*3);
  float dx11 = joueur_p11_x - centre_x_bulles;
  float dy11 = joueur_p11_y - centre_y_bulles;
  if (pow(dx11 / rayon_x_bulles, 2) + pow(dy11 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }
  int joueur_p12_x = joueur->x + (22*3);
  int joueur_p12_y = joueur->y + (22*3);
  float dx12 = joueur_p12_x - centre_x_bulles;
  float dy12 = joueur_p12_y - centre_y_bulles;
  if (pow(dx12 / rayon_x_bulles, 2) + pow(dy12 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }

  int joueur_p13_x = joueur->x + (5*3);
  int joueur_p13_y = joueur->y + (23*3);
  float dx13 = joueur_p13_x - centre_x_bulles;
  float dy13 = joueur_p13_y - centre_y_bulles;
  if (pow(dx13 / rayon_x_bulles, 2) + pow(dy13 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }
  int joueur_p14_x = joueur->x + (26*3);
  int joueur_p14_y = joueur->y + (23*3);
  float dx14 = joueur_p14_x - centre_x_bulles;
  float dy14 = joueur_p14_y - centre_y_bulles;
  if (pow(dx14 / rayon_x_bulles, 2) + pow(dy14 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }
  int joueur_p15_x = joueur->x + (8*3);
  int joueur_p15_y = joueur->y + (27*3);
  float dx15 = joueur_p15_x - centre_x_bulles;
  float dy15 = joueur_p15_y - centre_y_bulles;
  if (pow(dx15 / rayon_x_bulles, 2) + pow(dy15 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }
  int joueur_p16_x = joueur->x + (20*3);
  int joueur_p16_y = joueur->y + (27*3);
  float dx16 = joueur_p16_x - centre_x_bulles;
  float dy16 = joueur_p16_y - centre_y_bulles;
  if (pow(dx16 / rayon_x_bulles, 2) + pow(dy16 / rayon_y_bulles, 2) <= 1) {
    return 1;
  }
  return 0;
}
