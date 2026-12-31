# Fiche du module Statistiques

Responsable : Yomna

## À quoi sert le module
Il compte les boissons vendues chaque jour de la semaine et calcule les recettes.

## La structure
`Stats` contient :
- `ventes` : un tableau à deux dimensions de 7 lignes (les jours) et 5 colonnes (les boissons) ;
- `jour` : le jour en cours, de 0 à 6.

## Les fonctions
| Fonction | Rôle |
|---|---|
| `stats_init` | met toutes les ventes à 0, au premier jour |
| `stats_enregistrer_vente` | ajoute 1 à la case du jour et de la boisson |
| `stats_cloturer_journee` | passe au jour suivant ; après le 7e jour, repart à zéro |
| `stats_recette_jour` | additionne, pour un jour, nombre vendu x prix |
| `stats_recette_semaine` | additionne les recettes des 7 jours |
| `stats_afficher_bilan_jour` | affiche les ventes et la recette du jour |
| `stats_afficher_bilan_semaine` | affiche le tableau de la semaine et sa recette |

## Points importants
- Deux boucles imbriquées parcourent le tableau : une pour les jours, une pour les boissons.
- La recette n'est pas enregistrée : elle est recalculée à partir des ventes et des prix.
- Le bilan de la semaine doit être affiché avant de clôturer le 7e jour, sinon les ventes sont effacées.
- Une vente n'est enregistrée que si elle réussit (pas en cas de remboursement).
