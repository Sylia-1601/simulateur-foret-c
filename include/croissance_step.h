//
// Created by flasque on 14/10/2026.
//

#ifndef FICHIERS_FOURNIS_CROISSANCE_STEP_H
#define FICHIERS_FOURNIS_CROISSANCE_STEP_H
#include "arbre.h"
#include "queue.h"

typedef struct {
    t_arbre tree; // l'arbre
    t_queue buds; // la file des bourgeons
    int season; // la saison en cours
}t_TreeStep;          // le nom de votre nouveau type

t_TreeStep createTreeStep(float x, float y, int seed);

#endif //FICHIERS_FOURNIS_CROISSANCE_STEP_H
