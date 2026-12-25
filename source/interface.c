/* Module 3 : Interface - responsable : Evan */
#include <stdio.h>
#include "interface.h"

/* Affiche un montant en centimes sous la forme 1,20 EUR */
static void afficher_montant(int centimes)
{
    printf("%d,%02d EUR", centimes / 100, centimes % 100);
}

int saisir_entier(int min, int max)
{
    int valeur;
    int resultat;
    int c;

    while (1)
    {
        resultat = scanf("%d", &valeur);

        if (resultat == EOF)
        {
            return min;   // plus rien a lire : on sort pour ne pas boucler a l'infini //
        }

        // On vide le reste de la ligne tapee (par exemple les lettres) //
        c = getchar();
        while (c != '\n' && c != EOF)
        {
            c = getchar();
        }

        if (resultat == 1 && valeur >= min && valeur <= max)
        {
            return valeur;
        }

        printf("Saisie invalide, entrez un nombre entre %d et %d : ", min, max);
    }
}

Caisse saisir_fond_caisse(void)
{
    Caisse c;
    int i;
    int quantite;

    c = caisse_init();

    printf("--- Fond de caisse ---\n");
    for (i = 0; i < NB_PIECES; i++)
    {
        printf("Nombre de pieces de ");
        afficher_montant(valeur_piece(i));
        printf(" (0 a 100) : ");
        quantite = saisir_entier(0, 100);
        c = caisse_ajouter_piece(c, i, quantite);
    }
    return c;
}

int saisir_code_proprietaire(void)
{
    printf("Choisissez le code proprietaire (de 1000 a 9999) : ");
    return saisir_entier(1000, 9999);
}

int demander_code(int code_proprietaire)
{
    int code;

    printf("Code proprietaire : ");
    code = saisir_entier(0, 9999);

    if (code == code_proprietaire)
    {
        return 1;
    }

    printf("Code incorrect.\n");
    return 0;
}