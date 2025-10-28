//
// Created by matso on 29/10/2024.
//

#include <stdio.h>
#include "menu.h"

// Function to display the menu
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
    getchar();  // Consume the newline character left in the input buffer
    return choix;
}

// Function to pause and wait for the user to press Enter to return to the menu
void pause_retour_menu() {
    printf("Appuyez sur Entrée pour revenir au menu principal...");
    getchar();
}

