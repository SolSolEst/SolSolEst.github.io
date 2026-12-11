

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DIM_X 20          /* nombre maximal de colonnes */
#define DIM_Y 20          /* nombre maximal de lignes   */
#define NB_BATEAUX 3
#define DEBUG 0

static int DimX = 5;      /* colonnes réellement utilisées */
static int DimY = 5;      /* lignes réellement utilisées   */

/* Saisie sécurisée d'un entier dans [min, max] : on boucle tant que
 * la saisie n'est pas un entier valide. */
int saisieentier(const char *invite, int min, int max)
{
    int valeur, n;

    do {
        printf("%s (%d-%d) : ", invite, min, max);
        n = scanf("%d", &valeur);
        if (n == EOF)
            exit(EXIT_FAILURE);
        scanf("%*[^\n]");   /* vide le reste de la ligne */
        getchar();          /* consomme le '\n' */
    } while (n != 1 || valeur < min || valeur > max);

    return valeur;
}

/* Si interractif vaut 0, les dimensions par défaut (5x5) sont conservées. */
void saisiedimension(int interractif)
{
    if (!interractif)
        return;

    do {
        DimX = saisieentier("Nombre de colonnes", 1, DIM_X);
        DimY = saisieentier("Nombre de lignes", 1, DIM_Y);
        if (DimX * DimY < NB_BATEAUX)
            printf("Le plateau doit contenir au moins %d cases.\n", NB_BATEAUX);
    } while (DimX * DimY < NB_BATEAUX);
}

void initplateau(int plateau[][DIM_X])
{
    int ligne, colonne;

    for (ligne = 0; ligne < DimY; ligne++)
        for (colonne = 0; colonne < DimX; colonne++)
            plateau[ligne][colonne] = -1;
}

void afficheplateau(int plateau[][DIM_X])
{
    int ligne, colonne;

    for (colonne = 0; colonne < DimX; colonne++)
        printf("\t%d", colonne + 1);
    printf("\n");

    for (ligne = 0; ligne < DimY; ligne++) {
        printf("%d", ligne + 1);
        for (colonne = 0; colonne < DimX; colonne++) {
            if (plateau[ligne][colonne] == -1)
                printf("\tH");
            else if (plateau[ligne][colonne] == 0)
                printf("\tO");
            else
                printf("\tX");
        }
        printf("\n");
    }
}

/* Vrai si le bateau 'bat' est sur la même case qu'un bateau déjà placé. */
int casepriseparbateau(int bat, int bateaux[][2])
{
    int dern;

    for (dern = 0; dern < bat; dern++)
        if (bateaux[bat][0] == bateaux[dern][0] &&
            bateaux[bat][1] == bateaux[dern][1])
            return 1;
    return 0;
}

void initbateau(int bateaux[][2])
{
    int bat;

    srand(time(NULL));
    for (bat = 0; bat < NB_BATEAUX; bat++) {
        do {
            bateaux[bat][0] = rand() % DimY;
            bateaux[bat][1] = rand() % DimX;
        } while (casepriseparbateau(bat, bateaux));
    }
}

void tir_j1(int tir[2])
{
    tir[0] = saisieentier("\nEntrez la ligne du tir", 1, DimY) - 1;
    tir[1] = saisieentier("Entrez la colonne du tir", 1, DimX) - 1;
}

int touche(int tir[2], int bateaux[][2])
{
    int bat;

    for (bat = 0; bat < NB_BATEAUX; bat++)
        if (tir[0] == bateaux[bat][0] && tir[1] == bateaux[bat][1])
            return 1;
    return 0;
}

void com(int tir[2], int bateaux[][2], int essai)
{
    int ligne = 0, colonne = 0, rang;

    for (rang = 0; rang < NB_BATEAUX; rang++) {
        if (bateaux[rang][0] == tir[0])
            ligne++;
        if (bateaux[rang][1] == tir[1])
            colonne++;
    }

    printf("\nessai %d :\nligne %d -> %d bateaux\ncolonne %d -> %d bateaux\n",
           essai, tir[0] + 1, ligne, tir[1] + 1, colonne);
}

void changeplateau(int tir[2], int bateaux[][2], int plateau[][DIM_X])
{
    plateau[tir[0]][tir[1]] = touche(tir, bateaux) ? 1 : 0;
}

int main(void)
{
    int plateau[DIM_Y][DIM_X];
    int bateaux[NB_BATEAUX][2];
    int tir[2];
    int essais = 0, touches = 0;

    printf("\t**\n\t****Projet bataille navale****\n\t**\n");
    saisiedimension(1);
    initplateau(plateau);
    initbateau(bateaux);

    if (DEBUG == 1) {
        int i;
        for (i = 0; i < NB_BATEAUX; i++)
            printf("bateau %d : (%d,%d)\n", i, bateaux[i][0] + 1, bateaux[i][1] + 1);
    }

    do {
        afficheplateau(plateau);
        tir_j1(tir);

        if (plateau[tir[0]][tir[1]] != -1) {
            printf("Case déjà jouée, rejouez !\n");
            continue;                 /* ne compte ni essai ni touche */
        }

        essais++;
        if (touche(tir, bateaux)) {
            printf("****TOUCHE**** (%d,%d)\n", tir[0] + 1, tir[1] + 1);
            touches++;
        }
        com(tir, bateaux, essais);
        changeplateau(tir, bateaux, plateau);
    } while (touches != NB_BATEAUX);

    printf("\n\n****GAGNE****, vous avez triomphé de l'ennemi en %d tirs\n", essais);
    afficheplateau(plateau);
    return 0;
}
