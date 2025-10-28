//
// Created by Mazouz Ilias on 30/10/2024.
//

#include <stdio.h>
#include "menu.h"


int afficher_menu() {
    int choix = 0;
    printf("\nBienvenue dans Quoridor !\n");
    printf("1. Lancer la partie\n");
    printf("2. Reprendre une partie sauvegardée\n");
    printf("3. Afficher l'aide\n");
    printf("4. Afficher les scores\n");
    printf("5. Quitter\n");
    printf("Veuillez choisir une option : ");
    scanf("%d", &choix);
    getchar();  
    return choix;
}


void pause_retour_menu() {
    printf("Appuyez sur Entrée pour revenir au menu principal...");
    getchar();
}
