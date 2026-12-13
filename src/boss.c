#include "headers/boss.h"
#include <stdlib.h>
#include <math.h>

#include "headers/jeu.h"
int deplacement_boss(Boss *boss, float joueur_x, float joueur_y){
    if (boss->active == 0) {
        return 0;
    }


    
    //invocation bulle ou éclaire
    if (boss->etat == 1) {
        boss->timer_freeze++;
        if (boss->timer_freeze >= 60) {
            boss->do_summon = boss->type_summon;
            boss->etat = 0;
            boss->timer_freeze = 0;
            boss->type_summon = 0;
        }
        return 0;
    }



    //prépare un rush
    if (boss->etat == 2) {
        boss->timer_freeze++;       

        //freez 0.5s
        if (boss->timer_freeze >= 30) { 
            boss->etat = 3;
            boss->timer_freeze = 0;  
            
            boss->cible_x = joueur_x;
            boss->cible_y = joueur_y - 200.0; 


            float diff_x = boss->cible_x - boss->x;
            float diff_y = boss->cible_y - boss->y;
            float distance = sqrt(pow(diff_x, 2) + pow(diff_y, 2));    //pytagore pour la distance entre le boss et le joueur


            if (distance > 0) {
                boss->dx = (diff_x / distance) * 8.0;
                boss->dy = (diff_y / distance) * 8.0;
            }
        }
        return 0;
    }



    //rush descendant
    if (boss->etat == 3) {
        boss->x += boss->dx;                  //
        boss->y += boss->dy;                  //

        float distance_restante = sqrt(pow(boss->cible_x -boss->x, 2) + pow(boss->cible_y - boss->y, 2));  //pytagore pour la distance restante
        
        if (distance_restante <= 10.0) {           /////////////
            boss->x = boss->cible_x; 
            boss->y = boss->cible_y;
            boss->etat = 4;
            boss->timer_freeze = 0;
        }
        return 0;
    }



    //attaque
    if (boss->etat == 4) {
        boss->timer_freeze++;

        //freez de 0.5s
        if (boss->timer_freeze >= 30) {
            boss->etat = 5;
            boss->timer_freeze = 0;

            
            boss->cible_y = 100.0;
            if (boss->x < 640.0) {
                boss->cible_x = 880.0 + (rand() % 300);   //droite
            } else {
                boss->cible_x = 100.0 + (rand() % 300);   //gauche
            }


            float diff_x = boss->cible_x - boss->x;
            float diff_y = boss->cible_y - boss->y;  
            float dist = sqrt(pow(diff_x, 2) + pow(diff_y, 2));   //pytagore pour la distance entre la cible et la position
            if (dist > 0) {
                boss->dx = (diff_x / dist) * 8.0;
                boss->dy = (diff_y / dist) * 8.0;
            }
        }
        return 1;
    }



    //remontée du rush
    if (boss->etat == 5) {
        boss->x += boss->dx;                  //
        boss->y+= boss->dy;                  //

        float distance_restante = sqrt(pow(boss->cible_x - boss ->x, 2) + pow(boss->cible_y - boss->y, 2));     //pytagore pour la distance restante entre la cible et la position
        
        if (distance_restante <= 10.0) {                 ///////////////
            boss->x= boss->cible_x;
            boss->y = boss->cible_y;                           
            boss->etat = 0; // Retour en mode patrouille normal
            
            if (boss->cible_x < 640.0) {                                 //cible de partouille évidemment  que ça marche pas mdrrrrrrrrrrrrrrr
                boss->cible_x = 880.0 + (rand() % 300);
            } else {
                boss->cible_x =100.0 +(rand() % 300);
            }
            
            float diff_x = boss->cible_x - boss->x;
            float diff_y = boss->cible_y - boss->y;
            float dist = sqrt(pow(diff_x, 2) + pow(diff_y, 2));
            if (dist > 0) {
                boss->dx = (diff_x / dist) * 3.0; 
                boss->dy = (diff_y / dist) * 3.0;
            }
        }
        return 0;
    }



    //etar 0 il summon des trucs
    boss->compteur_anim++;
    if (boss->compteur_anim >= 60) {
        boss->compteur_anim = 0;
        if (boss->frame == 0) {
            boss->frame = 1;
        } else {
            boss->frame = 0;
        }
    }

    //random bulle ou éclair
    if (rand() % 120 == 0) {
        boss->etat = 1;
        boss->timer_freeze = 0;
        if (fabs(boss->x - joueur_x)< 80.0 && (rand() % 2 == 0)) {      //si a peu près au dessus du joueur
            boss->type_summon = 2; 
        } else {
            boss->type_summon = 1; 
        }
        return 0; 
    }

    boss->x += boss->dx;                  //
    boss->y += boss->dy;                  //
    
    float distance = sqrt(pow(boss->cible_x - boss->x, 2) + pow(boss->cible_y - boss->y, 2));                  //pytagore pour la distance restante entre la cible et la position

    if (distance < 5.0) {
        if (rand() % 3 == 0) {             //lancer rush aléatoirement
            boss->etat = 2;
            boss->timer_freeze = 0;
        } 
        else {

            boss->cible_y = 100.0;
            if (boss->cible_x < 640.0) {
                boss->cible_x = 880.0 + (rand() % 300);
            } else {
                boss->cible_x = 100.0 + (rand() % 300);
            }
            
            float diff_x = boss->cible_x - boss->x;
            float diff_y = boss->cible_y - boss->y;
            float dist = sqrt(pow(diff_x, 2) + pow(diff_y, 2));                    //pytagore pour la distance entre le boss et le joueur    
            if (dist > 0) {
                boss->dx = (diff_x / dist) * 3.0;
                boss->dy = (diff_y / dist) * 3.0;
            }
        }
    }
}




void afficher_boss(BITMAP *page, Boss *boss, BITMAP *img_boss[6],int collision){
    if (boss->active == 1) {
        if (boss->timer_toucher > 0) {
            boss->timer_toucher--;
            if (boss->timer_toucher == 0) {
                boss->toucher = 0;
            }
        }
        int est_touche = (boss->timer_toucher > 0);


        int index_image = 0;

        if (boss->etat == 1) {
            if(est_touche) index_image = 6 ;       
            else index_image = 2;   //summon
        } 
        else if (boss->etat == 2) {   //prépare rush
            if(est_touche) index_image = 7 ;
            index_image = boss->frame; 
        }
        else if (boss->etat == 3 || boss->etat == 5) {
            if(est_touche) index_image = 8 ;
            

            else index_image = 3;  //rush montée ou descente
        }
        else if (boss->etat == 4) {        //frappe
            if (boss->timer_freeze < 15) {
                index_image = 4;
            } else {
                index_image = 5;
            }
        }
        else {       //partouille
            if(est_touche) index_image = 9 ;
            else index_image = boss->frame; 
        }

        stretch_sprite(page, img_boss[index_image], boss->x, boss->y, img_boss[index_image]->w * 3, img_boss[index_image]->h * 3);
    }
}







