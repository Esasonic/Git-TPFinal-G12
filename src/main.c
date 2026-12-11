/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"

#define MAX_STEPS 1000

/*
 * Enchaîne jusqu'à N générations en affichant chacune d'elles.
 * S'arrête plus tôt si la population s'éteint ou devient stable.
 * Retourne 0 si OK, -1 si erreur mémoire.
 */
static int runSimulation(Cell **grid, int *generation)
{
    int steps = askIntInRange("Nombre de générations (1 à 1000) : ", 1, MAX_STEPS);
    if (steps < 0) {
        return 0;
    }

    if (countAliveCells(grid) == 0) {
        printf("Population éteinte à la génération %d.\n", *generation);
        return 0;
    }

    for (int step = 0; step < steps; step++) {
        Cell **previous = copyGrid(grid);
        if (previous == NULL) {
            return -1;
        }
        if (nextGeneration(grid) != 0) {
            freeGrid(previous);
            return -1;
        }
        (*generation)++;
        printGrid(grid, *generation);

        int stable = gridsAreEqual(previous, grid);
        freeGrid(previous);

        if (countAliveCells(grid) == 0) {
            printf("Population éteinte à la génération %d.\n", *generation);
            break;
        }
        if (stable) {
            printf("Population stable depuis la génération %d.\n", *generation - 1);
            break;
        }
    }
    return 0;
}

int main(void)
{
    srand((unsigned int) time(NULL));

    Cell **grid = createRandomGrid();
    if (grid == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer la grille.\n");
        return EXIT_FAILURE;
    }

    int generation = 0;
    int option = -1;

    printGrid(grid, generation);

    while (option != 0) {
        printMenu();
        option = askInt("Votre choix : ");

        switch (option) {
            case 0:
                printf("Au revoir !\n");
                break;
            case 1:
                if (nextGeneration(grid) != 0) {
                    fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                    option = 0;
                    break;
                }
                generation++;
                printGrid(grid, generation);
                break;
            case 2:
                if (runSimulation(grid, &generation) != 0) {
                    fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                    option = 0;
                }
                break;
            default:
                printf("Option inconnue.\n");
                break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}