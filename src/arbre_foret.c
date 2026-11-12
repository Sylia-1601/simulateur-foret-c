/* arbre_foret.c : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière (fichier fourni vide, à compléter) */

#include "arbre_foret.h"
#include "arbre.h"
#include "stdlib.h"
#include "alea.h"
#include "croissance_lumiere"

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

        b->p_fils[i] = growBranch(&(a->step.tree), b, a->step.season, direction, longueur);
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
