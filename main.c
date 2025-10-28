#include <stdio.h>
#include "aide.h"
#include "jeu.h"
#include "menu.h"

//#define TAILLE 17


int main() {
    Partie partie;
    int choix;
    int en_jeu = 1;
    while (en_jeu) {
        choix = afficher_menu();
        switch (choix) {
            case 1:
                lancerPartie(&partie);
                break;

            case 2: // Reprendre une partie sauvegardee
                if (chargerPartie(&partie) == 1)
                {
                    afficherJoueursPartie(partie);
                    jouerPartie(&partie);
                }
                else {
                    printf("Imposible de charger la partie selectionnée\n");
                }
                break;

            case 3: // Afficher l'aide
                afficher_aide();
                break;

            case 4: // Afficher les scores
                afficherScoresJoueurs();
                break;

            case 5: // Quitter le jeu
                printf("Quitter le jeu. A bientot !\n");
                en_jeu = 0;
                break;

            default:
                printf("\033[31m");
                printf("Option invalide, veuillez reessayer.\n");
                printf("\033[0m");
        }
    }
    return 0;
}
