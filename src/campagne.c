/* campagne.c : partie 3, étape 1 — une campagne de simulations : R forêts, mesures écrites dans deux fichiers CSV (fichier fourni vide, à compléter) */

#include "campagne.h"
t_campagne createCampaign(void) {
    t_campagne campagne;
    campagne.K = 50;
    campagne.E = 3;
    campagne.A = 0.25;
    campagne.S = 120;
    campagne.R = 1;
    campagne.graine = 1;
    campagne.identique = 0;
    return campagne;
}

int runCampaign(t_campagne c) {

}