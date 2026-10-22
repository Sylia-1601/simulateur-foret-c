//
// Created by flasque on 14/10/2026.
//
#include <stdio.h>
#include <stdlib.h>

#include "croissance_step.h"
#include "croissance.h"
#include "queue.h"

t_TreeStep createTreeStep (float x, float y, int seed){
    t_TreeStep step;

    step.tree = createTree(x, y, seed);

    step.buds = createEmptyQueue();
    enqueue(&step.buds, step.tree.pied);

    step.season = 0;

    return step;

}
// code des fonctions exportées
