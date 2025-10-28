//
// Created by Mazouz Ilias on 30/10/2024.
//

#ifndef JEU_H
#define JEU_H
#define TAILLE 18
#define MAX_NOM 10
#include <time.h>

typedef struct {
    int p_x;
    int p_y;
    int b1_x;
    int b1_y;
    int b2_x;
    int b2_y;
    char type_de_coup;//Soit b égale à une barrière ou soit p égale un pion//
    char barriere; //- si la barrière est horizontale et | si elle est verticale//
} CoupPrecedent;


typedef struct {
    char nom[MAX_NOM];
    int score;
    int typeJ; // soit R = robot ou H = humain
    int pion;  // index du caractère dans table ANSI pour identifier son pion
    int nb_de_barriere_restantes; // nombre de barrières restantes pour un joueur
    int x; // Position actuelle sur l'axe X
    int y; // Position actuelle sur l'axe Y
    int credit_annuler;
    int gagnant;
} Joueur;


typedef struct {
    char grille[TAILLE][TAILLE];
    Joueur joueursPartie[4];
    int nb_joueurs;
    int tour;
    char fichier[100];
    CoupPrecedent coup_precedent;
} Partie;


int lancer_la_partie();
int nombre_de_joueurs();
void choix_des_adversaires(Partie* partie);
void saisie_des_noms(int nb_joueurs, int choix[]);
void reprendre_partie();

int jouerPartie(Partie* partie);
int tourJoueur(Partie* partie, Joueur* joueur);
void affichageGrille(Partie partie);
void creationGrille(Partie* partie);
void placementPion(Partie* partie);
void deplacementPion(Partie* partie, Joueur* joueur);
int placementBarriere(Partie* partie, Joueur* joueur);

void afficherScoresJoueurs(void);
int existeScoreJoueur(const char *nom, int *score);
void ajouterScoreJoueur(const char *nom);

void sauvegarderPartie(Partie* partie);
int chargerPartie(Partie* partie);
void listerPartiesSauvergardee ();

void afficherJoueursPartie(Partie partie);
int victoire(Partie* partie);
void getDateTime(char* buffer);

void ajouterScoreVictoire(Joueur* joueurGagnant);

void annulerCoupPrecedent(Partie* partie);

#endif
