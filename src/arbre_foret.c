/* arbre_foret.c : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière (fichier fourni vide, à compléter) */

#include "arbre_foret.h"
#include "arbre.h"
#include "stdlib.h"
#include "alea.h"
#include "croissance_lumiere.h"

float clampDirection(float);

void growBudInLight(t_arbre_foret *a, t_rameau *b, int n, double lumiere)
{
    int i;
    float direction;
    float u;
    float longueur;

    if (n <= 0 || n > NB_FILS_MAX)
        return;

    b->p_fils = malloc(n * sizeof(t_rameau *));

    if (b->p_fils == NULL)
        return;

    for (i = 0; i < n; i++)
    {
        direction = clampDirection(
            b->dir + randomBetween(-10, 10)
        );

        u = randomBetween(0.7, 1.3);
        longueur = (0.5 + 0.5 * lumiere) * u;

        b->p_fils[i] = growBranch(&(a->step.arbre), b, a->step.season, direction, longueur);
    }

    b->nb_fils = n;
    b->etat = BOIS;
}


void growSeason(t_arbre_foret *a, double lumiere)
{
    t_queue nouvelle_file;
    t_rameau *b;
    int n;
    int i;

    nouvelle_file = createEmptyQueue();

    while (!isEmptyQueue(a->step.buds))
    {
        b = dequeue(&a->step.buds);

        if (canGrowInLight(lumiere))
        {
            n = howManyBranchesInLight(lumiere);
            growBudInLight(a, b, n, lumiere);

            for (i = 0; i < n; i++)
            {
                enqueue(&nouvelle_file, b->p_fils[i]);
            }
        }
        else
        {
            enqueue(&nouvelle_file, b);
        }
    }
    a->step.buds = nouvelle_file;
    a->step.season++;
}

int countBranches(t_rameau *r) {
    int total = 1;

    for (int i = 0; i < r->nb_fils; i++) {
        total = total + countBranches(r->p_fils[i]);
    }
    return total;
}

int countBuds(t_rameau *r) {

    if (r->nb_fils ==0) {
        return 1;
    }
    else {
        int total = 0;

        for (int i = 0; i < r->nb_fils; i++) {
            total = total + countBuds(r->p_fils[i]);
        }
        return total;
    }
}

int computeHeight(t_rameau *r)
{
    int max = r->gen;

    for (int i = 0; i < r->nb_fils; i++) {
        int h = computeHeight(r->p_fils[i]);
        if (h > max) {
            max = h;
        }
    }
    return max;
}

float computeTop(t_rameau *r)
{
    float max = r->y;
    for (int i = 0; i < r->nb_fils; i++) {
        float t = computeTop(r->p_fils[i]);
        if (t > max) {
            max = t;
        }
    }
    return max;
}

float computeXMax(t_rameau *r)
{
    float max = r->x;
    for (int i = 0; i < r->nb_fils; i++) {
        float m = computeXMax(r->p_fils[i]);
        if (m > max) {
            max = m;
        }
    }
    return max;
}

float computeXMin(t_rameau *r)
{
    float min = r->x;
    for (int i = 0; i < r->nb_fils; i++) {
        float m = computeXMin(r->p_fils[i]);
        if (m < min) {
            min = m;
        }
    }
    return min;
}

void freeBranches(t_rameau *r)
{
    for (int i = 0; i < r->nb_fils; i++) {
        freeBranches(r->p_fils[i]);
    }
    free(r->p_fils);
    free(r);
}

t_arbre_foret createForestTree(int id, float x, float y, int seed) {

    t_arbre_foret a;

    a.step = createTreeStep(x, y, seed);
    a.id = id;
    a.hauteur = 0;
    a.cime = y;
    a.xmin = x;
    a.xmax = x;
    a.nb_bourgeons = 1;
    a.tronque = 0;

    return a;

}
void freeForestTree(t_arbre_foret *a) {
    clearBuds(&a->step);
    freeBranches(a->step.arbre.pied);
}
