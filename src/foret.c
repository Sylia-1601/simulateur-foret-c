/* foret.c : partie 2, étapes 4 à 6 — la forêt, ses grilles d'occupation et de lumière, sa pousse (code fourni, à compléter) */

#include <math.h>
#include "foret.h"
#include <stddef.h>

/* ---------------------------------------------------------------- code fourni */

int columnOf(t_foret *f, float x)
{
    // en C, -1 % 12 vaut -1 : on ramène le reste entre 0 et C - 1
    int c = (int) floorf(x) % f->C;

    if (c < 0)
    {
        c += f->C;
    }

    return c;
}

int rowOf(t_foret *f, float y)
{
    int r = (int) floorf(y);

    if (r >= f->HMAX)
    {
        r = f->HMAX - 1;
    }
    else if (r < 0)
    {
        r = 0;      // ne se produit pas (un fils est toujours plus haut que son parent) : simple précaution
    }

    return r;
}

/* ---------------------------------------------------------------- à compléter : vos fonctions, à partir d'ici */
void addBranchToGrid(t_foret *f, t_rameau *r) {
    if (f == NULL || r == NULL) return;
    f->occupation[rowOf(f, r->y)][columnOf(f, r->x)]++;
}
void addTreeToGrid(t_foret *f, t_rameau *r) {
    if (f == NULL || r == NULL) return;
    addBranchToGrid(f, r);
    for (int i = 0; i < r->nb_fils; i++) addTreeToGrid(f, r->p_fils[i]);
}