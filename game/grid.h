#ifndef GRID_H
#define GRID_H

#include <stdio.h>
#include <unistd.h>

typedef struct point {
    char hasplayer;
    char character;
    int gold;
} point_t;

typedef struct grid {
    int cols;
    int rows;
    point_t** map;
} grid_t;

void grid_delete(grid_t* grid);
char* grid_String(grid_t* grid, grid_t* original);
void grid_setGold(grid_t* grid, int x, int y, int gold);
char* grid_setPlayer(grid_t* grid, int prevX, int prevY, int x, int y, char playerId , char* address);
grid_t* grid_load(FILE* map);
grid_t* grid_load_blank(grid_t* original);
char grid_getCharacter(grid_t* grid, int x, int y);
void grid_setCharacter(grid_t* grid, int x, int y, char character);
void grid_spreadGold(grid_t* grid);
void grid_reset(grid_t* toReset);
void grid_setVisible(grid_t* grid, int visible, int x, int y);
int grid_getgold(grid_t* grid, int x, int y);
void grid_radar(int Player_x, int Player_y, grid_t* blank, grid_t* grid); 
#endif /* GRID_H */
