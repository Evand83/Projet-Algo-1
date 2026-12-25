// Module 2 : Boissons
// Responsable : Yomna (@yomnatns)
// Ecrit avec l'aide d'une IA (Claude)

#ifndef BOISSONS_H
#define BOISSONS_H

#define NB_BOISSONS 5
#define TAILLE_NOM 20

// Une boisson : son nom, son prix en centimes et le nombre restant
typedef struct {
    char nom[TAILLE_NOM];
    int prix;
    int stock;
} Boisson;

// Le catalogue : le tableau des 5 boissons.
// Les boissons sont numerotees de 1 a 5 pour le client (indices 0 a 4).
typedef struct {
    Boisson boissons[NB_BOISSONS];
} Catalogue;

// Affiche un montant en centimes (120 -> 1,20 EUR)
void afficher_prix(int centimes);

// Retourne le catalogue de depart, avec tous les stocks a 0
Catalogue catalogue_init(void);

// Retourne 1 si le numero designe une boisson (1 a 5), 0 sinon
int numero_valide(int numero);

// Retourne 1 si la boisson existe et qu'il en reste, 0 sinon
int boisson_disponible(Catalogue c, int numero);

// Retourne le prix en centimes, ou 0 si le numero est invalide
int boisson_prix(Catalogue c, int numero);

// Affiche les boissons disponibles avec leur numero et leur prix
void catalogue_afficher_menu(Catalogue c);

// Retourne le catalogue avec une unite de moins pour cette boisson.
// A appeler seulement quand la vente est conclue.
Catalogue catalogue_retirer_boisson(Catalogue c, int numero);

// Retourne le catalogue avec quantite unites de plus.
// Sert au demarrage (stock initial) et au reapprovisionnement.
Catalogue catalogue_reapprovisionner(Catalogue c, int numero, int quantite);

#endif
