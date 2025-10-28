
#include <stdio.h>
#include "menu.h"


int afficher_menu() {
    /****************************************************************************************/
    // fonction qui permet d'afficher le menu du jeu Quoridor et renvoyer le choix de l'utilisateur
    /*****************************************************************************************/
    int choix = 0;
    do {
        printf("\t=========================================================\n");
        printf("\t=     Bienvenue dans Quoridor ! Que souhaitez-vous faire?\n");
        printf("\t=========================================================\n");
        printf("\t1. Lancer une nouvelle partie\n");
        printf("\t2. Reprendre une partie sauvegardee\n");
        printf("\t3. Afficher l'aide\n");
        printf("\t4. Afficher les scores des joueurs\n");
        printf("\t5. Quitter Quoridor\n");
        printf("\tVeuillez saisir l'option souhaitee (1, 2, 3, 4 ou 5): ");

        // Lire et valider la saisie
        if (scanf("%d", &choix) != 1) {
            printf("\033[1;31m");
            printf("\tErreur ! Entrez un nombre valide !\n");
            printf("\033[0m");
            while (getchar() != '\n'); // Nettoyer le buffer
            choix = 0; // Réinitialiser choix pour forcer la répétition
        } else if (choix < 1 || choix > 5) {
            printf("\033[1;31m");
            printf("\tErreur ! Veuillez choisir une option entre 1 et 5 !\n");
            printf("\033[0m");
        }
    } while (choix < 1 || choix > 5);
    while (getchar() != '\n');
    return choix;
}



void pause_retour_menu() {
    printf("\n");
    getchar();
}
