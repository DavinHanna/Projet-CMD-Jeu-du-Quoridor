//
// Created by Mazouz Ilias on 30/10/2024.
//

#ifndef JEU_H
#define JEU_H
#define TAILLE 18
#define MAX_NOM 10
#include <time.h>



typedef struct {
    char nom[MAX_NOM];
    int score;
    int typeJ; // soit R = robot ou H = humain
    int pion;  // index du caractère dans table ANSI pour identifier son pion
    int nb_de_barriere_restantes; // nombre de barrières restantes pour un joueur
    int x; // Position actuelle sur l'axe X
    int y; // Position actuelle sur l'axe Y
} Joueur;


typedef struct {
    char grille[TAILLE][TAILLE];
    Joueur joueursPartie[4];
    int nb_joueurs;
    int tour;
    char fichier[100];
} Partie;


int lancer_la_partie();
int nombre_de_joueurs();
void choix_des_adversaires(Partie* partie);
void saisie_des_noms(int nb_joueurs, int choix[]);
void reprendre_partie();

int jeu(Partie* partie);
void tourjoueur(Partie* partie, Joueur* joueur,int fin_de_partie);
void affichageGrille(Partie partie);
void creationGrille(Partie* partie);
void placementPion(Partie* partie);
void deplacementpion(Partie* partie, Joueur* joueur);
void barriere(char grille[TAILLE][TAILLE]);

void verifier_noms(int nb_joueurs);
int verifier_joueur(const char *filename, const char *nom, int *score);
void ajouter_joueur(const char *filename, const char *nom);

void sauvegarderPartie(Partie* partie);
void chargerPartie(Partie* partie);
void listerPartiesSauvergardee ();

void annuler_coup(Partie* partie);

//int* choix_du_pion(int nombre_de_joueurs);

void afficherJoueursPartie(Partie partie);

void getDateTime(char* buffer);

#endif
