#include <stdio.h>
#include "interface.h"

int main(void)
{
    Distributeur d;
    int code;

    code = saisir_code_proprietaire();
    d.caisse = saisir_fond_caisse();
    d.catalogue = saisir_stock(catalogue_init());
    d.stats = stats_init();

    d = boucle_principale(d, code);

    printf("Au revoir\n");
    return 0;
}