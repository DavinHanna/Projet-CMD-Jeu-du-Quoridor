
#include <stdio.h>
#include "aide.h"


void afficher_aide() {
    /****************************************************************************************/
    // fonction qui permet d'afficher l'aide du jeu.
    /*****************************************************************************************/
    printf("Voici l'aide du jeu :\n"
        " \tObjectif : Le but du jeu est d'etre le premier a atteindre le cote oppose du plateau avec son pion.\n"
        " \tDeplacement : Chaque joueur peut deplacer son pion d'une case a la fois dans une direction orthogonale (avant, arriere, gauche ou droite), sauf si une barriere bloque le chemin.\n"
        " \tSaut de pion : Si un pion adverse est adjacent, un joueur peut le sauter dans la direction opposee, sauf si une barriere bloque ce saut.\n"
        " \tBarrieres : Chaque joueur dispose d'un nombre limite de barrieres qu'il peut poser pour bloquer le chemin de l'adversaire, mais sans jamais fermer completement l'acces au cote oppose.\n"
        " \tPlacement des barrieres : Les barrieres doivent etre posees entre deux cases et doivent s'aligner avec les cases du plateau, formant un blocage orthogonal (horizontal ou vertical).\n"
        " \tTour par tour : A chaque tour, un joueur choisit soit de deplacer son pion, soit de placer une barriere, le tout en respectant les regles de placement et de deplacement.\n");
}


void afficher_scores() {
    printf("Voici les scores des joueurs\n");
}
