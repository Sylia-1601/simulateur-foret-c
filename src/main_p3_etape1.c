int main(int argc, char *argv[])
{
    t_campagne c = createCampaign();    // valeurs par défaut
    int ok = 1;

    for (int i = 1; i < argc && ok; i++)
    {
        if (strcmp(argv[i], "--K") == 0 && i + 1 < argc)
        {
            c.K = atoi(argv[++i]);      // conversion texte -> entier
        }
        else if (strcmp(argv[i], "--A") == 0 && i + 1 < argc)
        {
            c.A = atof(argv[++i]);      // conversion texte -> réel
        }
        // traiter de même les autres paramètres
        else
        {
            printf("Parametre inconnu : %s\n", argv[i]);
            ok = 0;
        }
    }
    // lancer la campagne si ok vaut encore 1
    ...
}
