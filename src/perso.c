#include "headers/perso.h"

//mouvement 

void deplacement(int *x, int tx, int *inverser, int *cptimg){
    if (key[KEY_LEFT]) { 
        if(*x > 25) { 
            (*x) -= 7; 
            *inverser = 1; 
            (*cptimg)++; 
        }
    }

    else if (key[KEY_RIGHT]) { 
        if(*x + tx + 70 < SCREEN_W) { 
            (*x) += 7; 
            *inverser = 0; 
            (*cptimg)++; 
        }
    }
}

void gerer_tir(Munition tab_bullets[], int max_bullets, int x_joueur, int tx_joueur) {
    static int cooldown = 0;    //static garde la valeur du cooldown entre deux execution de la fonction
                                //(permet de bypass le scope)
    
    if (cooldown > 0) {
            cooldown--;
    }

    if ((key[KEY_UP] || key[KEY_SPACE]) && !key[KEY_LEFT] && !key[KEY_RIGHT] && cooldown == 0) {
        for (int i = 0; i < max_bullets; i++) {
            if (tab_bullets[i].active == 0) {
                tab_bullets[i].active = 1; 
                tab_bullets[i].x = x_joueur + (tx_joueur / 2) * 3; 
                tab_bullets[i].y = 630; 
                tab_bullets[i].dy = -10.0; 
                cooldown = 15;
                break;
            }
        }
    }
    
    for (int i = 0; i < max_bullets; i++) {
        if (tab_bullets[i].active == 1) { 
            tab_bullets[i].y += tab_bullets[i].dy; 

            if (tab_bullets[i].y < 0) { 
                tab_bullets[i].active = 0; 
            }
        }
    }
}
