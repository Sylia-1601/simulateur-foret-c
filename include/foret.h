/* foret.h : partie 2, étapes 4 à 6 — la forêt, ses grilles d'occupation et de lumière, sa pousse (code fourni, à compléter) */

#ifndef FORET_FORET_H
#define FORET_FORET_H

/* ---------------------------------------------------------------- à compléter : la structure t_foret, ici, avant le code fourni */
#include "arbre_foret.h"

typedef struct s_foret {
    int K;                  // Nombre d'arbres
    int E;                  // Espacement entre les arbres
    int C;                  // Largeur de la forêt
    int HMAX;               // Hauteur max de la grille
    double A;               // Paramètre de lumière
    int P_max;              // Nombre max de rameaux par arbre
    t_arbre_foret *arbres;   // Tableau des arbres
    int **occupation;       // Grille d'occupation
    double **lumiere;       // Grille de lumière
    int saison;   // Saison actuelle
    int  seed;
} t_foret;


/* ---------------------------------------------------------------- code fourni (ne compile qu'une fois t_foret écrite) */

/***
 * @brief colonne de la case qui contient l'abscisse x (la forêt fait le tour : modulo C)
 * @param f : la forêt
 * @param x : position, éventuellement négative ou au moins égale à C
 * @return la colonne, entre 0 et C - 1
 */
int columnOf(t_foret *f, float x);

/***
 * @brief rangée de la case qui contient l'altitude y (au moins HMAX : dernière rangée)
 * @param f : la forêt
 * @param y : altitude
 * @return la rangée, entre 0 et HMAX - 1
 */
int rowOf(t_foret *f, float y);
/* ---------------------------------------------------------------- à compléter : vos prototypes, à partir d'ici */

void plantForest(t_foret *f, int seed, int identique);

/**
 * @brief fait pousser un arbre pendant une saison selon la lumière
 * @param f : la forêt
 * @param a : l'arbre à faire pousser
 */
void growSeasonInForest(t_foret *f, t_arbre_foret *a);

/**
 * @brief fait pousser toute la forêt pendant 1 saison
 * @param f : la forêt
 */
void growForestSeason(t_foret *f);

/**
 * @brief simule la croissance de la forêt pendant plusieurs saisons
 * @param f : la forêt
 * @param S : le nombre de saisons
 */
void simulateForest(t_foret *f, int S);

/**
 * @brief libère la mémoire utilisée par la forêt
 * @param f : la forêt
 */
t_foret createForest(int K, int E, int HMAX, float A, int P_max);
void freeForest(t_foret *f);

void addBranchToGrid(t_foret *f, t_rameau *r);
void addTreeToGrid(t_foret *f, t_rameau *r);

void computeLight(t_foret *f);
double getLight(t_foret *f, t_rameau *r);

void plantForest(t_foret *f, int seed, int identique);

void simulateForest(t_foret *f, int nbSaisons);
#endif //FORET_FORET_H
