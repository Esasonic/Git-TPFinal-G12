#ifndef FILE_H
#define FILE_H

#ifndef GRID_SIZE
#define GRID_SIZE 20
#endif

int save_grid_file(const char *name, const int grid[GRID_SIZE][GRID_SIZE]);
int load_grid_file(const char *path, int grid[GRID_SIZE][GRID_SIZE], int *generation);

#endif
