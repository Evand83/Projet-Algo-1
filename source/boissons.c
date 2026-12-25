// Module 2 : Boissons
// Responsable : Yomna (@yomnatns)
// Ecrit avec l'aide d'une IA (Claude)

#include <stdio.h>
#include "boissons.h"

void afficher_prix(int centimes)
{
    // 105 -> 105 / 100 = 1 euro et 105 % 100 = 5 centimes -> 1,05
    printf("%d,%02d EUR", centimes / 100, centimes % 100);
}

Catalogue catalogue_init(void)
{
    // Pour chaque boisson : nom, prix en centimes, stock
    Catalogue c = {{
        {"Cappuccino", 80, 0},
        {"Expresso", 70, 0},
        {"Chocolat", 120, 0},
        {"The citron", 110, 0},
        {"Potage", 180, 0}
    }};

    return c;
}

int numero_valide(int numero)
{
    if (numero >= 1 && numero <= NB_BOISSONS) {
        return 1;
    }
    return 0;
}

int boisson_disponible(Catalogue c, int numero)
{
    // On teste le numero avant de lire le tableau, pour ne pas en sortir
    if (numero_valide(numero) == 0) {
        return 0;
    }
    if (c.boissons[numero - 1].stock > 0) {
        return 1;
    }
    return 0;
}

int boisson_prix(Catalogue c, int numero)
{
    if (numero_valide(numero) == 0) {
        return 0;
    }
    return c.boissons[numero - 1].prix;
}

void catalogue_afficher_menu(Catalogue c)
{
    int i;
    int nb_affichees = 0;

    printf("--- Boissons disponibles ---\n");
    for (i = 0; i < NB_BOISSONS; i++) {
        // Une boisson epuisee n'est pas affichee,
        // mais les autres gardent leur numero
        if (c.boissons[i].stock > 0) {
            printf("%d. %s : ", i + 1, c.boissons[i].nom);
            afficher_prix(c.boissons[i].prix);
            printf("\n");
            nb_affichees++;
        }
    }
    if (nb_affichees == 0) {
        printf("Aucune boisson disponible.\n");
    }
}

Catalogue catalogue_retirer_boisson(Catalogue c, int numero)
{
    // La disponibilite garantit que le stock ne devient jamais negatif
    if (boisson_disponible(c, numero) == 1) {
        c.boissons[numero - 1].stock--;
    }
    return c;
}

Catalogue catalogue_reapprovisionner(Catalogue c, int numero, int quantite)
{
    // Un numero invalide ou une quantite negative ne change rien
    if (numero_valide(numero) == 1 && quantite > 0) {
        c.boissons[numero - 1].stock += quantite;
    }
    return c;
}
