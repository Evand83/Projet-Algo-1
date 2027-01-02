# Fiche du module Caisse

**Responsable** : Calie
**Fichiers** : `header/caisse.h`, `source/caisse.c`

## À quoi sert le module
Il gère l'argent du distributeur : les pièces en caisse, le total, le rendu de monnaie et l'affichage de l'état de la caisse.

## Les structures
- `Caisse` : un tableau de 6 entiers, le nombre de pièces de 2 €, 1 €, 0,50, 0,20, 0,10 et 0,05 (indices 0 à 5). Elle sert aussi à décrire un lot de pièces (pièces insérées, monnaie rendue).
- `ResultatRendu` : `possible` (1 ou 0), `caisse` (la caisse après le rendu) et `rendu` (les pièces rendues).

Les montants sont en centimes (`120` pour 1,20 €), car les calculs avec des nombres à virgule ne sont pas exacts.

## Les fonctions
| Fonction | Rôle |
|---|---|
| `valeur_piece` | donne la valeur en centimes d'une pièce |
| `caisse_init` | crée une caisse vide |
| `caisse_ajouter_piece` | ajoute des pièces d'une valeur |
| `caisse_total` | calcule le total de la caisse en centimes |
| `caisse_rendre_monnaie` | calcule le rendu avec les pièces présentes en caisse |
| `caisse_afficher` | affiche l'état de la caisse |

## Points importants
- Les fonctions reçoivent une copie de la caisse et renvoient la nouvelle : il faut récupérer le résultat (`caisse = caisse_ajouter_piece(caisse, ...)`).
- Le rendu commence par les plus grosses pièces disponibles en caisse. S'il est impossible, la caisse renvoyée est identique à l'originale, et l'Interface travaille sur une copie pour rembourser le client.
- Limite : ce rendu glouton peut répondre « impossible » alors qu'une combinaison existe (avec 1 pièce de 0,50 € et 3 pièces de 0,20 €, rendre 0,60 € échoue, alors que 3 × 0,20 € convient).
- Testé avec un petit programme local : rendu possible, rendu impossible, total.
- Évolution : le rendu retrouve toujours une solution quand elle existe (v1.1).