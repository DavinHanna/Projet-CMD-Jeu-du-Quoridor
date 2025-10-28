#include <stdio.h>
#include "menu.h"
#include "jeu.h"
#include "aide.h"

int main() {
    int choix;
    int en_jeu = 1;

    while (en_jeu) {
        choix = afficher_menu();
        switch (choix) {
            case 1:
                if (lancer_la_partie()) {
                    int nb_joueurs = nombre_de_joueurs();
                    int choix_adversaires[4] = {0};
                    choix_des_adversaires(nb_joueurs, choix_adversaires);
                    saisie_des_noms(nb_joueurs, choix_adversaires);
                    printf("La partie commence !\n");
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
