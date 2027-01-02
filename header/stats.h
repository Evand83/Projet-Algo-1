// Module 4 : Statistiques
// Responsable : Yomna (@yomnatns)

#ifndef STATS_H
#define STATS_H

#include "boissons.h"

#define NB_JOURS 7

// ventes semaine
typedef struct {
    int ventes[NB_JOURS][NB_BOISSONS];   // tableau 2D  (jours x boissons)
    int jour;                            // jour en cours, de 0 a 6
} Stats;

// Renvoie des statistiques vides, au premier jour
Stats stats_init(void);

// renvoie les statistiques avec une vente de plus aujourd'hui + numero de la boisson (1 a 5)
Stats stats_enregistrer_vente(Stats s, int numero);

// Passe au jour suivant. Apres le 7e jour, une nouvelle semaine vide commence : afficher le bilan de la semaine avant de terminer ce jour-la.
Stats stats_cloturer_journee(Stats s);

// Recette d'un jour (0 a 6) en centimes, ou 0 si le jour est invalide
int stats_recette_jour(Stats s, Catalogue c, int jour);

// Recette de toute la semaine en centimes
int stats_recette_semaine(Stats s, Catalogue c);

// Affiche les ventes et la recette du jour en cours
void stats_afficher_bilan_jour(Stats s, Catalogue c);

// Affiche le tableau des ventes et la recette de la semaine
void stats_afficher_bilan_semaine(Stats s, Catalogue c);

// Numero (1 a 5) de la boisson la plus vendue de la semaine, 0 si aucune vente
int stats_boisson_plus_vendue(Stats s);

#endif
