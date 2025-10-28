//
// Created by Mazouz Ilias on 30/10/2024.
//
#include <stdio.h>
#include "jeu.h"
#include "aide.h"
#include "menu.h"
#include <ctype.h>
#include<stdlib.h>
#include <string.h>
#include <time.h>
#include <dirent.h>

int jeu(Partie* partie) {
    //Variables pour la fin du jeu//
    int fin_de_partie = 0;

    while (!fin_de_partie) {
        // Affichage de la grille à chaque tour//
        affichageGrille(*partie);
        //Choix du joueur actuel//
        Joueur* joueur_actuel = &partie->joueursPartie[partie->tour % partie->nb_joueurs];
        tourjoueur(partie, joueur_actuel,fin_de_partie);
        partie->tour++;
    }

    return 0;
}





void tourjoueur(Partie* partie, Joueur* joueur,int fin_de_partie) {
    //Fonction Tour qui donne les options possibles au joueur //
    printf("C'est le tour de %s !\n", joueur->nom);

    // Affichage des informations sur le joueur//
    printf("Score: %d\n", joueur->score);
    printf("Barrieres restantes: %d\n", joueur->nb_de_barriere_restantes);

    //Action du joueur //
    int action;
    printf("Choisissez une action:\n");
    printf("1. Deplacer le pion\n");
    printf("2. Placer une barriere\n");
    printf("3. Sauvegarder le fichier\n");
    printf("4. Quitter le jeu\n");
    printf("Entrez votre choix: ");
    scanf("%d", &action);

    switch (action) {
        case 1:
            deplacementpion(partie, joueur);  // Appel à la fonction de déplacement du pion
        break;
        case 2:
            barriere(partie->grille);  // Appel à la fonction de placement de barrière
        break;
        case 3:
            sauvegarderPartie(partie);
        break;
        case 4:
            //Fin de partie//
            exit(0);
        default:
            printf("Action invalide.\n");
        //Relancer le tour si l'action est invalide//
        tourjoueur(partie, joueur,fin_de_partie);
        break;
    }

}

void affichageGrille(Partie partie) {
    //Alignement des points//
    printf(" ");
    //Boucle pour faire les coordonnées de l'axe des abscisses//
    for (char c = 'A'; c <= 'I'; c++) {
        printf(" %c  ", c);
    }
    printf("\n");

    //Boucle allant de 0 à 16 pour les coordonnées de l'axe des ordonnées //
    for (int i = 1; i < TAILLE; i++) {
        //On affiche un chiffre seulement si la case est paires//
        if (i % 2 == 1) {
            printf("%d ", i / 2 + 1);
        } else {
            //Espace pour les lignes impaires//
            printf("  ");
        }

        //Affiche chacune des cases de la grilles//
        for (int j = 1; j < TAILLE; j++) {
            // Affiche le caractère correspondant dans la grille//
            printf("%c ", partie.grille[i][j]);
        }
        printf("\n");
    }
}


void creationGrille(Partie* partie) {
    //Boucles pour réalisées la grille//
    for (int i = 1; i < TAILLE; i++) {
        for (int j = 1; j < TAILLE; j++) {
            if (i % 2 == 0 && j % 2 == 0) {
                // Cases de jeu//
                partie->grille[i][j] = '+';
            } else if (i % 2 == 0 && j % 2 == 1) {
                // Colonnes pour barrières verticales//
                partie->grille[i][j] = '-';
            } else if (i % 2 == 1 && j % 2 == 0) {
                // Lignes pour barrières horizontales
                partie->grille[i][j] = '|';
            } else {
                // Points de rencontre entre les deux axes//
                partie->grille[i][j] = ' ';
            }
        }
    }
}


void placementPion(Partie* partie) {
    // Position initiale du joueur 1
    partie->grille[17][9] = (char)partie->joueursPartie[0].pion;
    partie->joueursPartie[0].x = 17;
    partie->joueursPartie[0].y = 9;

    // Position initiale du joueur 2
    partie->grille[1][9] = (char)partie->joueursPartie[1].pion;
    partie->joueursPartie[1].x = 1;
    partie->joueursPartie[1].y = 9;

    //Si il y a 4 joueurs//
    if (partie->nb_joueurs == 4) {
        // Position initiale du joueur 3//
        partie->grille[9][1] = (char)partie->joueursPartie[2].pion;
        partie->joueursPartie[2].x = 9;
        partie->joueursPartie[2].y = 1;

        // Position initiale du joueur 4
        partie->grille[9][17] = (char)partie->joueursPartie[3].pion;
        partie->joueursPartie[3].x = 9;
        partie->joueursPartie[3].y = 17;
    }
}


void deplacementpion(Partie* partie, Joueur* joueur) {
    char direction;
    int x = joueur->x;
    int y = joueur->y;
    //Déplacement du pion//
    printf("Joueur %s, entrez la direction de votre mouvement (H pour haut, B pour bas, G pour gauche, D pour droite) : ", joueur->nom);
    scanf(" %c", &direction);

    // Calculer la nouvelle position en fonction de la direction choisie//
    int nX = x, nY = y;
    switch (direction) {
        case 'H':
            // Haut//
            nX = x - 2;
        if (partie->grille[nX+1][nY] == 'B') {
            nX += 2 ;
            printf("Barrière donc mouvement non valide\n");
        }
        break;
        case 'B':
            // Bas//
            nX = x + 2;
            if (partie->grille[nX-1][nY] == 'B') {
                nX += 2 ;
                printf("Barrière donc mouvement non valide\n");
            }
        break;
        case 'G':
            // Gauche//
            nY = y - 2;
            if (partie->grille[nX][nY+1] == 'B') {
                    nY += 2 ;
                    printf("Barrière donc mouvement non valide\n");
                }
        break;
        case 'D':
            // Droite//
            nY = y + 2;
            if (partie->grille[nX][nY-1] == 'B') {
                nX += 2 ;
                printf("Barrière donc mouvement non valide\n");
            }
        break;
        default:
            printf("Direction invalide. Veuillez entrer H, B, G ou D.\n");
        return;
    }

    // Vérifier si la nouvelle position est libre//
    if (nX >= 0 && nX < TAILLE && nY >= 0 && nY < TAILLE && partie->grille[nX][nY] == ' ') {
        // Vider l'ancienne case//
        partie->grille[x][y] = ' ';

        // Mettre à jour les coordonnées du joueur
        joueur->x = nX;
        joueur->y = nY;

        // Placer le pion à la nouvelle position
        partie->grille[nX][nY] = joueur->pion;

        printf("Déplacement réussi. Nouvelle position : (%d, %d).\n", nX, nY);
    } else {
        printf("Déplacement invalide.\n");
    }
}


void barriere(char grille[TAILLE][TAILLE]) {
    //Variables correspondant aux coordonées de la barrières//
    int ligne1, ligne2;
    char colon1, colon2;
    char direction;
    //Demander à l'utilisateur les coordonnées des barrières//
    printf("Taper la ligne de la première barrière (entre 1 et 9) : ");
    scanf("%d", &ligne1);
    printf("Taper la colonne de la première barrière (entre A et I) : ");
    scanf(" %c", &colon1);
    printf("Taper la ligne de la deuxième barrière (entre 1 et 9) : ");
    scanf("%d", &ligne2);
    printf("Taper la colonne de la deuxième barrière (entre A et I) : ");
    scanf(" %c", &colon2);
    printf("Entrez la direction de la barrière (G pour Gauche, D pour Droite, H pour Haut, B pour Bas) : ");
    scanf(" %c", &direction);


    //Ajuste les lignes pour la grille//
    ligne1 = (ligne1 - 1) * 2;
    ligne2 = (ligne2 - 1) * 2;

    //Converti les lettres en valeur numérique//
    colon1 = (toupper(colon1) - 'A') * 2;
    colon2 = (toupper(colon2) - 'A') * 2;


    // Placer la barrière selon la direction spécifiée, en vérifiant les indices//
    //Barrière verticale//
    if (direction == 'H' || direction == 'H') {
        if (colon1 > 0 && colon2 > 0) {
            //Vérification si il y'a une barrière à l'endroit où l'on place la barrière//
            if (grille[ligne1][colon1 - 1] == 'B' || grille[ligne2][colon2 - 1] == 'B' ) {
                printf("Il y' a déja une barrière à cette endroit choisissez une autre case\n");
            }
            grille[ligne1][colon1 - 1] = 'B';
            grille[ligne2][colon2 - 1] = 'B';
        }
        // Barrière horizontale//
    } else if (direction == 'B' || direction == 'b') {
        if (colon1 < TAILLE - 1 && colon2 < TAILLE - 1) {
            if (grille[ligne1][colon1 + 1] =='B' || grille[ligne2][colon2 + 1] == 'B' ) {
                printf("Il y'a déja une barrière à cette endroit choisissez une autre case\n");
            }
            grille[ligne1][colon1 + 1] = 'B';
            grille[ligne2][colon2 + 1] = 'B';
        }
        // Barrière verticale//
    } else if (direction == 'D' || direction == 'd') {
        if (ligne1 > 0 && ligne2 > 0) {
            if (grille[ligne1 - 1][colon1] == 'B' || grille[ligne2 - 1][colon2] == 'B') {
                printf("Il y'a déja une barrière à cette endroit choisissez une autre case\n");
            }

            grille[ligne1 - 1][colon1] = 'B';
            grille[ligne2 - 1][colon2] = 'B';
        }
        // Barrière horizontale//
    } else if (direction == 'G' || direction == 'g') {
        if (ligne1 < TAILLE - 1 && ligne2 < TAILLE - 1) {
            if (grille[ligne1 + 1][colon1] == 'B' || grille[ligne2 + 1][colon2] == 'B') {
                printf("Il y'a déja une barrière à cette endroit choisissez une autre cases\n");
            }
            grille[ligne1 + 1][colon1] = 'B';
            grille[ligne2 + 1][colon2] = 'B';
        }
    } else {
        printf("Direction invalide.\n");
    }
}


int lancer_la_partie() {
    printf("Lancer la partie\n");
    return 1;
}


int nombre_de_joueurs() {
    //Variable nombre de joueurs//
    int nb_joueurs = 0;
    //Demander au joueur de choisir le nombre de joueurs//
    printf("Combien y a-t-il de joueurs (2 ou 4) ?\n");
    scanf("%d", &nb_joueurs);
    while (nb_joueurs != 2 && nb_joueurs != 4) {
        printf("Erreur, il faut choisir soit 2 soit 4 joueurs\n");
        scanf("%d", &nb_joueurs);
    }
    return nb_joueurs;
}


void choix_des_adversaires(Partie *partie) {
    //Variables pour stocker le nom des joueurs et leurs temps//
    char fileName[100] = "./partiesSauvegardees/Partie";
    char dateHeure[11];
    getDateTime(dateHeure);

    strcat(fileName, dateHeure);
    strcat(fileName, "-");
    printf("FONCTION");
    char nbj[2];
    sprintf(nbj, "%d", partie->nb_joueurs);
    strcat(fileName, nbj);

    printf("filename %s \n",fileName);
    for (int i = 0; i < partie->nb_joueurs; i++) {
        printf("Joueur %d : Vous pouvez choisir de jouer en tant que : \n 1. Humain \n 2. Robot\n", i + 1);

        scanf("%d", &partie->joueursPartie[i].typeJ);

        while (partie->joueursPartie[i].typeJ != 1 && partie->joueursPartie[i].typeJ != 2) {
            printf("Vous devez choisir soit 1 (Humain) soit 2 (Robot)\n");

            scanf("%d", &partie->joueursPartie[i].typeJ);
        }

        if (partie->joueursPartie[i].typeJ == 1) {
            printf("Joueur %d : Veuillez saisir votre pseudo \n", i + 1);
            scanf("%s", &partie->joueursPartie[i].nom);
        } else {
            printf("Joueur %d est un robot.\n", i + 1);
            sprintf(partie->joueursPartie[i].nom, "R%d", i);
        }
        strcat(fileName, "-");
        strcat(fileName, partie->joueursPartie[i].nom);

        printf("Voici la table ANSI:\n\n");
        for (int j = 0; j < 256; j++) {
            printf("%3d: %c\t", j, (char)j);
            if ((j + 1) % 8 == 0) {
                printf("\n");
            }
        }
        int a;
        printf("Choisissez l'index du caractère que vous souhaitez: ");
        scanf("%d", &a);
        while (a<0 || a>255) {
            printf("Erreur!");
            scanf("%d", &a);
        }
        partie->joueursPartie[i].pion = a;
        printf("Voici votre pion pour la partie : %c\n", (char)partie->joueursPartie[i].pion);
        partie->joueursPartie[i].nb_de_barriere_restantes = 20 / partie->nb_joueurs;

    }
    printf("Partie.fichier =  %s \n",partie->fichier );
    strcpy(partie->fichier, strcat(fileName, ".txt"));
    printf("filename %s \n",fileName);
    printf("Partie.fichier =  %s \n",partie->fichier );
    //return partie;
}


void saisie_des_noms(int nb_joueurs, int choix[]) {
    char noms[4][50];
    //Demander au joueur de choisir le nom des joueurs//
    for (int i = 0; i < nb_joueurs; i++) {
        if (choix[i] == 1) {
            printf("Joueur %d : Veuillez saisir votre pseudo \n", i + 1);
            scanf("%s", noms[i]);
        } else {
            printf("Joueur %d est un robot.\n", i + 1);
        }
    }
}


void reprendre_partie() {
    printf("Reprise de la partie sauvegardée...\n");
}
void sauvegarderPartie(Partie* partie) {
    //Création du nom du fichier pour la sauvegarde//
    printf("sauvegarde dans filename=%s \n",partie->fichier);
    FILE *file = fopen(partie->fichier, "w");
    if (!file) {
        printf("Erreur lors de l'ouverture du fichier pour sauvegarder la grille.\n");
        return;
    }

    //Strockage de la grille dans le fichier//
    for (int i = 1; i < TAILLE; i++) {
        for (int j = 1; j < TAILLE; j++) {
            fputc(partie->grille[i][j], file);
        }
        fputc('\n', file);
    }

    //Stockage des informations des joueurs dans le fichier//
    fprintf(file, "%d\n", partie->nb_joueurs);
    for (int i = 0; i < partie->nb_joueurs; i++) {
        fprintf(file, "%s ", partie->joueursPartie[i].nom);
        fprintf(file,"%d ",partie->joueursPartie[i].typeJ);
        fprintf(file, "%d ", partie->joueursPartie[i].pion);
        fprintf(file, "%d ", partie->joueursPartie[i].nb_de_barriere_restantes);
        fprintf(file, "%d %d\n", partie->joueursPartie[i].x, partie->joueursPartie[i].y);
    }

    fclose(file);
}

void chargerPartie(Partie* partie) {
    //Chargement d'une partie sauvegardée//
    strcpy(partie->fichier, "./partiesSauvegardees/");
    char fichier[100];

    //Choix d'une partie à charger//
    listerPartiesSauvergardee();
    //On copie le nom du fichier choisi puis on le lance//
    printf("Quelle partie souhaitez-vous reprendre? (utilisez CTRL+C / CTRL-V en selectionnant la partie souhaitee): ");
    scanf("%s", &fichier);
    strcat(partie->fichier, fichier);
    printf("Vous avez selectionne la partie %s \n", partie->fichier);

    //On lance le fichier choisis//
    FILE *file = fopen(partie->fichier, "r");
    if (!file) {
        printf("Erreur lors de l'ouverture du fichier pour charger la grille.\n");
        return;
    }
    //On initialise la grille à partir du fichier//
    for (int i = 1; i < TAILLE; i++) {
        for (int j = 1; j < TAILLE; j++){
            partie->grille[i][j] = fgetc(file);
        }
        fgetc(file);
    }

    //On initialise les informations des joueurs à partir du fichier//
    fscanf(file,"%d\n", &partie->nb_joueurs);
    for (int i = 0; i <= partie->nb_joueurs; i++) {
        fscanf(file,"%s %d %d %d %d %d\n",
            &partie->joueursPartie[i].nom,
            &partie->joueursPartie[i].typeJ,
            &partie->joueursPartie[i].pion,
            &partie->joueursPartie[i].nb_de_barriere_restantes,
            &partie->joueursPartie[i].x ,
            &partie->joueursPartie[i].y);
    }
    //Fermer le fichier//
    fclose(file);
}

void listerPartiesSauvergardee () {
    printf("Voici la liste de parties sauvegardées:\n");
    struct dirent *dir;
    // opendir() renvoie un pointeur de type DIR.
    DIR *d = opendir("./partiesSauvegardees");
    if (d) {
        while ((dir = readdir(d)) != NULL)
        {
            if (dir->d_name[0] != '.') {
                printf("%s\n", dir->d_name);
            }
        }
        closedir(d);
    }
}

int verifier_joueur(const char *filename, const char *nom, int *score) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Erreur lors de l'ouverture du fichier des joueurs.\n");
        return 0;
    }
    Joueur joueur;
    while (fscanf(file, "%49s %d", joueur.nom, &joueur.score) != EOF) {
        if (strcmp(joueur.nom, nom) == 0) {
            *score = joueur.score;
            fclose(file);
            return 1;  // Joueur trouvé
        }
    }
    fclose(file);
    return 0;
}



void ajouter_joueur(const char *filename, const char *nom) {
    FILE *file = fopen(filename, "a");
    if (!file) {
        printf("Erreur lors de l'ouverture du fichier des joueurs.\n");
        return;
    }
    // Ajouter le joueur avec un score initial de 0//
    fprintf(file, "%s %d\n", nom, 0);
    fclose(file);
}

void verifier_noms(int nb_joueurs) {
    Joueur joueurs[nb_joueurs];
    char nom_fichier[] = "scores.txt"; // Fichier contenant les scores
    FILE *fichier = fopen(nom_fichier, "r");

    if (!fichier) {
        printf("Aucun fichier de scores trouvé. Tous les joueurs commencent avec un score de 0.\n");
        for (int i = 0; i < nb_joueurs; i++) {
            joueurs[i].score = 0;
        }
        return;
    }

    // Lecture des scores depuis le fichier
    Joueur joueur_fichier;
    while (fscanf(fichier, "%49s %d", joueur_fichier.nom, &joueur_fichier.score) == 2) {
        for (int i = 0; i < nb_joueurs; i++) {
            if (strcmp(joueurs[i].nom, joueur_fichier.nom) == 0) {
                joueurs[i].score = joueur_fichier.score;
                break;
            }
        }
    }

    fclose(fichier);

    // Afficher les scores des joueurs//
    printf("Scores des joueurs :\n");
    for (int i = 0; i < nb_joueurs; i++) {
        printf("- %s : %d points\n", joueurs[i].nom, joueurs[i].score);
    }
}

void afficherJoueursPartie(Partie partie) {
    //Affichage des joueurs de la partie//
    printf("========== Liste de joueurs de la partie ============ \n");
    for (int i = 0; i < partie.nb_joueurs; i++) {
        printf("Joueur %d\n \tType : %d \n \tNom : %s \n \tPion : %c \n \tScore : %d \n \tX : %d \n \tY : %d \n",
            i + 1,
            partie.joueursPartie[i].typeJ,
            partie.joueursPartie[i].nom,
            (char)partie.joueursPartie[i].pion,
            partie.joueursPartie[i].score,
            partie.joueursPartie[i].x, partie.joueursPartie[i].y);
    }
}



void getDateTime(char* buffer) {
    // Obtenir l'heure actuelle//
    time_t rawtime;
    struct tm *timeinfo;
    // Obtenir l'heure brute//
    time(&rawtime);
    // Convertir en structure `tm`//
    timeinfo = localtime(&rawtime);

    // Formater la date et l'heure en "j/m/y HeureMinute"
    strftime(buffer, 11, "%y%m%d%H%M", timeinfo);

    // Afficher le résultat//
    printf("Date et heure formatée : %s\n", buffer );
}
