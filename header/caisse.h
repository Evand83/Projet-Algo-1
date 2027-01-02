// Module 1 : Caisse
// Responsable : Calie (GitHub : @calie83)

#ifndef CAISSE_H
#define CAISSE_H

#define NB_PIECES 6   // 2 EUR, 1 EUR, 0,50, 0,20, 0,10, 0,05

// Fond de caisse : nombre de pièces de chaque valeur.
//    Indices : 0 -> 2 EUR, 1 -> 1 EUR, 2 -> 0,50, 3 -> 0,20, 4 -> 0,10, 5 -> 0,05
//    Sert aussi à décrire un lot de pièces (rendu, pièces du client).
typedef struct {
    int nb_pieces[NB_PIECES];
} Caisse;

// Résultat d'un rendu de monnaie 
typedef struct {
    int possible;   // 1 si le rendu est possible, 0 sinon
    Caisse caisse;  // caisse après le rendu (inchangée si impossible) 
    Caisse rendu;   // pièces rendues au client (toutes à 0 si impossible)
} ResultatRendu;

// Valeur en centimes de la pièce d'indice donné (0 -> 200, ..., 5 -> 5).
   //Retourne 0 si l'indice est invalide.
int valeur_piece(int indice);

// Retourne une caisse vide
Caisse caisse_init(void);

// Retourne la caisse avec quantite pièces de plus à l'indice donné 
Caisse caisse_ajouter_piece(Caisse c, int indice, int quantite);

// Total de la caisse en centimes
int caisse_total(Caisse c);

// Calcule le rendu de monnaie avec les pièces présentes en caisse
ResultatRendu caisse_rendre_monnaie(Caisse c, int montant);

// Retourne la caisse après avoir retiré les pièces données
Caisse caisse_retirer_pieces(Caisse c, Caisse pieces);

// Affiche l'état de la caisse 
void caisse_afficher(Caisse c);

#endif