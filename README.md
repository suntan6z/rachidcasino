# RachidCasino — Blackjack simple

Devoir 3, Algorithmique en C (USAL 4M). Un Blackjack simplifié en console, joué avec des Rach$ fictifs de la *Reserve Bank of Rachid*.

## Compiler et lancer

```bash
gcc -Wall -o blackjack blackjack.c
./blackjack
```

## Règles

- Solde de départ : **1000 Rach$**. On mise entre 1 et son solde.
- Jeu de 52 cartes : valeurs 1 à 9 (×4), 10 (×16). L'as vaut toujours 1.
- Le joueur et la banque reçoivent 2 cartes chacun.
- **1. HIT** : le joueur *et* la banque tirent une carte.
  - joueur > 21 → perdu (mise retirée)
  - banque > 21 → gagné (mise ajoutée)
- **2. STAND** : joueur ≥ banque → gagné, sinon perdu.
- **3. QUIT** : on arrête, ni gain ni perte.

## Ce qu'on a fait

| Partie | Points | Contenu |
|---|---|---|
| 1 — Un joueur | 13 | Mise, tirage, boucle `while` HIT / STAND / QUIT, booléen `terminer` |
| 2 — Contre la banque | 5 | `sommeMainBanque`, la banque tire à chaque HIT, comparaison au STAND |
| 3 — Extension | 2 | Tableau `carteMainJoueur` : on affiche les cartes du joueur après chaque tour |

En plus : saisies vérifiées (une lettre ou une mise invalide ne fait pas planter le jeu) et on peut rejouer tant qu'il reste des Rach$.

## Fonctions

| Fonction | Rôle |
|---|---|
| `tirerCarte(min, max)` | Fournie : renvoie un entier aléatoire entre min et max |
| `tirerValeur()` | Renvoie la valeur d'une carte prise au hasard dans `cartes[52]` |
| `demanderMise(solde)` | Redemande la mise tant qu'elle n'est pas valide |
| `afficherMainJoueur(...)` | Affiche les cartes du joueur et leur total (Partie 3) |
| `jouerPartie(solde)` | Joue une partie complète et renvoie le nouveau solde |
| `main()` | Initialise `srand` une seule fois et gère « rejouer » |

## Dépôts

Le dépôt principal est sur [Forgejo](https://git.legaragenumerique.fr/enzo/rachidcasino) : c'est là qu'on pousse et que le prof est collaborateur. [GitHub](https://github.com/suntan6z/rachidcasino) n'est qu'un miroir mis à jour automatiquement, ne rien modifier directement dessus.

> Ne jouez jamais aux jeux d'argent. Le seul jackpot, c'est votre code !
