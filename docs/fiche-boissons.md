# Fiche du module Boissons

Responsable : Yomna

## À quoi sert le module
Il gère les 5 boissons de la machine : leur nom, leur prix et leur stock.

## Les structures
- `Boisson` : un nom (texte), un prix en centimes (entier) et un stock (entier).
- `Catalogue` : un tableau de 5 `Boisson`.

Les prix sont en centimes (`120` pour 1,20 EUR), car les calculs avec des nombres à virgule ne sont pas exacts.

## Les fonctions
| Fonction | Rôle |
|---|---|
| `catalogue_init` | crée les 5 boissons avec un stock à 0 |
| `numero_valide` | indique si le numéro est entre 1 et 5 |
| `boisson_disponible` | indique s'il reste au moins une boisson |
| `boisson_prix` | donne le prix en centimes |
| `catalogue_afficher_menu` | affiche les boissons disponibles et leur prix |
| `catalogue_retirer_boisson` | enlève une unité après une vente |
| `catalogue_reapprovisionner` | ajoute des unités au stock |
| `afficher_prix` | affiche des centimes sous la forme `1,20 EUR` |

## Points importants
- Le client tape un numéro de 1 à 5, mais un tableau commence à 0 : on utilise `numero - 1`.
- Une boisson épuisée n'apparaît pas dans le menu. Les autres gardent leur numéro. Si le client tape quand même son numéro, la vente est refusée.
- Les fonctions reçoivent une copie du catalogue et renvoient le catalogue modifié : il faut donc récupérer le résultat (`c = catalogue_retirer_boisson(c, numero);`).
- Le numéro est vérifié avant de lire le tableau, pour ne pas sortir de ses limites.
