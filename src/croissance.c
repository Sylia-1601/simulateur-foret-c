//
// Created by flasque on 12/10/2026.
//
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "croissance.h"
#include "queue.h"

// prototypes des fonctions locales

float clampDirection(float);

// code des fonctions locales

float clampDirection(float dir)
{
    float res = dir;

    if (res < -80)
    {
        res = -80;
    }
    else if (res > 80)
    {
        res = 80;
    }

    return res;
}

// code des fonctions exportées

int canGrow(float probabilite)
{
    return (randomReal() < probabilite / 100.0);
}

int howManyBranches(float p1, float p2) {
    float u = randomReal();

    if (u*100 < p1) {
        return 1;
    }
    else if (u*100 < p1 + p2) {
        return 2;
    }
    else {
        return 3;
    }
}

void growBud(t_arbre *a, t_rameau *b, int n, int saison){

    t_rameau*p_fils;
    p_fils = malloc(n * sizeof(t_rameau *));
    b->nb_fils = n;

    for (int i = 0; i < n; i++) {
            t_rameau fils;

            if (i==0) {
                fils.dir = b->dir + randomBetween(-10, 10);
            }
            else {
                int côté = randomInt(2);
                if (côté == 0){fils.dir = b->dir - randomBetween(30, 60);}
                else{fils.dir = b->dir + randomBetween(30, 60);}

            }
            fils.dir = b->dir + randomBetween(-10, 10);
            fils.longueur= randomBetween(0.7, 1.3);
            fils.saison = saison;
            p_fils[0] = fils;
            float direction = clampDirection(fils.dir);
            growBranch(a,b,saison, direction, fils.longueur);
    }
}


void growTree(t_arbre *a, int nbSaisons) {
    t_queue F = createEmptyQueue();
    t_queue G;
    t_rameau *b;
    int saison;
    int n;

    if (a == NULL || a->pied == NULL || nbSaisons <= 0) {
        return;
    }

    enqueue(&F, a->pied);

    for (saison = 1; saison <= nbSaisons; saison++) {
        G = createEmptyQueue();

        while (!isEmptyQueue(F)) {
            b = dequeue(&F);

            if (canGrow(95)) {
                n = howManyBranches(70, 25);
                growBud(a, b, n, saison);

                for (int i = 0; i < b->nb_fils; i++) {
                    enqueue(&G, b->p_fils[i]);
                }
            }
            else {
                enqueue(&G, b);
            }
        }
        F = G;
    }
}
