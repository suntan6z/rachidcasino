#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_CARTES_MAIN 21

int cartes[52] = {
    1,1,1,1, 2,2,2,2, 3,3,3,3, 4,4,4,4,
    5,5,5,5, 6,6,6,6, 7,7,7,7, 8,8,8,8,
    9,9,9,9, 10,10,10,10, 10,10,10,10,
    10,10,10,10, 10,10,10,10
};

/* Fonction fournie : entier aleatoire entre min et max (inclus) */
int tirerCarte(int min, int max) {
    int resultat = (rand() % (max - min + 1)) + min;
    return resultat;
}

/* Retourne la valeur d'une carte tiree au hasard dans le jeu */
int tirerValeur() {
    return cartes[tirerCarte(0, 51)];
}

/* Partie 3 : affiche toutes les cartes tirees par le joueur */
void afficherMainJoueur(int carteMainJoueur[], int nbCartes, int somme) {
    int i;
    printf("Vos cartes : ");
    for (i = 0; i < nbCartes; i++) {
        printf("%d%s", carteMainJoueur[i], (i == nbCartes - 1) ? "" : " - ");
    }
    printf("  (total : %d)\n", somme);
}

/* Demande une mise valide : positive et au maximum egale au solde */
int demanderMise(int solde) {
    int mise = 0;
    do {
        printf("Votre mise (1 a %d Rach$) : ", solde);
        if (scanf("%d", &mise) != 1) {
            mise = 0;
            while (getchar() != '\n');
        }
        if (mise <= 0 || mise > solde) {
            printf("Mise invalide !\n");
        }
    } while (mise <= 0 || mise > solde);
    return mise;
}

/* Joue une partie contre la banque et retourne le nouveau solde */
int jouerPartie(int solde) {
    int carteMainJoueur[MAX_CARTES_MAIN];
    int nbCartesJoueur = 0;
    int sommeMainJoueur = 0;
    int sommeMainBanque = 0;
    int choix;
    bool terminer = false;

    int mise = demanderMise(solde);

    /* Distribution : deux cartes pour le joueur, deux pour la banque */
    carteMainJoueur[nbCartesJoueur++] = tirerValeur();
    carteMainJoueur[nbCartesJoueur++] = tirerValeur();
    sommeMainJoueur = carteMainJoueur[0] + carteMainJoueur[1];
    sommeMainBanque = tirerValeur() + tirerValeur();

    afficherMainJoueur(carteMainJoueur, nbCartesJoueur, sommeMainJoueur);

    while (terminer == false) {
        printf("\n1. HIT   2. STAND   3. QUIT\n");
        printf("Votre choix : ");
        if (scanf("%d", &choix) != 1) {
            choix = -1;
            while (getchar() != '\n');
        }

        if (choix == 1) {
            /* HIT : le joueur ET la banque tirent une carte */
            int carte = tirerValeur();
            carteMainJoueur[nbCartesJoueur++] = carte;
            sommeMainJoueur = sommeMainJoueur + carte;
            sommeMainBanque = sommeMainBanque + tirerValeur();

            printf("Vous tirez un %d.\n", carte);
            afficherMainJoueur(carteMainJoueur, nbCartesJoueur, sommeMainJoueur);

            if (sommeMainJoueur > 21) {
                printf("Vous depassez 21 : PERDU !\n");
                solde = solde - mise;
                terminer = true;
            } else if (sommeMainBanque > 21) {
                printf("La banque depasse 21 : GAGNE !\n");
                solde = solde + mise;
                terminer = true;
            }
        }
        else if (choix == 2) {
            /* STAND : on compare les deux mains */
            if (sommeMainJoueur >= sommeMainBanque) {
                printf("Vous gagnez contre la banque !\n");
                solde = solde + mise;
            } else {
                printf("La banque gagne.\n");
                solde = solde - mise;
            }
            terminer = true;
        }
        else if (choix == 3) {
            printf("Partie abandonnee, ni gain ni perte.\n");
            terminer = true;
        }
        else {
            printf("Choix invalide. Tapez 1, 2 ou 3.\n");
        }
    }

    printf("\n=========== FIN DE PARTIE ===========\n");
    printf("Main joueur  : %d\n", sommeMainJoueur);
    printf("Main banque  : %d\n", sommeMainBanque);
    printf("Solde final  : %d Rach$\n", solde);
    printf("=====================================\n");

    return solde;
}

int main() {
    int solde = 1000;
    int rejouer = 1;

    srand((unsigned)time(NULL));

    printf("========================================\n");
    printf("   RACHIDCASINO - THE BLACKJACK CHALLENGE\n");
    printf("   Reserve Bank of Rachid | Solde : %d Rach$\n", solde);
    printf("========================================\n");

    while (rejouer == 1 && solde > 0) {
        solde = jouerPartie(solde);

        if (solde > 0) {
            printf("\nRejouer ? (1 = oui, 0 = non) : ");
            if (scanf("%d", &rejouer) != 1) {
                rejouer = 0;
            }
        }
    }

    if (solde <= 0) {
        printf("\nPlus de Rach$... La banque de Rachid gagne cette fois !\n");
    }
    printf("Merci d'avoir joue. Solde final : %d Rach$\n", solde);
    printf("NE JOUEZ JAMAIS AUX JEUX D'ARGENT ! LE SEUL JACKPOT, C'EST VOTRE CODE !\n");

    return 0;
}
