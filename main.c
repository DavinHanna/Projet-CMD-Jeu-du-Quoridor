//
// Created by matso on 28/10/2024.
//
#include <stdio.h>

// Function to display the menu
int afficher_menu() {
    int choix = 0;
    printf("\nBienvenue dans Quoridor !\n");
    printf("1. Lancer la partie\n");
    printf("2. Reprendre une partie sauvegardee\n");
    printf("3. Afficher l'aide\n");
    printf("4. Afficher les scores\n");
    printf("5. Quitter\n");
    printf("Veuillez choisir une option : ");
    scanf("%d", &choix);
    getchar();  // Consume the newline character left in the input buffer
    return choix;
}

// Function to start the game
int lancer_la_partie() {
    printf("Lancer la partie\n");
    return 1;  // Return 1 to indicate game start
}

// Function to retrieve the number of players
int nombre_de_joueurs() {
    int nb_joueurs = 0;
    printf("Combien y a-t-il de joueurs (2 ou 4) ?\n");
    scanf("%d", &nb_joueurs);
    // Validation: nb_joueurs should be 2 or 4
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
        if (choix[i] == 1) {  // Ask for a name only if it's a human player
            printf("Joueur %d : Veuillez saisir votre pseudo \n", i + 1);
            scanf("%s", noms[i]);
        } else {
            printf("Joueur %d est un robot.\n", i + 1);
        }
    }
}

// Function to resume a saved game
void reprendre_partie() {
    printf("Reprise de la partie sauvegardee...\n");
    // Logic to load a saved game would go here
}

// Function to display help
void afficher_aide() {
    printf("Voici l'aide du jeu...\n");
    // Provide help or instructions here
}

// Function to display scores
void afficher_scores() {
    printf("Voici les scores...\n");
    // Logic to display scores goes here
}

// Function to pause and wait for the user to press Enter to return to the menu
void pause_retour_menu() {
    printf("Appuyez sur Entree pour revenir au menu principal...");
    getchar();  // Wait for Enter key to be pressed
}

int main() {
    int choix;
    int en_jeu = 1;

    while (en_jeu) {
        choix = afficher_menu();
        switch (choix) {
            case 1:
                if (lancer_la_partie()) {
                    int nb_joueurs = nombre_de_joueurs();
                    int choix_adversaires[4] = {0};  // Store human or robot choice for each player
                    choix_des_adversaires(nb_joueurs, choix_adversaires);
                    saisie_des_noms(nb_joueurs, choix_adversaires);
                    printf("La partie commence !\n");
                    // Continue with game logic
                }
                pause_retour_menu();
                break;
            case 2:
                reprendre_partie();
                pause_retour_menu();
                break;
            case 3:
                afficher_aide();
                pause_retour_menu();
                break;
            case 4:
                afficher_scores();
                pause_retour_menu();
                break;
            case 5:
                printf("Quitter le jeu. A bientot !\n");
                en_jeu = 0;
                break;
            default:
                printf("Option invalide, veuillez reessayer.\n");
                pause_retour_menu();
        }
    }

    return 0;
}
