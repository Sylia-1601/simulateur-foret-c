//
// Created by flasque on 14/10/2026.
//
#include <stdio.h>
#include <stdlib.h>

#include "croissance_step.h"
#include "croissance.h"
#include "queue.h"

/ code des fonctions exportées

t_TreeStep createTreeStep (float x, float y, int seed){
    t_TreeStep step;

    step.tree = createTree(x, y, seed);

    step.buds = createEmptyQueue();
    enqueue(&step.buds, step.tree.pied);

    step.season = 0;

    return step;

}
void growTreeStep(t_TreeStep *p) {
    p->season = p->season + 1;
    t_queue G = createEmptyQueue();

    while (!isEmptyQueue(p->buds)) {
        t_rameau *b = dequeue (&p->buds);

        if (canGrow(95)) {
            //est-ce que le bourgeon pousse cette saison ?//
            int n = howManyBranches (70,25); // si oui alors on calcule le nbre de branches//
            growBud(&p->tree, b, n, p->season);
            for (int i = 0; i < n; i++) {
                enqueue(&G, b->p_fils[i]);
            }
        }
        else {
            enqueue (&G, b);
        }
    }
    p->buds = G;
}

void clearBuds(t_TreeStep *p) {
    while (!isEmptyQueue(p->buds)) {
        dequeue (&p->buds);
    }
}
