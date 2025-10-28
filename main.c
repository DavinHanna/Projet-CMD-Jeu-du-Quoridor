#include <stdio.h>
#include <wchar.h>

int nombre_de_joueurs() {
    int nbr;
    printf("Choisissez le nombre de joueurs: ");
    scanf("%d", &nbr);
    if (nbr !=2 || nbr !=4) {
        printf("Choisissez un nombre de joueurs valide:");
        scanf("%d",&nbr);
    }
    printf("Voulez vous lancer la partie a %d joueurs ?\n", nbr);
    return nbr;
}



int* choix_du_pion(int nombre_de_joueurs) {
    int a;
    int tab[nombre_de_joueurs];
    printf("Voici la table ANSI:\n\n");
    for (int i = 0; i < 256; i++) {
        printf("%3d: %c\t", i, (char)i);
        if ((i + 1) % 8 == 0) {
            printf("\n");
        }
    }
    for (int j=0; j<nombre_de_joueurs; j++) {
        printf("Choisissez le caractere que vous souhaitez: ");
        scanf("%d", &a);
        while (a<0 || a>255) {
            printf("Erreur! Veuillez un caractere valide: ");
            scanf("%d", &a);
            tab[j] = a;
        }
        printf("Voici votre pion pour la partie : %c\n", (char)a);

    }
    return tab;
}


int main() {
    int nbr = nombre_de_joueurs();
    int* tab;
    tab=choix_du_pion(nbr);
    return 0;

}