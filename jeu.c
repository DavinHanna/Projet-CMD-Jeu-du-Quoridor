
#include <stdio.h>
#include "jeu.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <dirent.h>



int jouerPartie(Partie* partie) {
    /****************************************************************************************/
    // fonction de jeu avec les actions de tour, de déplacement et de placement des barrières
    /*****************************************************************************************/
    // Initialisation des variables//
    srand(time(NULL));

    int joueur_gagnant = -1;
    // Définir un joueur au hasard comme premier joueur à jouer
    partie->tour = rand() % partie->nb_joueurs;

    int fin_de_partie = 0;

    if ( !(0 <= partie->tour && partie->tour < partie->nb_joueurs)) {
        srand(time(NULL));
        partie->tour = rand() % partie->nb_joueurs;
    }

    // Boucle de jeu en continuant tant que la partie n'est pas terminée//
    while (!fin_de_partie) {

        // Affichage de la grille à chaque tour
        affichageGrille(*partie);

        // Sélection du joueur à jouer//
        Joueur* joueur_actuel = &partie->joueursPartie[partie->tour];

        // Appel à la fonction tourjoueur pour gérer le tour de ce joueur//
        fin_de_partie = tourJoueur(partie, joueur_actuel);

        // Vérification de conditions de fin de part//
        if (victoire(partie)) {
            fin_de_partie = 1;
            joueur_gagnant = partie->tour;
        }

        // Changer de tour//
        if (partie->tour < partie->nb_joueurs-1) {
            partie->tour++;
        }
        else {
            partie->tour=0;
        }
    }
    if (joueur_gagnant != -1) {
        affichageGrille(*partie);
    }
    // Une fois la partie finie, on affiche un message//
    printf("La partie est terminee !\n");
    return 0;
}



int tourJoueur(Partie* partie, Joueur* joueur) {
    /****************************************************************************************/
    // fonction de jeu avec les actions de tour, de déplacement et de placement des barrières
    /*****************************************************************************************/
    //Informations sur le joueur//
    printf("\tC'est le tour de %s (son pion est %c )!\n", joueur->nom, joueur->pion);
    printf("\tBarrieres restantes: %d\n", joueur->nb_de_barriere_restantes);
    printf("\tCredit annulation: %d\n", joueur->credit_annuler);

    // Demande de l'action à effectuer (déplacer le pion ou poser une barrière)//
    char action;
    while(1) {
        printf("==========================\n");
        printf("\tChoisissez une action:\n");
        printf("\t1. Deplacer le pion\n");
        printf("\t2. Placer une barriere\n");
        printf("\t3. Sauter le tour\n");
        printf("\t4. Annuler le coup precedent)\n");
        printf("\t5. Arreter la partie\n");
        printf("\tVeuillez entrer votre choix (entre 1 et 5):");
        scanf(" %c", &action);
        while (getchar() != '\n');
        switch (action) {
            case '1':
                deplacementPion(partie);
                return 0;
            case '2': {

                if (placementBarriere(partie)) {
                    return 0;
                }
                break;
            }
            case '3':
                return 0;
            case '4':
                annulerCoupPrecedent(partie);
            return 0;
            case '5':
                sauvegarderPartie(partie);
                return 1;
            default:
                printf("\033[1;31m");
                printf("Action invalide. Essayez a nouveau.\n");
                printf("\033[0m");
        }
    }
}
// afficher la grille
void affichageGrille(Partie partie) {
    /****************************************************************************************/
    // fonction qui affiche la grille
    /*****************************************************************************************/
    printf("====================================================\n");
    printf("\t\tLa grille de jeu est : \n");
    printf("====================================================\n");
    //Mise au point de l'alignement des lettres en lignes //
    printf("\t ");
    //Boucle pour faire les coordonnées de A à I//
    for (char c = 'A'; c <= 'I'; c++) {
        printf(" %c  ", c);
    }
    printf("\n");

    //Boucle allant de 0 à 16 pour les coordonnées de l'axe des ordonnées //
    for (int i = 1; i < TAILLE; i++) {
        //On affiche un chiffre seulement si la case est paires//
        if (i % 2 == 1) {
            printf("\t%d ", i / 2 + 1);
        } else {
            //Espace pour les lignes impaires//
            printf("\t  ");
        }

        //Affiche chacune des cases de la grilles//
        for (int j = 1; j < TAILLE; j++) {
            // Affiche le caractère correspondant dans la grille//
            printf("%c ", partie.grille[i][j]);
        }
        printf("\n");
    }
    printf("====================================================\n");
}


void creationGrille(Partie* partie) {
    /****************************************************************************************/
    // fonction qui crée la grille vide
    /*****************************************************************************************/
    //Deux boucles qui vont permettre de réaliser la grille //
    for (int i = 1; i < TAILLE; i++) {
        for (int j = 1; j < TAILLE; j++) {
            if (i % 2 == 0 && j % 2 == 0) {
                //Intersection entre ligne et colonne//
                partie->grille[i][j] = '+';
            } else if (i % 2 == 0 && j % 2 == 1) {
                // Colonnes pour barrières horizontales//
                partie->grille[i][j] = '-';
            } else if (i % 2 == 1 && j % 2 == 0) {
                // Lignes pour barrières verticales//
                partie->grille[i][j] = '|';
            } else {
                //Case de jeus//
                partie->grille[i][j] = ' ';
            }
        }
    }
}

void placementPion(Partie* partie) {
    /****************************************************************************************/
    // fonction pour placer les pions au début de la partie
    /*****************************************************************************************/
    // Position initiale du joueur 1
    partie->grille[17][9] = (char)partie->joueursPartie[0].pion;
    partie->joueursPartie[0].x = 17;
    partie->joueursPartie[0].y = 9;

    // Position initiale du joueur 2
    partie->grille[1][9] = (char)partie->joueursPartie[1].pion;
    partie->joueursPartie[1].x = 1;
    partie->joueursPartie[1].y = 9;

    if (partie->nb_joueurs == 4) {
        // Position initiale du joueur 3
        partie->grille[9][1] = (char)partie->joueursPartie[2].pion;
        partie->joueursPartie[2].x = 9;
        partie->joueursPartie[2].y = 1;

        // Position initiale du joueur 4
        partie->grille[9][17] = (char)partie->joueursPartie[3].pion;
        partie->joueursPartie[3].x = 9;
        partie->joueursPartie[3].y = 17;
    }
}

void deplacementPion(Partie* partie) {
    /****************************************************************************************/
    // fonction pour déplacer les pions
    /*****************************************************************************************/
    //Création des variables pour les positions du pion//
    char direction;
    int x = partie->joueursPartie[partie->tour].x;
    int y = partie->joueursPartie[partie->tour].y;
    int newX , newY;

    int deplacementPossible = 0;
    while (!deplacementPossible) {
        //Nouvelle direction//
        newX = x, newY = y;
        printf("Joueur %s, entrez la direction de votre mouvement (H pour haut, B pour bas, G pour gauche, D pour droite) : ", partie->joueursPartie[partie->tour].nom);
        scanf(" %c", &direction);
        while (getchar() != '\n');


        // Calculer la nouvelle position en fonction de la direction choisie en prenant en compte les positions//
        switch (direction) {
            case 'H':  // Haut
                newX = x - 2;
            if (newX > 0 && partie->grille[x-1][y]=='-') {
                deplacementPossible = 1;
            }
            break;
            case 'B':  // Bas
                newX = x + 2;
            if (newX < TAILLE && partie->grille[x+1][y]=='-') {
                deplacementPossible = 1;
            }
            break;
            case 'G':  // Gauche
                newY = y - 2;
            if (newY > 0 && partie->grille[x][y-1]=='|') {
                deplacementPossible = 1;
            }
            break;
            case 'D':  // Droite
                newY = y + 2;
            if (newY < TAILLE  && partie->grille[x][y+1]=='|') {
                deplacementPossible = 1;
            }
            break;
            default:
                printf("\033[1;31m");
                printf("Direction invalide. Veuillez entrer H, B, G ou D !\n");
                printf("\033[0m");
        }


        if (deplacementPossible && partie->grille[newX][newY] == ' ') {

            // Déplacement valide : mettre à jour la grille//
            //Sauvegarde des positions précedentes//
            partie->coup_precedent.type_de_coup = 'P';
            partie->coup_precedent.p_x = partie->joueursPartie[partie->tour].x;
            partie->coup_precedent.p_y = partie->joueursPartie[partie->tour].y;
            // Vider l'ancienne case//
            partie->grille[x][y] = ' ';

            // Mettre à jour les coordonnées du joueur//
            partie->joueursPartie[partie->tour].x = newX;
            partie->joueursPartie[partie->tour].y = newY;
            partie->grille[newX][newY] = partie->joueursPartie[partie->tour].pion; // Placer le pion à la nouvelle position

            // Mettre à jour les coordonnées du joueur//
            printf("\t Deplacement reussi.\n");
        } else if (deplacementPossible) {
            //printf("il y a un pion adversaire à sauter.\n");
            int sauterPossible = 0;
            switch (direction) {
                case 'H':  // Haut
                    newX = newX - 2;
                if (newX > 0 && partie->grille[x-3][y]=='-' && partie->grille[newX][newY] == ' ') {
                    sauterPossible = 1;
                }
                break;
                case 'B':  // Bas
                    newX = newX + 2;
                if (newX < TAILLE && partie->grille[x+3][y]=='-' && partie->grille[newX][newY] == ' ') {
                    sauterPossible = 1;
                }
                break;
                case 'G':  // Gauche
                    newY = newY - 2;
                if (newY > 0 && partie->grille[x][y-3]== '|' && partie->grille[newX][newY] == ' ') {
                    sauterPossible = 1;
                }
                break;
                case 'D':  // Droite
                    newY = newY + 2;
                if (newY < TAILLE  && partie->grille[x][y+3]=='|' && partie->grille[newX][newY] == ' ' ) {
                    sauterPossible = 1;
                }
                default:
                    break;
            }
            if (sauterPossible) {
                partie->coup_precedent.type_de_coup = 'P';
                partie->coup_precedent.p_x = partie->joueursPartie[partie->tour].x;
                partie->coup_precedent.p_y = partie->joueursPartie[partie->tour].y;
                partie->grille[x][y] = ' ';
                partie->joueursPartie[partie->tour].x = newX;
                partie->joueursPartie[partie->tour].y = newY;
                partie->grille[newX][newY] = partie->joueursPartie[partie->tour].pion;

                //printf("saut effectue\n");
            } else {
                printf("\033[1;31m");
                printf("Deplacement invalide! \n");
                printf("\033[0m");
                deplacementPossible = 0;
                }
        } else {
            printf("\033[1;31m");
            printf("Deplacement invalide! \n");
            printf("\033[0m");
            deplacementPossible = 0;
        }
    }
}
// fonction de placement des barrières
int placementBarriere(Partie* partie) {
    /****************************************************************************************/
    // fonction pour placer des barrières
    /*****************************************************************************************/

    //Variables correspondant aux coordonées de la barrières//
    int ligne1,x1 = 0,x2 = 0,y1 = 0,y2= 0;
    char colon1;
    char direction;
    //Verification si il y a des barrières restantes//
    if (partie->joueursPartie[partie->tour].nb_de_barriere_restantes> 0) {
        printf("Entrez la direction de la barriere (H pour Horizontale, V pour Verticale) : ");
        scanf(" %c", &direction);
        while (getchar() != '\n');
        if (direction == 'H') {
            printf("En dessous de quelle ligne souhaitez vous placer la barriere horizontale (entre 1 et 8) : ");
            scanf("%d", &ligne1);
            while (getchar() != '\n');
            printf("Indiquez la colonne de gauche de la barriere horizontale (entre A et H) : ");
            scanf(" %c", &colon1);
            while (getchar() != '\n');

            x1 = (ligne1) * 2;
            x2 = x1;
            //Converti les lettres en valeur numérique//
            y1 = (toupper(colon1) - 'A') * 2 + 1;
            y2 = y1+2;
        }
        else if (direction == 'V') {
            printf("A droite de quelle colonne souhaitez vous placer la barriere verticale (entre A et H) : ");
            scanf(" %c", &colon1);
            while (getchar() != '\n');
            printf("Indiquez la ligne du haut de la barriere verticale (entre 1 et 8) : ");
            scanf(" %d", &ligne1);
            while (getchar() != '\n')

            x1 = ligne1 * 2 - 1;
            x2 = x1 + 2;

            //Converti les lettres en valeur numérique//
            y1 = ((toupper(colon1) - 'A')+1) * 2;
            y2 = y1;
        }

        //printf("les coordonnees des barierres sont : (%d %d) (%d %d) \n",x1,y1,x2,y2);

        if (1 <= x1 && x1 <= TAILLE-1 &&
            1 <= x2 && x2 <= TAILLE-1 &&
            1 <= y1 && y1 <= TAILLE-1 &&
            1 <= y2 && y2 <= TAILLE-1 &&
            partie->grille[x1][y1] != 'B' &&
            partie->grille[x2][y2] != 'B')
        {
            //Stocker le coup //
            partie->coup_precedent.type_de_coup = 'B';
            if (direction == 'H') {
                partie->coup_precedent.barriere = '-';
            }
            else {
                partie->coup_precedent.barriere = '|';
            }

            partie->coup_precedent.b1_x = x1;
            partie->coup_precedent.b1_y = y1;
            partie->coup_precedent.b2_x = x2;
            partie->coup_precedent.b2_y = y2;

            //On place les barrières dans la grille//
            partie->grille[x1][y1] = 'B';
            partie->grille[x2][y2] = 'B';
            partie->joueursPartie[partie->tour].nb_de_barriere_restantes--;
            return 1;
        }
        else
        {
            printf("\033[1;31m");
            printf("Il n'est pas possible de mettre une barriere a ces coordonees\n");
            printf("\033[0m");
            return 0;
        }
    }
    else {
        printf("Vous ne pouvez plus utuliser votre barrières.\n");
        return 0;
    }
}

int lancerPartie(Partie* partie) {
    /****************************************************************************************/
    // fonction qui permet de lancer la partie dans le menu
    /*****************************************************************************************/
    printf("Lancer la partie\n");
    // Récupérer le nombre de joueurs et les adversaires
    partie->nb_joueurs = nombreDeJoueurs();
    choix_des_adversaires(partie);
    afficherJoueursPartie(*partie);

    printf("La partie commence !\n");
    creationGrille(partie);
    placementPion(partie);

    jouerPartie(partie);
    return 1;
}


int nombreDeJoueurs() {
    /****************************************************************************************/
    // fonction pour récupérer le nombre de joueurs
    /*****************************************************************************************/
    int nb_joueurs = 0;
    printf("Combien y a-t-il de joueurs (2 ou 4) ?\n");
    do {
        if (scanf("%d", &nb_joueurs) != 1) {
            printf("\033[1;31m");
            printf("\tErreur ! Entrez un nombre valide !\n");
            printf("\033[0m");
            // Nettoyer le buffer//
            while (getchar() != '\n');
            // Réinitialiser choix pour forcer la répétition//
            nb_joueurs = 0;
        } else if (nb_joueurs != 2 && nb_joueurs != 4) {
            printf("\033[1;31m");
            printf("Erreur, il faut choisir soit 2 soit 4 joueurs\n");
            printf("\033[0m");
        }
    } while (nb_joueurs != 2 && nb_joueurs != 4);
    while (getchar() != '\n');
    return nb_joueurs;
}


void choix_des_adversaires(Partie *partie) {
    /****************************************************************************************/
    // fonction qui permet de créer le fichier de la partie, le type, le nom et le nombre des joueurs.
    /*****************************************************************************************/
    char fileName[100] = "./partiesSauvegardees/Partie";

    char dateHeure[11];
    getDateTime(dateHeure);
    strcat(fileName, dateHeure);
    strcat(fileName, "-");
    char nbj[2];
    sprintf(nbj, "%d", partie->nb_joueurs);
    strcat(fileName, nbj);

    for (int i = 0; i < partie->nb_joueurs; i++) {
        printf("Joueur %d : Vous pouvez choisir de jouer en tant que : \n 1. Humain \n 2. Robot\n", i + 1);
        do {
            if (scanf("%d", &partie->joueursPartie[i].typeJ) != 1) {
                printf("\033[1;31m");
                printf("\tErreur ! Entrez un nombre valide !\n");
                printf("\033[0m");
                while (getchar() != '\n'); // Nettoyer le buffer
                partie->joueursPartie[i].typeJ = 0; // Réinitialiser choix pour forcer la répétition
            } else if (partie->joueursPartie[i].typeJ != 1 && partie->joueursPartie[i].typeJ != 2) {
                printf("\033[1;31m");
                printf("Vous devez choisir soit 1 (Humain) soit 2 (Robot)\n\n");
                printf("\033[0m");
            }
        }
        while (partie->joueursPartie[i].typeJ != 1 && partie->joueursPartie[i].typeJ != 2);
        while (getchar() != '\n');
        if (partie->joueursPartie[i].typeJ == 1) {
            printf("Joueur %d : Veuillez saisir votre pseudo \n", i + 1);
            scanf("%s", &partie->joueursPartie[i].nom);
        } else {
            printf("Joueur %d est un robot, il n'a pas de nom\n", i + 1);
            sprintf(partie->joueursPartie[i].nom, "R%d", i);
        }
        strcat(fileName, "-");
        strcat(fileName, partie->joueursPartie[i].nom);

        printf("Voici la table ANSI:\n\n");
        for (int j = 33; j < 255; j++) {
            printf("%3d: %c\t", j, (char)j);
            if ((j + 1) % 8 == 0) {
                printf("\n");
            }
        }
        printf("\n");
        partie->joueursPartie[i].pion = 0;
        printf("Choisissez l'index du caractere que vous souhaitez utiliser comme pion (un nombre en 34 et 255): ");
        do {
            if (scanf("%d", &partie->joueursPartie[i].pion) != 1) {
                printf("\033[1;31m");
                printf("\tErreur ! Entrez un nombre valide !\n");
                printf("\033[0m");
                while (getchar() != '\n'); // Nettoyer le buffer*
                partie->joueursPartie[i].pion = 0;
            } else {
                if (!(33 < partie->joueursPartie[i].pion && partie->joueursPartie[i].pion < 255)) {
                    printf("\033[1;31m");
                    printf("\tErreur! Veuillez un caractere valide (entre 33 et 254): \n");
                    printf("\033[0m");
                }
            }
        } while (!(33 < partie->joueursPartie[i].pion && partie->joueursPartie[i].pion < 255));
        while (getchar() != '\n');
        printf("Voici votre pion pour la partie : %c\n", (char)partie->joueursPartie[i].pion);
        partie->joueursPartie[i].nb_de_barriere_restantes = 20 / partie->nb_joueurs;
        partie->joueursPartie[i].gagnant = 0;
        partie->joueursPartie[i].credit_annuler = 1;

        int score = 0;
        if (!existeScoreJoueur(partie->joueursPartie[i].nom, &score)) {
            ajouterScoreJoueur(partie->joueursPartie[i].nom);
        }
        partie->joueursPartie[i].score = score;
    }
    strcpy(partie->fichier, strcat(fileName, ".txt"));
}

void saisie_des_noms(int nb_joueurs, int choix[]) {
    /****************************************************************************************/
    // fonction qui permet de saisir les noms des joueurs
    /*****************************************************************************************/
    char noms[4][50];

    for (int i = 0; i < nb_joueurs; i++) {
        if (choix[i] == 1) {
            printf("Joueur %d : Veuillez saisir votre pseudo \n", i + 1);
            scanf("%s", noms[i]);
        } else {
            printf("Joueur %d est un robot.\n", i + 1);
        }
    }
}


void sauvegarderPartie(Partie* partie) {
    /****************************************************************************************/
    // fonction qui permet de sauvegarder la grille dans un fichier
    /*****************************************************************************************/
    FILE *file = fopen(partie->fichier, "w");
    if (!file) {
        printf("\033[1;31m");
        printf("Erreur lors de l'ouverture du fichier pour sauvegarder la grille.\n");
        printf("\033[0m");
        return;
    }

    for (int i = 1; i < TAILLE; i++) {
        for (int j = 1; j < TAILLE; j++) {
            fputc(partie->grille[i][j], file);
        }
        fputc('\n', file);
    }

    //Sauvegarde des informations du joueur//
    fprintf(file, "%d\n", partie->nb_joueurs);
    for (int i = 0; i < partie->nb_joueurs; i++) {
        fprintf(file, "%s ", partie->joueursPartie[i].nom);
        fprintf(file,"%d ",partie->joueursPartie[i].typeJ);
        fprintf(file, "%d ", partie->joueursPartie[i].pion);
        fprintf(file, "%d ", partie->joueursPartie[i].nb_de_barriere_restantes);
        fprintf(file, "%d ", partie->joueursPartie[i].credit_annuler);
        fprintf(file, "%d %d\n", partie->joueursPartie[i].x, partie->joueursPartie[i].y);
    }
    fprintf(file, "%d\n", partie->tour);
    fclose(file);
}

int chargerPartie(Partie* partie) {
    /****************************************************************************************/
    // fonction qui permet de charger une partie sauvegardee
    /*****************************************************************************************/
    strcpy(partie->fichier, "./partiesSauvegardees/");
    char fichier[100];

    //Choix de la partie qui sera chargée//
    listerPartiesSauvergardee();
    printf("\tQuelle partie souhaitez-vous reprendre? (utilisez CTRL+C / CTRL-V en selectionnant la partie souhaitee): ");
    scanf("%s", &fichier);
    strcat(partie->fichier, fichier);
    printf("\t\tVous avez selectionne la partie %s \n", partie->fichier);

    FILE *file = fopen(partie->fichier, "r");
    if (!file) {
        printf("\033[1;31m");
        printf("Erreur lors de l'ouverture du fichier pour charger la grille.\n");
        printf("\033[0m");
        return 0;
    }
    //Initisalisation de la partie//
    for (int i = 1; i < TAILLE; i++) {
        for (int j = 1; j < TAILLE; j++){
            partie->grille[i][j] = fgetc(file);
        }
        fgetc(file);
    }
    fscanf(file,"%d\n", &partie->nb_joueurs);
    for (int i = 0; i < partie->nb_joueurs; i++) {
        fscanf(file,"%s %d %d %d %d %d %d\n",
            &partie->joueursPartie[i].nom,
            &partie->joueursPartie[i].typeJ,
            &partie->joueursPartie[i].pion,
            &partie->joueursPartie[i].nb_de_barriere_restantes,
            &partie->joueursPartie[i].credit_annuler,
            &partie->joueursPartie[i].x ,
            &partie->joueursPartie[i].y);

        int score = 0;
        if (!existeScoreJoueur(partie->joueursPartie[i].nom, &score)) {
            ajouterScoreJoueur(partie->joueursPartie[i].nom);
        }
        partie->joueursPartie[i].score = score;
    }
    fscanf(file,"%d", &partie->tour);
    fclose(file);
    return 1;
}

void listerPartiesSauvergardee () {
    /****************************************************************************************/
    // fonction pour lancer la liste des parties sauvegardees dans le dossier./partiesSauvegardees/
    /*****************************************************************************************/
    printf("========== Voici la liste de parties sauvegardees: ==========\n");
    struct dirent *dir;
    // opendir() renvoie un pointeur de type DIR.
    DIR *d = opendir("./partiesSauvegardees");
    if (d) {
        while ((dir = readdir(d)) != NULL)
        {
            if (dir->d_name[0] != '.') {
                printf("\t\t%s\n", dir->d_name);
            }
        }
        closedir(d);
    }
}

int existeScoreJoueur(const char *nom, int *score) {
    /****************************************************************************************/
    // fonction qui permet de savoir si un joueur existe ou non
    /*****************************************************************************************/
    char filename[] = "scores.txt";
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("\033[1;31m");
        printf("Erreur lors de l'ouverture du fichier des joueurs.\n");
        printf("\033[0m");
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
    return 0;  // Joueur non trouvé
}


void ajouterScoreJoueur(const char *nom) {
    /****************************************************************************************/
    // fonction qui perlet de rajouter un joueur au fichier des scores
    /*****************************************************************************************/
    char filename[] = "scores.txt";
    FILE *file = fopen(filename, "a");
    if (!file) {
        printf("\033[1;31m");
        printf("Erreur lors de l'ouverture du fichier des joueurs.\n");
        printf("\033[0m");
        return;
    }
    fprintf(file, "%s %d\n", nom, 0);  // Ajouter le joueur avec un score initial de 0
    fclose(file);
}

void ajouterScoreVictoire(Joueur* joueurGagnant) {
    /****************************************************************************************/
    // fonction qui permet de rajouter les points aux joueurs
    /*****************************************************************************************/
    char scoreFilename[] = "scores.txt";
    char scoreNewFilename[] = "score_new.txt";

    printf("- %s : %d points\n", joueurGagnant->nom, joueurGagnant->score);
    FILE *fichierScore = fopen(scoreFilename, "r");

    if (!fichierScore) {
        printf("Aucun fichier de scores trouve. Tous les joueurs commencent avec un score de 0.\n");
        return;
    }

    FILE *fileScoreNew = fopen(scoreNewFilename, "w");
    if (!fileScoreNew) {
        printf("\033[1;31m");
        printf("Erreur lors de l'ouverture du fichier des joueurs.\n");
        printf("\033[0m");
        return;
    }

    Joueur joueurFichier;
    //printf("Scores des joueurs :\n");
    while (fscanf(fichierScore, "%49s %d", joueurFichier.nom, &joueurFichier.score) == 2) {
        //printf("- %s : %d points\n", joueurFichier.nom, joueurFichier.score);
        if (strcmp(joueurFichier.nom,joueurGagnant->nom) ==0 ) {
            fprintf(fileScoreNew, "%s %d\n", joueurGagnant->nom, joueurGagnant->score);
        }
        else {
            fprintf(fileScoreNew, "%s %d\n", joueurFichier.nom, joueurFichier.score);
        }
    }

    fclose(fichierScore);
    fclose(fileScoreNew);

    remove(scoreFilename);
    rename(scoreNewFilename, scoreFilename);
}

void afficherScoresJoueurs(void) {
    /****************************************************************************************/
    // fonction qui permet d'afficher les scores des joueurs
    /*****************************************************************************************/
    char nom_fichier[] = "scores.txt"; // Fichier contenant les scores
    FILE *fichier = fopen(nom_fichier, "r");

    if (!fichier) {
        printf("Aucun fichier de scores trouve. Tous les joueurs commencent avec un score de 0.\n");
        return;
    }

    // Lecture des scores depuis le fichier
    Joueur joueurFichier;

    printf("Scores des joueurs :\n");
    while (fscanf(fichier, "%49s %d", joueurFichier.nom, &joueurFichier.score) == 2) {
        printf("- %s : %d points\n", joueurFichier.nom, joueurFichier.score);
    }

    fclose(fichier);
}

void afficherJoueursPartie(Partie partie) {
    /****************************************************************************************/
    // fonction qui permet d'afficher les joueurs d'une partie
    /*****************************************************************************************/
    // if (partie.joueursPartie[i].typeJ == 1)
    printf("========== Liste de joueurs de la partie ============ \n");
    for (int i = 0; i < partie.nb_joueurs; i++) {
        printf("Joueur %d\n \tType : %d \n \tNom : %s \n \tPion : %c (position X : %d, Y : %d)\n \tScore : %d \n \tCredit Annulation : %d \n",
            i + 1,
            partie.joueursPartie[i].typeJ,
            partie.joueursPartie[i].nom,
            (char)partie.joueursPartie[i].pion,partie.joueursPartie[i].x, partie.joueursPartie[i].y,
            partie.joueursPartie[i].score,
            partie.joueursPartie[i].credit_annuler
            );
    }
}

void getDateTime(char* buffer) {
    /****************************************************************************************/
    // fonction qui permet de récuperer la date et l'heure actuelle et les afficher
    /*****************************************************************************************/
    // Obtenir l'heure actuelle
    time_t rawtime;
    struct tm *timeinfo;
    //char *buffer = malloc(11); // Taille pour "yyddmmHHmm" + caractère nul

    time(&rawtime);                // Obtenir l'heure brute
    timeinfo = localtime(&rawtime); // Convertir en structure `tm`

    // Formater la date et l'heure en "yyddmmHH6-mm"
    strftime(buffer, 11, "%y%m%d%H%M", timeinfo);

    // Afficher le résultat
    //printf("Date et heure formatee : %s\n", buffer );
}

int victoire(Partie* partie) {
    /****************************************************************************************/
    // fonction qui permet de vérifier la victoire d'un joueur
    /*****************************************************************************************/
    //Fonction pour vérifier la victoire d'un joueur//
    for (int i = 0; i < partie->nb_joueurs; i++) {
        Joueur* joueur = &partie->joueursPartie[i];
        //Nombre de joueur dans la partie//
        if (partie->nb_joueurs == 2) {
            //On donne les coordonnées gagnantes pour chacun des pions//
            if (i == 0 && joueur->x == 1) {
                joueur->gagnant = 1;
                joueur->score = joueur->score + 5;
                printf("Le joueur %s a gagne ! Son nouveau score est %d. \n", joueur->nom, joueur->score);
                ajouterScoreVictoire(joueur);
                return 1;
            }
            if (i == 1 && joueur->x == 17) {
                joueur->gagnant = 1;
                joueur->score = joueur->score + 5;
                printf("Le joueur %s a gagne ! Son nouveau score est %d. \n", joueur->nom, joueur->score);
                ajouterScoreVictoire(joueur);
                return 1;
            }
            //Si ily'a 4 joueurs dans la partie//
        } else if (partie->nb_joueurs == 4) {
            if (i == 0 && joueur->x == 1) {
                joueur->gagnant = 1;
                joueur->score = joueur->score + 5;
                printf("Le joueur %s a gagne ! Son nouveau score est %d. \n", joueur->nom, joueur->score);
                ajouterScoreVictoire(joueur);
                return 1;
            }
            if (i == 1 && joueur->x == 17) {
                joueur->gagnant = 1;
                joueur->score = joueur->score + 5;
                printf("Le joueur %s a gagne ! Son nouveau score est %d. \n", joueur->nom, joueur->score);
                ajouterScoreVictoire(joueur);
                return 1;
            }
            if (i == 2 && joueur->y == 17) {
                joueur->gagnant = 1;
                joueur->score = joueur->score + 5;
                printf("Le joueur %s a gagne ! Son nouveau score est %d. \n", joueur->nom, joueur->score);
                ajouterScoreVictoire(joueur);
                return 1;
            }
            if (i == 3 && joueur->y == 1) {
                joueur->gagnant = 1;
                joueur->score = joueur->score + 5;
                printf("Le joueur %s a gagne ! Son nouveau score est %d. \n", joueur->nom, joueur->score);
                ajouterScoreVictoire(joueur);
                return 1;
            }
        }
    }
    return 0;
}

void annulerCoupPrecedent(Partie* partie) {
    /****************************************************************************************/
    // fonction qui permet d'annuler le coup précédent
    /*****************************************************************************************/
    int tour_precedent = partie->tour;
    if (partie->joueursPartie[partie->tour].credit_annuler == 1) {
        //Changement de tour//
        tour_precedent--;
        if (tour_precedent < 0) {
            tour_precedent = partie->nb_joueurs - 1;
        }
        if (partie->coup_precedent.type_de_coup == 'P') {
            // Vider l'ancienne case//
            partie->grille[partie->joueursPartie[tour_precedent].x][partie->joueursPartie[tour_precedent].y] = ' ';
            //Placer le pion sur sa position précedent //
            partie->grille[partie->coup_precedent.p_x][partie->coup_precedent.p_y] = partie->joueursPartie[tour_precedent].pion;

            //Mise à jour de ses positions//
            partie->joueursPartie[tour_precedent].x = partie->coup_precedent.p_x;
            partie->joueursPartie[tour_precedent].y = partie->coup_precedent.p_y;
        }
        else if (partie->coup_precedent.type_de_coup == 'B') {
            partie->grille[partie->coup_precedent.b1_x][partie->coup_precedent.b1_y] =partie->coup_precedent.barriere;
            partie->grille[partie->coup_precedent.b2_x][partie->coup_precedent.b2_y] = partie->coup_precedent.barriere;
        }
        partie->joueursPartie[partie->tour].credit_annuler--;
    }
    else {
        printf("Vous ne pouvez plus annuler de coup.\n");
        partie->tour -=1;
    }
}

