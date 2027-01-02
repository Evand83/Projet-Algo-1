// Module 1 : Caisse
// Responsable : Calie (GitHub : @calie83)

#include <stdio.h>
#include "caisse.h"

// Affiche un montant en centimes sous la forme 1,20 EUR 
static void afficher_montant(int centimes)
{
    printf("%d,%02d EUR", centimes / 100, centimes % 100);
}

// Déterminer la valeur d'une pièce
int valeur_piece(int indice)
{
    switch (indice) {
        case 0: return 200; 
        case 1: return 100;
        case 2: return 50;
        case 3: return 20;
        case 4: return 10;
        case 5: return 5;
        default: return 0;
    }
// return car termine directement la fonction et renvoie valeur
}

// Initialisation caisse
Caisse caisse_init(void)
{
    Caisse c;
    int i;

    for (i = 0; i < NB_PIECES; i++) {
        c.nb_pieces[i] = 0;
    }
    return c;
}

// Ajouter pièces caisse
Caisse caisse_ajouter_piece(Caisse c, int indice, int quantite)
{
    if (indice >= 0 && indice < NB_PIECES && quantite > 0) {
        c.nb_pieces[indice] += quantite; // ajoute la quantité au nb pièces déjà présentes
    }
    return c;
}

// Calculer le montant total de la caisse
int caisse_total(Caisse c)
{
    int i;
    int total = 0;

    for (i = 0; i < NB_PIECES; i++) {
        total += c.nb_pieces[i] * valeur_piece(i);
    }
    return total;
}

// Rendre la monnaie
ResultatRendu caisse_rendre_monnaie(Caisse c, int montant)
{
    ResultatRendu res;
    int i;
    int reste = montant;

    res.possible = 0;
    res.caisse = c;
    res.rendu = caisse_init();

    // Vérification du montant
    if (montant < 0) {
        return res;
    }

    // On commence par les plus grosses pièces 
    for (i = 0; i < NB_PIECES; i++) {
        int utilisees = reste / valeur_piece(i);

        if (utilisees > c.nb_pieces[i]) {
            utilisees = c.nb_pieces[i];
        }
        res.rendu.nb_pieces[i] = utilisees;
        reste -= utilisees * valeur_piece(i);
    }

    if (reste != 0) {
        // Rendu impossible : caisse inchangée, rendu vide 
        res.rendu = caisse_init();
        return res;
    }

    for (i = 0; i < NB_PIECES; i++) {
        res.caisse.nb_pieces[i] = c.nb_pieces[i] - res.rendu.nb_pieces[i];
    }
    res.possible = 1;
    return res;
}

// Retirer pièces caisse
Caisse caisse_retirer_pieces(Caisse c, Caisse pieces)
{
    int i;

    for (i = 0; i < NB_PIECES; i++) {
        c.nb_pieces[i] -= pieces.nb_pieces[i];
        if (c.nb_pieces[i] < 0) {
            c.nb_pieces[i] = 0;
        }
    }
    return c;
}

// Afficher l'état de la caisse
void caisse_afficher(Caisse c)
{
    int i;

    printf("--- Etat de la caisse ---\n");
    for (i = 0; i < NB_PIECES; i++) {
        printf("Pieces de ");
        afficher_montant(valeur_piece(i));
        printf(" : %d\n", c.nb_pieces[i]);
    }
    printf("Total : ");
    afficher_montant(caisse_total(c));
    printf("\n");
}