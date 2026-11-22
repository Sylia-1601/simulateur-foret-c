/* main_p3_etape3.c : partie 3, étape 3 — l'outil d'analyse, réglé par la ligne de commande (cible CMake p3_etape_3) (fichier fourni vide, à compléter)
   usage : p3_etape_3 fichier colonne [nombre_de_classes [fichier_svg]]
   exemple : p3_etape_3 output/C1_arbres.csv cime 24 output/C1_cime.svg */

#include "statistiques.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    int nb_classes = 20;
    int n;
    double min, largeur;
    double *valeurs;
    int *effectifs;
    const char *nom_svg = "output/histogramme.svg";

    if (argc < 3 || argc > 5)
    {
        printf("Usage : %s fichier colonne [nombre_de_classes [fichier_svg]]\n", argv[0]);
        return 1;
    }

    if (argc >= 4)
    {
        nb_classes = atoi(argv[3]);

        if (nb_classes <= 0)
        {
            printf("Erreur : le nombre de classes doit être positif.\n");
            return 1;
        }
    }

    if (argc == 5)
    {
        nom_svg = argv[4];
    }

    /* Lecture colonne CSV */
    valeurs = readColumn(argv[1], argv[2], &n);

    if (valeurs == NULL || n == 0)
    {
        printf("Erreur : aucune valeur à analyser.\n");
        free(valeurs);
        return 1;
    }

    displaySummary(valeurs, n);

    effectifs = computeHistogram(valeurs, n, nb_classes, &min, &largeur);

    if (effectifs == NULL)
    {
        printf("Erreur lors du calcul de l'histogramme.\n");
        free(valeurs);
        return 1;
    }

    printf("minimum %.4f, largeur d'une classe %.4f\n", min, largeur);

    displayHistogram(effectifs, nb_classes, min, largeur);

    histoToSVG(effectifs, nb_classes, min, largeur, argv[2], nom_svg);

    printf("dessin : %s\n", nom_svg);

    free(effectifs);
    free(valeurs);

    return 0;
}

