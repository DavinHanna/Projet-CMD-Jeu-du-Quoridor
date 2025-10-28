//
// Created by matso on 29/10/2024.
//

#include <stdio.h>
#include "jeu.h"

// Function to start the game
int lancer_la_partie() {
    printf("Lancer la partie\n");
    return 1;
}

// Function to retrieve the number of players
int nombre_de_joueurs() {
    int nb_joueurs = 0;
    printf("Combien y a-t-il de joueurs (2 ou 4) ?\n");
    scanf("%d", &nb_joueurs);
    while (nb_joueurs != 2 && nb_joueurs != 4) {
        printf("Erreur, il faut choisir soit 2 soit 4 joueurs\n");
        scanf("%d", &nb_joueurs);
    }
    return nb_joueurs;
}

// Function to select opponents (human or robot)
void choix_des_adversaires(int nb_joueurs, int choix[]) {
    for (int i = 0; i < nb_joueurs; i++) {
        printf("Joueur %d : Vous pouvez choisir de jouer contre: \n 1. Humain \n 2. Robot\n", i + 1);
        scanf("%d", &choix[i]);
        while (choix[i] != 1 && choix[i] != 2) {
            printf("Vous devez choisir soit 1 (Humain) soit 2 (Robot)\n");
            scanf("%d", &choix[i]);
        }
    }
}

// Function to enter player names, skipping robots
void saisie_des_noms(int nb_joueurs, int choix[]) {
    char noms[4][50];

    for (int i = 0; i < nb_joueurs; i++) {
        if (choix[i] == 1) {
            printf("Joueur %d : Veuillez saisir votre pseudo \n", i + 1);
            scanf("%s", noms[i]);
        } else {
            printf("Joueur %d est un robot.\n", i + 1);
        }
    }
}

// Function to resume a saved game
void reprendre_partie() {
    printf("Reprise de la partie sauvegardée...\n");
}

