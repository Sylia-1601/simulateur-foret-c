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
    int main(int argc, char *argv[])
{
    t_campagne c = createCampaign();    // valeurs par défaut
    int ok = 1;

    for (int i = 1; i < argc && ok; i++)
    {
        if (strcmp(argv[i], "--K") == 0 && i + 1 < argc)
        {
            c.K = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "--E") == 0 && i + 1 < argc)
        {
            c.E = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "--A") == 0 && i + 1 < argc)
        {
            c.A = atof(argv[++i]);
        }
        else if (strcmp(argv[i], "--S") == 0 && i + 1 < argc)
        {
            c.S = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "--R") == 0 && i + 1 < argc)
        {
            c.R = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "--graine") == 0 && i + 1 < argc)
        {
            c.graine = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "--identique") == 0 && i + 1 < argc)
        {
            c.identique = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "--sortie") == 0 && i + 1 < argc)
        {
            snprintf(c.sortie, sizeof(c.sortie), "%s", argv[++i]);
        }
        else
        {
            printf("Parametre inconnu : %s\n", argv[i]);
            ok = 0;
        }
    }

    if (ok)
    {
        if (!runCampaign(c))
        {
            printf("Erreur lors de l'execution de la campagne\n");
            return 1;
        }
    }
    else
    {
        return 1;
    }

    return 0;
}
}
