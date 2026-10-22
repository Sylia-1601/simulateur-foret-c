//
// Created by flasque on 12/10/2026.
//

#ifndef FICHIERS_FOURNIS_CROISSANCE_H
#define FICHIERS_FOURNIS_CROISSANCE_H

#include "alea.h"
#include "arbre.h"

/***
 * @brief tire au hasard si un bourgeon pousse ou non
 * @param float : probabilité de pousse, en % (ex : 95 en pleine lumière)
 * @return 1 si le bourgeon pousse, 0 sinon
 */
int canGrow(float);

/***
 * @brief tire au hasard le nombre de nouveaux rameaux d'un bourgeon qui pousse
 * @param p1 (float)  : probabilité d'un seul nouveau rameau, en %
 * @param p2 (float)  : probabilité de deux nouveaux rameaux, en %
 * @return 1 avec la probabilité p1, 2 avec la probabilité p2, et 3 dans les autres cas
 */
int howManyBranches(float p1, float p2);

/**
 * @brief Fait pousser n nouveaux rameaux à l'extrémité du bourgeon b
 * @param a (t_arbre *) : Arbre contenant le bourgeon
 * @param b (t_rameau *) : Bourgeon à faire pousser
 * @param n (int) : Nombre de rameaux à créer (1, 2 ou 3)
 * @param saison (int) : Saison d'apparition des nouveaux rameaux
 */
void growBud(t_arbre *a, t_rameau *b, int n, int saison);

/***
 * @brief fait pousser l'arbre a pendant les saisons 1 à nbSaisons
 * @param a (t_arbre *) : Arbre à faire pousser
 * @param nbSaisons (int) : Nombres de saisons durant lesquelles on fera pousser l'arbre
 */
void growTree(t_arbre *a, int nbSaisons);

#endif //FICHIERS_FOURNIS_CROISSANCE_H
