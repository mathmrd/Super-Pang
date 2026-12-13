#include <stdio.h>
#include "headers/sauvegarde.h"
#include "headers/ui.h"
#include "headers/menu.h"

void charge_sauvegarde(Datajeu *data_jeu){
    FILE* pf = fopen("save.txt", "r"); 
    if(pf==NULL){  
        return ; 
    }
    char pseudo_lu[21];
    int niveau_lu;

    while (fscanf(pf, "%20s %d", pseudo_lu, &niveau_lu) == 2) {
        if (strcmp(pseudo_lu, data_jeu->pseudo) == 0) {
            data_jeu->niveau = niveau_lu;
            break;
        }
    }
    fclose(pf);
    return;
}

int sauvegarde(int niveau, char pseudo[]){
    // On relit tout le fichier existant
    FILE *pf = fopen("save.txt", "r");
    char lignes[100][50];
    int nb_lignes = 0;
    int trouve = 0;

    if (pf != NULL) {
        char pseudo_lu[21];
        int niveau_lu;
        while (fscanf(pf, "%20s %d", pseudo_lu, &niveau_lu) == 2 && nb_lignes < 100) {
            if (strcmp(pseudo_lu, pseudo) == 0) {
                snprintf(lignes[nb_lignes], sizeof(lignes[nb_lignes]),"%s %d\n", pseudo, niveau);
                trouve = 1;
            } else {
                snprintf(lignes[nb_lignes], sizeof(lignes[nb_lignes]),
                         "%s %d\n", pseudo_lu, niveau_lu);
            }
            nb_lignes++;
        }
        fclose(pf);
    }

    // Si le pseudo n'existait pas encore on ajoute
    if (!trouve && nb_lignes < 100) {
        snprintf(lignes[nb_lignes], sizeof(lignes[nb_lignes]),
                 "%s %d\n", pseudo, niveau);
        nb_lignes++;
    }

    // On reecrit tout le fichier proprement
    pf = fopen("save.txt", "w");
    if (pf == NULL) return 0;

    for (int i = 0; i < nb_lignes; i++) {
        fputs(lignes[i], pf);
    }

    return (fclose(pf) == 0);
}