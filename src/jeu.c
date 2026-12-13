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


extern volatile int ticks; //c la variable des ticks dans main, c tjrs la doc officielle allegro on respire

void animation_boss(){}


void lancement_jeu(Datajeu *data_jeu, Mix_Music *musiquepartie, int menu) {
    Mix_PlayMusic(musiquepartie, -1);

    int niveau_depart = (menu == 1) ? data_jeu->niveau : 1;

    for (int n = niveau_depart; n <= 4; n++) {
        data_jeu->niveau = n;
        data_jeu->score = 0;

        int resultat = jeu_entier(data_jeu);

        if (resultat == 1) {
            break; // Quitter ou game over sans retry
        }
        if (n < 4 && resultat == 3){
            sauvegarde(data_jeu->niveau, data_jeu->pseudo);
            break; // l utilisateur veut sauvegarder et quitter
        }

        if (n < 4 && resultat != 3) {
            int choix_liens = afficher_liens(data_jeu->niveau, 1);
            if (choix_liens == 2) {
                sauvegarde(data_jeu->niveau, data_jeu->pseudo);
                break; // l utilisateur veut sauvegarder et quitter
            }
            // sinon on continue la boucle
        } 

        else {
            afficher_liens(data_jeu->niveau, 3);
        }
    }
}


int jeu_entier(Datajeu *data_jeu){              //à découper
    int verif_bulle = 0;
    int sauvegarde_faite = 0; 
    int timer_sauvegarde = 0;
    int info_sauvegarde; 
    int collision_detecter =0;
    int timer = 0;
    int frame_count = 0;

    //pour le bonus gele 
    int gele = 0;
    int timer_gele = 0;    
    int bonus_active = 0;  // 0 = pas de bonus a l'ecran, 1 = bonus en train de tomber pour eviter d'en avoir 2 en meme temps
    float bonus_x = 0;
    float bonus_y = 0;
    float bonus_dy = 2.0;


    BITMAP *decor; 
    BITMAP *page; 

    page = create_bitmap(SCREEN_W, SCREEN_H); 
    clear_bitmap(page); 

    BITMAP *img_tire[2]; 
    BITMAP *img_mouv[4]; 
    BITMAP *img_mouv_inverse[4]; 
    BITMAP *img_bulle[4][4]; //faire attention si on rajoute des couleurs 
    BITMAP *img_bullet[3];
    BITMAP *img_decompte[3]; 
    BITMAP *img_victoire; 
    BITMAP *img_attente; 
    BITMAP *img_eclair[10];
    BITMAP *img_eclair_flip[10];

    BITMAP *img_boss[10];
    Boss boss;
    BITMAP *img_bonus;
    boss.vie = 3 ;
    boss.toucher = 0 ;
    boss.toucher = 0;
    boss.timer_toucher = 0;


    initialiser_decor(&decor, data_jeu->niveau); 
    initialiser_personnage(img_mouv, &img_victoire, &img_attente, img_tire, img_mouv_inverse ); 
    initialiser_bulle(img_bulle, data_jeu->niveau); 
    initialiser_bullet(img_bullet);  
    initialiser_decompte(img_decompte);
    initialiser_eclair(img_eclair,img_eclair_flip);
    initialiser_img_boss(img_boss);
    

    boss.active = 0; ////////////////////////////////////////////////////
    if (data_jeu->niveau == 4) {
        initialiser_boss(&boss);
    }
    initialiser_bonus(&img_bonus);

    
    //decompte
    decompte(page, img_decompte, decor, img_attente);
    


    //declaration des eclair
    eclair tab_eclairs[10];

    for (int i = 0; i < 10; i++) {
        tab_eclairs[i].active = 0;
    }


    //declaration pour mouvement bulle 
    Balle tab_bulles[60]; 
    
    Munition tab_bullets[10];
    for (int i = 0; i < 10; i++) {
        tab_bullets[i].active = 0;
    }

    for (int i = 0; i < data_jeu->nb_bulles; i++) { 
        tab_bulles[i].active = 0; 
    }
    ////////////////
    //chargement du nombre de bulles par niveau 
    if (data_jeu->niveau==1){
      timer = 40;
        for (int i = 0; i < 1; i++) { 
            tab_bulles[i].x = (rand() % 600) + 300; 
            tab_bulles[i].y = (rand() % 151) + 50; 

            if (i % 2 == 0) tab_bulles[i].dx = 3; // on fait partir a droite ou a gauche celon si les bulles sont paire ou pas 
            else tab_bulles[i].dx = -3; 

            tab_bulles[i].dy = 1; 
            tab_bulles[i].etat = 0; 
            tab_bulles[i].tx = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->w * 3;// il faut les modifier quand on fait les tires pour modifier la taille 
            tab_bulles[i].ty = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->h * 3; 
            tab_bulles[i].active = 1; 
        }
    }
    else if(data_jeu->niveau==2){
      timer = 50;
        for (int i = 0; i < 1; i++) { 
            tab_bulles[i].x = (rand() % 600) + 300; 
            tab_bulles[i].y = (rand() % 151) + 50; 

            if (i % 2 == 0) tab_bulles[i].dx = 3; 
            else tab_bulles[i].dx = -3; 

            tab_bulles[i].dy = 1; 
            tab_bulles[i].etat = 0; 
            tab_bulles[i].tx = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->w * 3; 
            tab_bulles[i].ty = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->h * 3; 
            tab_bulles[i].active = 1; 
        }
        for (int i = 2; i < 4; i++) { 
            tab_bulles[i].x = (rand() % 600) + 300; 
            tab_bulles[i].y = (rand() % 151) + 50; 

            if (i % 2 == 0) tab_bulles[i].dx = 3; 
            else tab_bulles[i].dx = -3; 

            tab_bulles[i].dy = 1; 
            tab_bulles[i].etat = 2; 
            tab_bulles[i].tx = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->w * 3; 
            tab_bulles[i].ty = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->h * 3; 
            tab_bulles[i].active = 1; 
        }
    }
    else if(data_jeu->niveau==3){
      timer = 65;
        for (int i = 0; i < 2; i++) { 
            tab_bulles[i].x = (rand() % 600) + 300; 
            tab_bulles[i].y = (rand() % 151) + 50; 

            if (i % 2 == 0) tab_bulles[i].dx = 3; 
            else tab_bulles[i].dx = -3; 

            tab_bulles[i].dy = 1; 
            tab_bulles[i].etat = 0; 
            tab_bulles[i].tx = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->w * 3; 
            tab_bulles[i].ty = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->h * 3; 
            tab_bulles[i].active = 1; 
        }
    }
    else if(data_jeu->niveau==4){
      timer = 100;
        for (int i = 0; i < 3; i++) { 
            tab_bulles[i].x = (rand() % 600) + 300; 
            tab_bulles[i].y = (rand() % 151) + 50; 

            if (i % 2 == 0) tab_bulles[i].dx = 3; 
            else tab_bulles[i].dx = -3; 

            tab_bulles[i].dy = 1; 
            tab_bulles[i].etat = 0; 
            tab_bulles[i].tx = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->w * 3; 
            tab_bulles[i].ty = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->h * 3; 
            tab_bulles[i].active = 1; 
        }
    }

    //declaration pour mouvement perso 
    Joueur joueur;
    joueur.tx = img_mouv[0]->w ;
    joueur.ty = img_mouv[0]->h ; // pour la taille on se base sur la 1ère image de la séquence 
    joueur.x = SCREEN_W / 2; 
    joueur.y = 630 - img_attente->h; 
    joueur.dx = 5; 
    joueur.imgcourante = 0; 
    joueur.cptdx = 0; 
    joueur.tmpdx = 10; 
    joueur.cptimg = 0; 
    joueur.tmpimg = 4; 
    joueur.inverser = 0;  

    ticks = 0; 
    int continuer_jeu = 0;

    //debut de la boucle evenementielle
    while(continuer_jeu == 0){ 
        if (key[KEY_ESC]) {
            int choix_pause = afficher_pause(page, screen);
            
            if (choix_pause == 1) {
                //on fait rien (je le laisse là pour compréhension mais useless)
            } 
            else if (choix_pause == 2) {
                sauvegarde_faite = 1; 
                if(sauvegarde(data_jeu->niveau, data_jeu->pseudo)){ 
                    timer_sauvegarde = 150; 
                    info_sauvegarde = 1; 
                }
                else{ 
                    timer_sauvegarde = 150; 
                    info_sauvegarde = 2; 
                }
                sauvegarde_faite = 0;
            } 
            else if (choix_pause == 3) {
                continuer_jeu = 1;
            }
            ticks = 0;       //chabadabada ça marche je suis in géni
        }
        
        while(ticks == 0) {        //le timer tjrs...
            rest(1); 
        }
        ticks--; 

        if (gele == 1) {
            timer_gele--;
            if (timer_gele <= 0) {
                gele = 0; //temps ecoulé , les bulles rebougent
            }
        }


        frame_count++;
        if (frame_count >= 60) { //on est en 60 FPS voir dans main.c
          if (timer > 0) {
            timer--;
          }
          frame_count = 0;
        }

        deplacement(&joueur.x, joueur.tx, &joueur.inverser, &joueur.cptimg);
        
        
        deplacement_boss(&boss, joueur.x, joueur.y);
        if (boss.do_summon > 0) {
            if (boss.do_summon == 1) {                      //spawn bubule
                for (int i = 0; i < 30; i++) {
                    if (tab_bulles[i].active == 0) {
                        tab_bulles[i].active = 1;
                        tab_bulles[i].x = boss.x + (img_boss[0]->w * 2); 
                        tab_bulles[i].y = boss.y + (img_boss[0]->h * 2);
                        tab_bulles[i].etat = (rand() % 3) + 1; 
                        if (rand() % 2 == 0) {
                            tab_bulles[i].dx = 3.0;
                        } else {
                            tab_bulles[i].dx = -3.0;
                        }
                        tab_bulles[i].dy = 1.0;
                        tab_bulles[i].tx = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->w * 3;
                        tab_bulles[i].ty = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->h * 3;
                        break;
                    }
                }
            } 
            else if (boss.do_summon == 2) {                             //spawn éclair
                for (int j = 0; j < 10; j++) {
                    if (tab_eclairs[j].active == 0) {
                        tab_eclairs[j].active = 1;
                        tab_eclairs[j].x = boss.x + (img_boss[0]->w * 2) - (img_eclair[0]->w / 2);
                        tab_eclairs[j].y = boss.y + (img_boss[0]->h * 4); 
                        tab_eclairs[j].dy = 5.0;
                        tab_eclairs[j].frame_anim = 0;
                        tab_eclairs[j].compteur = 0;
                        break;
                    }
                }
            }
            boss.do_summon = 0; //enlever ça c'est rigolo
        }



        gerer_tir(tab_bullets, 10, joueur.x, joueur.tx);

        // a mettre en if pour faire un gele temporaire 
        if(gele != 1){
            for (int i = 0; i < data_jeu->nb_bulles; i++) { 
                deplacement_bulle(&tab_bulles[i]); 
            }
        }

        if(joueur.cptimg >= joueur.tmpimg){ 
            joueur.cptimg = 0; 
            joueur.imgcourante++; 
            if(joueur.imgcourante >= 4) 
                joueur.imgcourante = 0; 
        }


        for (int i = 0; i < 30; i++) {//programme de l'apparition des eclairs

        if (tab_bulles[i].active == 1 && (tab_bulles[i].etat == 0 || tab_bulles[i].etat == 1)&&(tab_bulles[i].y > 100 && tab_bulles[i].y < 300)) {
//l'eclair peut spawn si la bulle et de taille 0 ou 1 et que il est en haut de l'ecran 
            if (rand() % 200 == 0) {

                for (int j = 0; j < 10; j++) {     
                    if (tab_eclairs[j].active == 0) {

                        tab_eclairs[j].active = 1;
                        tab_eclairs[j].x = tab_bulles[i].x + (tab_bulles[i].tx / 2) - (img_eclair[0]->w / 2);
                        tab_eclairs[j].y = tab_bulles[i].y + tab_bulles[i].ty;
                        tab_eclairs[j].dy = 5.0;
                        tab_eclairs[j].frame_anim = 0;
                        tab_eclairs[j].compteur = 0;
                        break;
                    }
                }
            }
            if (bonus_active == 0 && (rand() % 50) == 0 && timer < 20) {//gestion des proba du gele 
                bonus_active = 1;
                bonus_x = tab_bulles[i].x; // Il tombe de la bulle éclatée
                bonus_y = tab_bulles[i].y;
        }
    }
    }

        for (int j = 0; j < 10; j++) {//gere le deplacement de tous les eclairs 
            deplacement_eclair(&tab_eclairs[j]);
        }



        if (bonus_active == 1) {//detection pour le bonus
            bonus_y += bonus_dy; 

            if (bonus_y > SCREEN_H) {
                bonus_active = 0;
            }

            if (bonus_x < joueur.x + joueur.tx && bonus_x + (img_bonus->w * 2) > joueur.x &&
                bonus_y < joueur.y + joueur.ty && bonus_y + (img_bonus->h * 2) > joueur.y) {
                
                bonus_active = 0;    
                gele = 1;               
                timer_gele = 180; //180 fais 3 secondes car on est en 60 FPS  
            }
        }



        stretch_blit(decor, page, 0, 0, decor->w, decor->h, 0, 0, SCREEN_W, SCREEN_H); 

        afficher_ui(page, data_jeu, timer);    //on rajoute pas d'autre fonction d'ui dans jeu.c juste vous
                                       //vous allongez cette fonction dans ui.c
        

        if (deplacement_boss(&boss, joueur.x, joueur.y)==1){ //pour etre sur que le bosse est dans sa sprite "attaque"
            if(collision_joueur_boss(&boss, &joueur)){
                collision_detecter = 1 ;
            }
        }


        for (int i = 0; i < data_jeu->nb_bulles; i++) { 
            //check si la bule est éclatée ou non
            if (tab_bulles[i].active == 1) { 
                stretch_sprite(page, img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat], tab_bulles[i].x, tab_bulles[i].y, tab_bulles[i].tx, tab_bulles[i].ty); 

                if (collision_joueur(&tab_bulles[i], &joueur)) {
                    collision_detecter = 1;
                    tab_bulles[i].active = 0;  
        }

                for (int j = 0; j < 10; j++) {
                    if (tab_bullets[j].active == 1) {
                        if (collision_ellipse(&tab_bulles[i], &tab_bullets[j], img_bullet[0])) {
                            tab_bullets[j].active = 0;
                            data_jeu->score += 50;
                            diviser_bulle(tab_bulles, i, img_bulle, data_jeu->niveau);
                            break;
                        }
                        if(data_jeu->niveau == 4){
                            if(collision_boss(&boss, &tab_bullets[j])==1){
                            boss.vie = boss.vie - 1;
                            tab_bullets[j].active = 0; 
                            
                            if(boss.vie <= 0) {
                                continuer_jeu = 4;
                                //collision_detecter = 1; 
                                data_jeu->score += 500; 
                                break;
                            }
                            }
                        }
                    }
                }
            }

        }


        afficher_boss(page, &boss, img_boss , boss.toucher);

        
        verif_bulle = 1;  // suppose qu'il n'y a plus de bulles
        for (int j = 0; j < data_jeu->nb_bulles; j++) {
            if (tab_bulles[j].active == 1) {
                verif_bulle = 0; 
                break;
            }
        }
        if (verif_bulle == 1) continuer_jeu = 2;


          if (collision_detecter == 1 || timer <= 0){
            collision_detecter = 0;
            int choix_go = afficher_liens(data_jeu->niveau, 2);
                    for (int i = 0; i < 10; i++) {
                tab_eclairs[i].active = 0;
            }
            if (choix_go == 2) {
                continuer_jeu = 3;
                 // quitter et save
            }
            else {
                // Recommencer le même niveau : on remet les bulles à zéro
                // sans appel récursif — on réinitialise juste les variables
                data_jeu->score = 0;
                for (int i = 0; i < data_jeu->nb_bulles; i++) {
                    tab_bulles[i].active = 0;
                }
                for (int i = 0; i < 10; i++) {
                    tab_bullets[i].active = 0;
                }
                // Réinitialise les bulles selon le niveau
                if (data_jeu->niveau == 1) {
                    tab_bulles[0].x = (rand() % 600) + 300;
                    tab_bulles[0].y = (rand() % 151) + 50;
                    tab_bulles[0].dx = 3;
                    tab_bulles[0].dy = 1;
                    tab_bulles[0].etat = 0;
                    tab_bulles[0].tx = img_bulle[data_jeu->niveau - 1][0]->w * 3;
                    tab_bulles[0].ty = img_bulle[data_jeu->niveau - 1][0]->h * 3;
                    tab_bulles[0].active = 1;
                }
                else if(data_jeu->niveau==2){
                    for (int i = 0; i < 1; i++) { 
                        tab_bulles[i].x = (rand() % 600) + 300; 
                        tab_bulles[i].y = (rand() % 151) + 50; 

                        if (i % 2 == 0) tab_bulles[i].dx = 3; 
                        else tab_bulles[i].dx = -3; 

                        tab_bulles[i].dy = 1; 
                        tab_bulles[i].etat = 0; 
                        tab_bulles[i].tx = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->w * 3; 
                        tab_bulles[i].ty = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->h * 3; 
                        tab_bulles[i].active = 1; 
                    }
                    for (int i = 2; i < 4; i++) { 
                        tab_bulles[i].x = (rand() % 600) + 300; 
                        tab_bulles[i].y = (rand() % 151) + 50; 

                        if (i % 2 == 0) tab_bulles[i].dx = 3; 
                        else tab_bulles[i].dx = -3; 

                        tab_bulles[i].dy = 1; 
                        tab_bulles[i].etat = 2; 
                        tab_bulles[i].tx = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->w * 3; 
                        tab_bulles[i].ty = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->h * 3; 
                        tab_bulles[i].active = 1; 
                    }
                }
                else if(data_jeu->niveau==3){
                    for (int i = 0; i < 2; i++) { 
                        tab_bulles[i].x = (rand() % 600) + 300; 
                        tab_bulles[i].y = (rand() % 151) + 50; 

                        if (i % 2 == 0) tab_bulles[i].dx = 3; 
                        else tab_bulles[i].dx = -3; 

                        tab_bulles[i].dy = 1; 
                        tab_bulles[i].etat = 0; 
                        tab_bulles[i].tx = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->w * 3; 
                        tab_bulles[i].ty = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->h * 3; 
                        tab_bulles[i].active = 1; 
                    }
                }
                else if(data_jeu->niveau==4){
                    for (int i = 0; i < 3; i++) { 
                        tab_bulles[i].x = (rand() % 600) + 300; 
                        tab_bulles[i].y = (rand() % 151) + 50; 

                        if (i % 2 == 0) tab_bulles[i].dx = 3; 
                        else tab_bulles[i].dx = -3; 

                        tab_bulles[i].dy = 1; 
                        tab_bulles[i].etat = 0; 
                        tab_bulles[i].tx = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->w * 3; 
                        tab_bulles[i].ty = img_bulle[data_jeu->niveau - 1][tab_bulles[i].etat]->h * 3; 
                        tab_bulles[i].active = 1; 
                    }
                }
                joueur.x = SCREEN_W / 2; // replace le joueur
                decompte(page, img_decompte, decor, img_attente); // nouveau décompte
                ticks = 0;
                boss.vie=3;
                boss.y = 100.0;
                boss.x = 640.0;
                switch (data_jeu->niveau){//temps pour tout les niveaux lorsqu'on redemarre le jeu
                    case 1:
                        timer = 40;
                        break ;
                    case 2:
                        timer = 50;
                        break ;
                    case 3:
                        timer = 65;
                        break ;
                    case 4:
                        timer = 100;
                        break ;
                    
                } 
            }
        }



        if (key[KEY_LEFT] || key[KEY_RIGHT]) { 
            if(joueur.inverser == 0){ 
                stretch_sprite(page, img_mouv_inverse[joueur.imgcourante], joueur.x, joueur.y, img_mouv_inverse[joueur.imgcourante]->w * 3, img_mouv_inverse[joueur.imgcourante]->h * 3); 
            }
            else {
                stretch_sprite(page, img_mouv[joueur.imgcourante], joueur.x, joueur.y, img_mouv[joueur.imgcourante]->w * 3, img_mouv[joueur.imgcourante]->h * 3); 
            }
        }
        else { 
            joueur.imgcourante = 0; 
            joueur.cptimg = 0; 

            stretch_sprite(page, img_tire[0], joueur.x, joueur.y, img_tire[0]->w * 3, img_tire[0]->h * 3); 
        }

        for (int j = 0; j < 10; j++) {
            if (tab_bullets[j].active == 1) { 
                stretch_sprite(page, img_bullet[0], tab_bullets[j].x - 15, tab_bullets[j].y - 40, img_bullet[0]->w, img_bullet[0]->h); 
            }
        }

        //affichage pour la sauvgarde 
        if(timer_sauvegarde > 0 && info_sauvegarde == 1){ 
            texte_bo(page, "Partie sauvegarde !", 410, 350,0.9); 
            timer_sauvegarde--; 
        }
        else if(timer_sauvegarde > 0 && info_sauvegarde == 2){ 
            texte_bo(page, "Erreur lors de la sauvegarde.", 260, 350,0.9); 
            timer_sauvegarde--; 
        }


        for (int j = 0; j < 10; j++) {//affiche des eclairs
            if (tab_eclairs[j].active == 1) {
                if (collision_eclaire(&joueur, &tab_eclairs[j], img_eclair_flip[0]) == 1) {
                  collision_detecter = 1;
                  // tab_eclairs[j].active = 0;
                }

                stretch_sprite(page, img_eclair_flip[tab_eclairs[j].frame_anim], tab_eclairs[j].x, tab_eclairs[j].y, img_eclair_flip[0]->w * 2, img_eclair_flip[0]->h * 2);
            }
        }


        if (bonus_active == 1) {
            stretch_sprite(page, img_bonus, bonus_x, bonus_y, img_bonus->w *2, img_bonus->h*2); 
        }
        if (data_jeu->niveau==4) afficher_vies(page, boss.vie);
        blit(page, screen, 0, 0, 0, 0, SCREEN_W, SCREEN_H); 
    }
    
    destroy_bitmap(decor);
    destroy_bitmap(page);
    destroy_bitmap(img_victoire);
    destroy_bitmap(img_attente);


    for (int i = 0; i < 2; i++){
        destroy_bitmap(img_tire[i]);
    }

    for (int i = 0; i < 4; i++) {
        destroy_bitmap(img_mouv[i]);
        destroy_bitmap(img_mouv_inverse[i]);
    }

    for (int i = 0; i < 3; i++){
        destroy_bitmap(img_bullet[i]);
    } 

    for (int j = 0; j < 4; j++){
        destroy_bitmap(img_bulle[data_jeu->niveau - 1][j]);
    }

    for (int i = 0; i < 6; i++){
        destroy_bitmap(img_boss[i]);
    }

    return continuer_jeu;
}
