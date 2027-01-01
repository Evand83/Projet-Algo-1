#include <stdio.h>
#include "interface.h"

// Affiche un montant en centimes sous la forme 1,20 EUR 
static void afficher_montant(int centimes)
{
    printf("%d,%02d EUR", centimes / 100, centimes % 100);
}

// Affiche les pieces d'un lot, par exemple : 2 x 0,50 EUR 
static void afficher_pieces(Caisse lot)
{
    int i;

    for (i = 0; i < NB_PIECES; i++)
    {
        if (lot.nb_pieces[i] > 0)
        {
            printf("  %d x ", lot.nb_pieces[i]);
            afficher_montant(valeur_piece(i));
            printf("\n");
        }
    }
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
            return min;   // plus rien a lire : on sort pour ne pas boucler a l'infini 
        }

        // On vide le reste de la ligne tapee (par exemple les lettres) 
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

Distributeur faire_une_vente(Distributeur d, int numero)
{
    Caisse inserees;
    int prix;
    int paye;
    int choix;
    int i;
    Caisse caisse_temp;
    ResultatRendu res;

    // La boisson est-elle disponible ? 
    if (boisson_disponible(d.catalogue, numero) == 0)
    {
        printf("Cette boisson n'est plus disponible.\n");
        return d;
    }

    prix = boisson_prix(d.catalogue, numero);
    printf("Vous avez choisi : %s, prix : ", d.catalogue.boissons[numero - 1].nom);
    afficher_montant(prix);
    printf("\n");

    // Paiement piece par piece 
    inserees = caisse_init();
    paye = 0;

    while (paye < prix)
    {
        printf("Reste a payer : ");
        afficher_montant(prix - paye);
        printf("\n");

        for (i = 0; i < NB_PIECES; i++)
        {
            printf("  %d : piece de ", i + 1);
            afficher_montant(valeur_piece(i));
            printf("\n");
        }
        printf("  0 : annuler et etre rembourse\n");
        printf("Votre choix : ");
        choix = saisir_entier(0, NB_PIECES);

        if (choix == 0)
        {
            printf("Achat annule. Remboursement de ");
            afficher_montant(paye);
            printf(" :\n");
            afficher_pieces(inserees);
            return d;
        }

        inserees = caisse_ajouter_piece(inserees, choix - 1, 1);
        paye = caisse_total(inserees);
    }

    // On met les pieces du client dans une caisse de travail 
    caisse_temp = d.caisse;
    for (i = 0; i < NB_PIECES; i++)
    {
        caisse_temp = caisse_ajouter_piece(caisse_temp, i, inserees.nb_pieces[i]);
    }

    // On calcule le rendu de monnaie 
    res = caisse_rendre_monnaie(caisse_temp, paye - prix);

    if (res.possible == 0)
    {
        printf("Impossible de rendre la monnaie. Vous etes rembourse de ");
        afficher_montant(paye);
        printf(" :\n");
        afficher_pieces(inserees);
        return d;
    }

    // Vente validee : on met a jour la machine 
    d.caisse = res.caisse;
    d.catalogue = catalogue_retirer_boisson(d.catalogue, numero);
    d.stats = stats_enregistrer_vente(d.stats, numero);

    printf("Voici votre boisson : %s\n", d.catalogue.boissons[numero - 1].nom);
    if (paye > prix)
    {
        printf("Monnaie rendue : ");
        afficher_montant(paye - prix);
        printf("\n");
        afficher_pieces(res.rendu);
    }

    return d;
}

Catalogue saisir_stock(Catalogue c)
{
    int i;
    int quantite;

    printf("--- Stock de depart des boissons ---\n");
    for (i = 1; i <= NB_BOISSONS; i++)
    {
        printf("Nombre de %s (0 a 100) : ", c.boissons[i - 1].nom);
        quantite = saisir_entier(0, 100);
        c = catalogue_reapprovisionner(c, i, quantite);
    }

    return c;
}

Distributeur reapprovisionner(Distributeur d)
{
    int i;
    int numero;
    int quantite;

    printf("--- Reapprovisionnement ---\n");
    for (i = 1; i <= NB_BOISSONS; i++) {
        printf("  %d : %s (stock : %d)\n", i,
               d.catalogue.boissons[i - 1].nom,
               d.catalogue.boissons[i - 1].stock);
    }
    printf("Numero de la boisson (1 a %d) : ", NB_BOISSONS);
    numero = saisir_entier(1, NB_BOISSONS);
    printf("Quantite a ajouter (0 a 100) : ");
    quantite = saisir_entier(0, 100);
    d.catalogue = catalogue_reapprovisionner(d.catalogue, numero, quantite);
    printf("Stock mis a jour.\n");
    return d;
}

Distributeur cloturer_journee(Distributeur d)
{
    printf("--- Cloture de la journee ---\n");
    stats_afficher_bilan_jour(d.stats, d.catalogue);
    if (d.stats.jour == NB_JOURS - 1) {
        printf("Fin de la semaine :\n");
        stats_afficher_bilan_semaine(d.stats, d.catalogue);
    }
    d.stats = stats_cloturer_journee(d.stats);
    printf("Journee cloturee.\n");
    return d;
}

int saisir_action_proprietaire(void)
{
    printf("\n--- Menu proprietaire ---\n");
    printf("1 : reapprovisionner une boisson\n");
    printf("2 : bilan du jour\n");
    printf("3 : bilan de la semaine\n");
    printf("4 : cloturer la journee\n");
    printf("5 : arreter la machine\n");
    printf("0 : retour au menu des clients\n");
    printf("Votre choix : ");
    return saisir_entier(0, 5);
}

Distributeur boucle_principale(Distributeur d, int code_proprietaire)
{
    int choix;
    int continuer;

    continuer = 1;

    while (continuer == 1)
    {
        printf("\n=== Distributeur de boissons chaudes ===\n");
        catalogue_afficher_menu(d.catalogue);
        printf("8 : etat de la caisse (proprietaire)\n");
        printf("9 : menu proprietaire\n");
        printf("Votre choix : ");
        choix = saisir_entier(1, 9);

        if (choix >= 1 && choix <= NB_BOISSONS)
        {
            d = faire_une_vente(d, choix);
        }
        else if (choix == 8)
        {
            if (demander_code(code_proprietaire) == 1)
            {
                caisse_afficher(d.caisse);
            }
        }
        else if (choix == 9)
        {
            if (demander_code(code_proprietaire) == 1)
            {
                printf("Arret de la machine.\n");
                continuer = 0;
            }
        }
        else
        {
            printf("Ce choix n'existe pas.\n");
        }
    }

    return d;
}