/* main_p3_etape1.c : partie 3, étape 1 — le programme de campagne, réglé par la ligne de commande (cible CMake p3_etape_1) (fichier fourni vide, à compléter)
   exemple : p3_etape_1 --K 50 --E 3 --A 0.25 --S 120 --R 40 --graine 101 --sortie output/C1 */

/* campagne.c : partie 3, étape 1 — une campagne de simulations : R forêts, mesures écrites dans deux fichiers CSV (fichier fourni vide, à compléter) */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "campagne.h"
#include "foret.h"

t_campagne createCampaign(void) {
    t_campagne campagne;
    campagne.K = 50;
    campagne.E = 3;
    campagne.A = 0.25;
    campagne.S = 120;
    campagne.R = 1;
    campagne.graine = 1;
    campagne.identique = 0;
    strcpy(campagne.sortie, "output/campagne");
    return campagne;
}


int runCampaign(t_campagne c)
{
    clock_t debut = clock();
    char nom_arbres[256];
    char nom_forets[256];
    sprintf(nom_arbres, "%s_arbres.csv", c.sortie);
    sprintf(nom_forets, "%s_forets.csv", c.sortie);

    FILE *f_arbres = fopen(nom_arbres, "w");
    if (f_arbres == NULL)
    {
        return 0;
    }
    FILE *f_forets = fopen(nom_forets, "w");
    if (f_forets == NULL){
        fclose(f_arbres);
        return 0;}
    fprintf(f_arbres, "# K=%d E=%d A=%.3f S=%d R=%d graine=%d identique=%d HMAX=%d P_max=%d\n",c.K, c.E, c.A, c.S, c.R, c.graine, c.identique, H_MAX, P_MAX);
    fprintf(f_arbres, "foret;arbre;rameaux;hauteur;cime;extension;tronque\n");
    fprintf(f_forets, "# K=%d E=%d A=%.3f S=%d R=%d graine=%d identique=%d HMAX=%d P_max=%d\n",c.K, c.E, c.A, c.S, c.R, c.graine, c.identique, H_MAX, P_MAX);
    fprintf(f_forets, "foret;rameaux;cime_moy;extension_moy\n");
    for (int r = 0; r < c.R; r++)
    {
        t_foret f = createForest(c.K, c.E, H_MAX, c.A, P_MAX);
        plantForest(&f, c.graine + r, c.identique);
        simulateForest(&f, c.S);
        int total_rameaux = 0;
        double somme_cime = 0.0;
        double somme_extension = 0.0;

        for (int i = 0; i < c.K; i++)
        {
            int nb_rameaux = f.arbres[i].step.arbre.nb_rameaux;
            int hauteur = f.arbres[i].hauteur;
            float cime = f.arbres[i].cime;
            float extension = f.arbres[i].xmax - f.arbres[i].xmin;
            int tronque = f.arbres[i].tronque;
            fprintf(f_arbres, "%d;%d;%d;%d;%.3f;%.3f;%d\n",r, i, nb_rameaux, hauteur, cime, extension, tronque);
            total_rameaux += nb_rameaux;
            somme_cime += cime;
            somme_extension += extension;
        }
        double cime_moy = somme_cime / c.K;
        double extension_moy = somme_extension / c.K;
        fprintf(f_forets, "%d;%d;%.4f;%.4f\n",r, total_rameaux, cime_moy, extension_moy);
        printf("Foret %d : %d rameaux, cime moy %.4f, extension moy %.4f\n",r, total_rameaux, cime_moy, extension_moy);
        freeForest(&f);}
    fclose(f_arbres);
    fclose(f_forets);
    double duree = (double)(clock() - debut) / CLOCKS_PER_SEC;
    printf("Duree totale : %.3f s\n", duree);

    return 1;
}

