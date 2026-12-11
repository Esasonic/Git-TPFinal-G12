#ifndef DISPLAY_H
#define DISPLAY_H

#include "grid.h"

#define SYMBOL_ALIVE 'X'
#define SYMBOL_DEAD  '.'

/* Affiche le numéro de génération puis la grille. */
void printGrid(Cell **grid, int generation);

/* Affiche le menu principal. */
void printMenu(void);

/* Pose une question et lit un entier au clavier (redemande tant que la saisie est invalide). */
int askInt(const char *question);

/* Comme askInt, mais redemande tant que la valeur n'est pas dans [min, max].
 * Retourne -1 si l'entrée est terminée (Ctrl+D). */
int askIntInRange(const char *question, int min, int max);

#endif