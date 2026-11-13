//
// Created by flasque on 14/10/2026.
//

#ifndef FICHIERS_FOURNIS_CROISSANCE_STEP_H
#define FICHIERS_FOURNIS_CROISSANCE_STEP_H
#include "arbre.h"
#include "queue.h"

typedef struct {
    t_arbre arbre; // l'arbre
    t_queue buds; // la file des bourgeons
    int season; // la saison en cours
}t_TreeStep;          // le nom de votre nouveau type

t_TreeStep createTreeStep(float x, float y, int seed);
void growTreeStep(t_TreeStep *p);
void clearBuds(t_TreeStep *p);

#endif //FICHIERS_FOURNIS_CROISSANCE_STEP_H
