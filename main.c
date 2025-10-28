#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "aide.h"
#include "jeu.h"
#include "menu.h"

//#define TAILLE 17


int main() {
    Partie partie;
    int choix;
    int en_jeu = 1;

    // Structure pour les joueurs
    //Joueur joueurs[4];  // Supposons qu'il y a un maximum de 4 joueurs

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
            case 2: // Reprendre une partie sauvegardee3
                if (chargerPartie(&partie) ==1 )
                { afficherJoueursPartie(partie);
                    jouerPartie(&partie);
                }
                else {
                    printf("Imposible de charger la partie selectionnée\n");
                }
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
                printf("Quitter le jeu. A bientot !\n");
            en_jeu = 0;
            break;

            default:
                printf("\033[31m");
                printf("Option invalide, veuillez reessayer.\n");
                printf("\033[0m");
            pause_retour_menu();
        }
    }

    return 0;
}
