# Distributeur de boissons chaudes

Projet de langage C, ISEN 1 (décembre 2026).
Un distributeur de boissons qui tourne en boucle et que seul le propriétaire peut arrêter.

## Équipe

| Membre | Compte GitHub | Module(s) | Rôle |
|---|---|---|---|
| Calie | @calie83 | Module 1 : Caisse | Chef de projet (planning, réunions) |
| Evan | @evand83 | Module 3 : Interface + `main.c` | Relecteur principal des pull requests |
| Yomna | @yomnatns | Modules 2 et 4 : Boissons + Statistiques | Responsable des envois |

## Modules

| Module | Fichiers | Responsable | Contenu |
|---|---|---|---|
| 1. Caisse | `caisse.h` / `caisse.c` | Calie | Structure `Caisse`, encaissement, calcul du rendu, remboursement, état de la caisse |
| 2. Boissons | `boissons.h` / `boissons.c` | Yomna | Structure `Boisson` (nom, prix, stock), catalogue, menu, stocks |
| 3. Interface | `interface.h` / `interface.c`, `main.c` | Evan | Menus, saisies contrôlées, code propriétaire, déroulé d'une vente, boucle principale |
| 4. Statistiques | `stats.h` / `stats.c` | Yomna | Tableau 2D des ventes (jours × boissons), bilan du jour et de la semaine, recettes |

## Fonctionnalités (version cible v1.0)

- Saisie au démarrage du fond de caisse, du stock des boissons et du code propriétaire
- Menu des boissons avec prix
- Paiement pièce par pièce, rendu de monnaie avec les pièces présentes en caisse, sinon remboursement sans servir
- État de la caisse (choix 8) et menu propriétaire (choix 9) protégés par code : approvisionner, clôturer la journée, arrêter la machine
- Bilan du jour et de la semaine
- Aucune saisie invalide ne fait planter le programme

Tous les montants sont en centimes, dans des entiers (`120` pour 1,20 €).

## Compiler et utiliser

```bash
make          # compile le programme (crée l'exécutable distributeur)
./distributeur   # lance le distributeur
make run      # compile puis lance (raccourci)
make clean    # supprime les fichiers générés
```

Compilation avec `gcc -Wall -Wextra`, sans avertissement. Pas de variable globale.

## Organisation du travail

- Une branche par module, fusionnée dans `main` par pull request relue par un autre membre
- Tâches suivies dans les issues GitHub, assignées à chacun
- Chaque version est étiquetée (tag) avec une Release GitHub et une entrée dans `CHANGELOG.md`
- Chacun committe avec son propre compte, régulièrement

## Planning

| Échéance | Objectif | État |
|---|---|---|
| Mer. 16/12 | Équipe et responsable des envois déclarés | OK |
| Ven. 18/12 | Jalon 1 : dépôt, README, 4 fichiers `.h`, issues | OK |
| Dim. 27/12 | Jalon 2 : version étiquetée qui compile et fait une vente complète (v0.2) | OK |
| Dim. 03/01 | Rendu final : v1.0 (au minimum), code, rapport, diaporama | |
| Lun. 04/01 | Soutenance | |

Planning réel : voir `docs/planning.md`.

## Utilisation de l'IA

Nous avons utilisé l'IA (Claude) comme aide :
- **Calie (Caisse)** : écriture d'une première version de certains blocs, puis testée et relue par son responsable. Explications des notions de C utilisées.
- **Yomna (Boissons et Statistiques)** : écriture d'une première version de certains blocs, ensuite relue, refaite, commentée et intégrée par leur responsable.
- **Evan (Interface)** : écriture d'une première version de certaines fonctions, ensuite testée, corrigée et commentée par son responsable. Explications ligne par ligne du code..
- **Toute l'équipe** : aide sur Git et GitHub, Makefile, modèles de README, de CHANGELOG et de planning.

Utiliser l'IA pour l'utilisation correcte des conventions en Markdown.

Chaque membre est capable d'expliquer le code de son module et celui des autres membres.
