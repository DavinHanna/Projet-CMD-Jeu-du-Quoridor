#include <stdio.h>
#define TAILLE 9

int verifierVictoire(int grille[TAILLE][TAILLE], int joueur) {
    if (joueur == 1) {
        for (int j = 0; j < TAILLE; j++) {
            if (grille[8][j] == 1) {
                return 1;
            }
        }
    } else if (joueur == 2) {
        for (int j = 0; j < TAILLE; j++) {
            if (grille[0][j] == 2) {
                return 1;
            }
        }
    } else if (joueur == 3) {
        for (int i = 0; i < TAILLE; i++) {
            if (grille[i][8] == 3) {
                return 1;
            }
        }
    } else if (joueur == 4) {
        for (int i = 0; i < TAILLE; i++) {
            if (grille[i][0] == 4) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    int grille[TAILLE][TAILLE] = {0};
    grille[0][4] = 2;
    grille[8][4] = 1;
    grille[4][0] = 4;
    grille[4][8] = 3;
    grille[8][4] = 1;
    if (verifierVictoire(grille, 1)) {
        printf("Victoire du joueur 1 !!!\n");
    }
    grille[0][4] = 2;
    if (verifierVictoire(grille, 2)) {
        printf("Victoire du joueur 2 !!!\n");
    }
    return 0;
}
