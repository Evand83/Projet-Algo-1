#ifndef INTERFACE_H
#define INTERFACE_H

#include "caisse.h"
#include "boissons.h"
#include "stats.h"

// Lit un entier entre min et max, recommence tant que la saisie est invalide //
int saisir_entier(int min, int max);

// Demande le nombre de pieces de chaque type et renvoie la caisse remplie //
Caisse saisir_fond_caisse(void);

// Demande au proprietaire de choisir son code (de 1000 a 9999) et le renvoie //
int saisir_code_proprietaire(void);

// Demande le code. Renvoie 1 s'il est bon, 0 sinon //
int demander_code(int code_proprietaire);

#endif