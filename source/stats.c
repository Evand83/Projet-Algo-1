// Module 4 : Statistiques
// Responsable : Yomna (@yomnatns)
// Ecrit avec l'aide d'une IA (Claude)

#include <stdio.h>
#include "stats.h"

Stats stats_init(void)
{
    Stats s;
    int j;
    int b;

    // Deux boucles imbriquees : une pour les jours, une pour les boissons
    for (j = 0; j < NB_JOURS; j++) {
        for (b = 0; b < NB_BOISSONS; b++) {
            s.ventes[j][b] = 0;
        }
    }
    s.jour = 0;
    return s;
}

Stats stats_enregistrer_vente(Stats s, int numero)
{
    if (numero_valide(numero) == 1) {
        s.ventes[s.jour][numero - 1]++;
    }
    return s;
}

Stats stats_cloturer_journee(Stats s)
{
    if (s.jour < NB_JOURS - 1) {
        s.jour++;
    } else {
        s = stats_init();
    }
    return s;
}

int stats_recette_jour(Stats s, Catalogue c, int jour)
{
    int b;
    int total = 0;

    if (jour < 0 || jour >= NB_JOURS) {
        return 0;
    }
    for (b = 0; b < NB_BOISSONS; b++) {
        total += s.ventes[jour][b] * c.boissons[b].prix;
    }
    return total;
}

int stats_recette_semaine(Stats s, Catalogue c)
{
    int j;
    int total = 0;

    for (j = 0; j < NB_JOURS; j++) {
        total += stats_recette_jour(s, c, j);
    }
    return total;
}

void stats_afficher_bilan_jour(Stats s, Catalogue c)
{
    int b;

    printf("--- Bilan du jour %d ---\n", s.jour + 1);
    for (b = 0; b < NB_BOISSONS; b++) {
        printf("%s : %d\n", c.boissons[b].nom, s.ventes[s.jour][b]);
    }
    printf("Recette du jour : ");
    afficher_prix(stats_recette_jour(s, c, s.jour));
    printf("\n");
}

void stats_afficher_bilan_semaine(Stats s, Catalogue c)
{
    int j;
    int b;

    printf("--- Bilan de la semaine ---\n");

    // Ligne de titre : J1 a J7 puis le total
    // %-12s : texte aligne a gauche sur 12 colonnes
    printf("%-12s", "Boisson");
    for (j = 0; j < NB_JOURS; j++) {
        printf("  J%d", j + 1);
    }
    printf("  Total\n");

    // Une ligne par boisson
    for (b = 0; b < NB_BOISSONS; b++) {
        int total = 0;

        printf("%-12s", c.boissons[b].nom);
        for (j = 0; j < NB_JOURS; j++) {
            printf("%4d", s.ventes[j][b]);
            total += s.ventes[j][b];
        }
        printf("%7d\n", total);
    }

    printf("Recette de la semaine : ");
    afficher_prix(stats_recette_semaine(s, c));
    printf("\n");
}
