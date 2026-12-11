#include "file.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int is_valid_save_name(const char *name) {
    if (name == NULL || name[0] == '\0') {
        return 0;
    }
    for (size_t i = 0; name[i] != '\0'; i++) {
        char c = name[i];
        if (c == '/' || c == '\\' || c == ':') {
            return 0;
        }
    }
    if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
        return 0;
    }
    return 1;
}

int save_grid_file(const char *name, const int grid[GRID_SIZE][GRID_SIZE]) {
    if (!is_valid_save_name(name)) {
        fprintf(stderr, "Erreur : nom de sauvegarde invalide.\n");
        return -1;
    }

    char filepath[256];
    int written = snprintf(filepath, sizeof(filepath), "saves/%s.txt", name);
    if (written < 0 || (size_t)written >= sizeof(filepath)) {
        fprintf(stderr, "Erreur : chemin de sauvegarde trop long.\n");
        return -1;
    }

    FILE *fp = fopen(filepath, "w");
    if (fp == NULL) {
        perror("Erreur lors de l'ouverture du fichier de sauvegarde");
        return -1;
    }

    for (int row = 0; row < GRID_SIZE; row++) {
        for (int col = 0; col < GRID_SIZE; col++) {
            char cell = grid[row][col] ? 'X' : '.';
            if (fputc(cell, fp) == EOF) {
                fprintf(stderr, "Erreur lors de l'ecriture de la grille.\n");
                fclose(fp);
                return -1;
            }
        }
        if (fputc('\n', fp) == EOF) {
            fprintf(stderr, "Erreur lors de l'ecriture du retour a la ligne.\n");
            fclose(fp);
            return -1;
        }
    }

    if (fclose(fp) != 0) {
        perror("Erreur lors de la fermeture du fichier");
        return -1;
    }

    printf("Grille sauvegardee dans %s.\n", filepath);
    return 0;
}

int load_grid_file(const char *path, int grid[GRID_SIZE][GRID_SIZE], int *generation) {
    if (path == NULL || path[0] == '\0') {
        fprintf(stderr, "Erreur : chemin de fichier vide.\n");
        return -1;
    }

    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        perror("Erreur : impossible d'ouvrir le fichier");
        return -1;
    }

    int *temp_grid = malloc((size_t)GRID_SIZE * (size_t)GRID_SIZE * sizeof(int));
    if (temp_grid == NULL) {
        fprintf(stderr, "Erreur : allocation memoire impossible.\n");
        fclose(fp);
        return -1;
    }

    char line[GRID_SIZE + 4];

    for (int row = 0; row < GRID_SIZE; row++) {
        if (fgets(line, sizeof(line), fp) == NULL) {
            fprintf(stderr, "Erreur : fichier invalide (nombre de lignes insuffisant).\n");
            free(temp_grid);
            fclose(fp);
            return -1;
        }

        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }

        if (len != (size_t)GRID_SIZE) {
            fprintf(stderr, "Erreur : ligne %d invalide (attendu %d caracteres, recu %zu).\n",
                    row + 1, GRID_SIZE, len);
            free(temp_grid);
            fclose(fp);
            return -1;
        }

        for (int col = 0; col < GRID_SIZE; col++) {
            size_t idx = (size_t)row * (size_t)GRID_SIZE + (size_t)col;
            if (line[col] == 'X') {
                temp_grid[idx] = 1;
            } else if (line[col] == '.') {
                temp_grid[idx] = 0;
            } else {
                fprintf(stderr, "Erreur : caractere inconnu '%c' a la ligne %d, colonne %d.\n",
                        line[col], row + 1, col + 1);
                free(temp_grid);
                fclose(fp);
                return -1;
            }
        }
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        if (len > 0) {
            fprintf(stderr, "Erreur : fichier invalide (lignes supplementaires detectees).\n");
            free(temp_grid);
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);
OBOBOBOBOBOBOBOBOBOB
    for (int row = 0; row < GRID_SIZE; row++) {
        for (int col = 0; col < GRID_SIZE; col++) {
            grid[row][col] = temp_grid[(size_t)row * (size_t)GRID_SIZE + (size_t)col];
        }
    }

    free(temp_grid);

    if (generation != NULL) {
        *generation = 0;
    }

    printf("Grille chargee depuis %s (generation remise a 0).\n", path);
    return 0;
}
