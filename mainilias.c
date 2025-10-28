#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "aide.h"
#include "jeu.h"
#include "menu.h"



int main() {
    Partie partie;

    char grille[TAILLE][TAILLE];
    int x1, y1, x2, y2, x3, y3, x4, y4;

    //srand(time(NULL));

    int choix;
    int en_jeu = 1;


    while (en_jeu) {
        choix = afficher_menu();
        switch (choix) {
            case 1:
                if (lancer_la_partie()) {
                    // Récupérer le nombre de joueurs et les adversaires
                    partie.nb_joueurs = nombre_de_joueurs();
                    choix_des_adversaires(&partie);
                    afficherJoueursPartie(partie);

                    printf("La partie commence !\n");
                    creationGrille(&partie);
                    placementPion(&partie);

                    jouerPartie(&partie);
                    break;

                }
            case 2: // Reprendre une partie sauvegardée
                printf("Chargement de la partie...\n");

            chargerPartie(&partie);
            afficherJoueursPartie(partie);
            //affichageGrille(partie);

            jouerPartie(&partie);
            break;


            case 3: // Afficher l'aide
                afficher_aide();
            pause_retour_menu();
            break;


            case 4: // Afficher les scores
                afficherScoresJoueurs();
            pause_retour_menu();
            break;

            case 5: // Quitter le jeu
                printf("Quitter le jeu. À bientôt !\n");
            en_jeu = 0;
            break;

            default:
                printf("Option invalide, veuillez réessayer.\n");
            pause_retour_menu();
        }
    }

    return 0;
}
