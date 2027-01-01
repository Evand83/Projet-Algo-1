#ifndef INTERFACE_H
#define INTERFACE_H

#include "caisse.h"
#include "boissons.h"
#include "stats.h"

// Lit un entier entre min et max, recommence tant que la saisie est invalide 
int saisir_entier(int min, int max);

// Demande le nombre de pieces de chaque type et renvoie la caisse remplie 
Caisse saisir_fond_caisse(void);

// Demande au proprietaire de choisir son code (de 1000 a 9999) et le renvoie 
int saisir_code_proprietaire(void);

// Demande le code. Renvoie 1 s'il est bon, 0 sinon 
int demander_code(int code_proprietaire);

//Toutes les donnees de la machine, regroupees dans une seule structure 
typedef struct
{
    Caisse caisse;
    Catalogue catalogue;
    Stats stats;
} Distributeur;

//Vente de la boisson numero 'numero' (de 1 a 5) : paiement piece par piece,
//rendu de monnaie ou remboursement. Renvoie le distributeur mis a jour 
Distributeur faire_une_vente(Distributeur d, int numero);

// Demande le stock de depart de chaque boisson et renvoie le catalogue mis a jour 
Catalogue saisir_stock(Catalogue c);

//Boucle principale : affiche le menu et traite les choix, jusqu'a l'arret par le proprietaire 
Distributeur boucle_principale(Distributeur d, int code_proprietaire);

Distributeur reapprovisionner(Distributeur d);

Distributeur cloturer_journee(Distributeur d);

int saisir_action_proprietaire(void);

#endif