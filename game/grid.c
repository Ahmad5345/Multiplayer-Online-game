#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <math.h>
#include "file.h"
#include "mem.h"

#define GoldTotal 250
#define GoldMinNumPiles 10 // minimum number of gold piles
#define GoldMaxNumPiles 30 // maximum number of gold piles

typedef struct point {
    char hasplayer; // basically it is the character for player A...C...Z
    char character; // The underlying character . or # or | or -
    int gold; // amount of gold on this spot, if it is larger than 0 then a * appears on this point
    int visible;
    char* personAddress;
} point_t;

typedef struct grid {
    int cols;  // number of columns
    int rows;  // number of rows
    point_t** map; // a 2D array of point_t
} grid_t;

static char stringHelper(point_t point, point_t original);

static grid_t* grid_new(int rows, int cols) { //allocating memory for grid_t

    if (rows == 0) {
        fprintf(stderr, "grid_new failed: rows = 0\n"); 
        return NULL;
    }

    if (cols == 0) {
        fprintf(stderr, "grid_new failed: cols = 0\n");
        return NULL;
    }

    grid_t* grid = (grid_t*)malloc(sizeof(grid_t));

    if (grid == NULL) {
        fprintf(stderr, "Error allocating memory for grid\n");
        return NULL;
    }

    grid->rows = rows;
    grid->cols = cols;

    grid->map = (point_t**)malloc(rows * sizeof(point_t*));

    if (grid->map == NULL) {
        fprintf(stderr, "Memory allocation failed for pointers array.\n");
        free(grid);
        return NULL;
    }

    for (int i = 0; i < rows; i++) {
        grid->map[i] = (point_t*)malloc(cols * sizeof(point_t));
        if (grid->map[i] == NULL) {
            fprintf(stderr, "Memory allocation failed for row %d.\n", i);
            // Free memory allocated so far before returning
            for (int j = 0; j < i; j++) {
                mem_free(grid->map[j]);
            }
            free(grid->map);
            free(grid);
            return NULL;
        }
    }

    return grid;
}

grid_t* grid_load(FILE* map){ // load the grid with the map (. - | #)

  int rows = file_numLines(map);
  char* line = file_readLine(map);
  rewind(map);
  int cols = strlen(line);
  free(line);

  grid_t* grid = grid_new(rows, cols); //allocate memory first

  // Read the file and populate the array with the map file
  for (int r = 0; r < rows; r++) {
    line = file_readLine(map);
    int c;
    for (c = 0; c < cols; c++) {
      grid->map[r][c].hasplayer = '\0'; //initialize hasplayer with NULL
      grid->map[r][c].character = line[c]; //initialize character with whatever is on the map
      grid->map[r][c].gold = 0; // set gold to zero because we will distribute gold later
      grid->map[r][c].visible = 2;
      grid->map[r][c].personAddress = "";
    }
    free(line);
  }
  
  return grid;

}

grid_t* grid_load_blank(grid_t* original){ // load a blank map, it does not have anything other than space for the (rows x cols)

  int rows = original->rows;
  int cols = original->cols;

  grid_t* grid = grid_new(rows, cols);

  // Read the file and populate the array 
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
      grid->map[r][c].hasplayer = '\0';
      grid->map[r][c].character = '\0';
      grid->map[r][c].gold = 0;
      grid->map[r][c].visible = 0;
      grid->map[r][c].personAddress = "";
    }
  }
  
  return grid;

}

void grid_reset(grid_t* toReset){ // reset the grid with things like player id and gold back to it's symbol form (- | # .)

    for (int r = 0; r < toReset->rows; r++) {
      for (int c = 0; c < toReset->cols; c++) {
        if (toReset->map[r][c].visible == 2){
        toReset->map[r][c].visible = 1;
        }
      }
  } 
}

void grid_delete(grid_t* grid) { //delete grid
    if (grid != NULL) {
        for (int i = 0; i < grid->rows; i++) {
            free(grid->map[i]);
        }
        free(grid->map);
        free(grid);
    }
}

void grid_setVisible(grid_t* grid, int visible, int x, int y){

  grid->map[y][x].visible = visible;

}

char* grid_String (grid_t* grid, grid_t* original){ // make the grid into a string and return it

  char* str = (char *)malloc(((grid->rows * grid->cols)+1 + grid->rows) * sizeof(char));
  int count = 0;

  for (int i =0; i<grid->rows; i++){
    for (int j=0; j <grid->cols; j++){
    
      str[count] = stringHelper(grid->map[i][j], original->map[i][j]);
      count++;

    }
    str[count] = '\n';
    count++;
 
  }

  str[count] = '\0';
  return str; 
}

char grid_getCharacter(grid_t* grid, int x, int y){ // get the Playerid on a point or the gold * or the symbol if player is not on it and gold is not on it

  return grid->map[y][x].character;

}

static char stringHelper(point_t point, point_t original){ // helper for above functions

  if (point.visible == 0){
    return ' ';
  }
  if (point.visible == 1){
    return original.character;
  }

  if (point.visible == 2){

  if (original.hasplayer != '\0'){
    return original.hasplayer;
  } 

  if (original.gold > 0){
    return '*';
  }

  return original.character;

  }

  return '\0';

}

void grid_setGold(grid_t* grid, int x, int y, int gold){ // change gold of a point

  grid->map[y][x].gold = gold;

}

int grid_getgold(grid_t* grid, int x, int y){

  return grid->map[y][x].gold;

}

char* grid_setPlayer(grid_t* grid, int prevX, int prevY, int x, int y, char playerId , char* address){ // move PlayerID from prev X and Y to new X and Y

  if (prevX == -1){
  
    grid->map[y][x].hasplayer = playerId;
    grid->map[y][x].personAddress = address;
    return "";

  }
  char temp;
  char* temp_Address;



  if (grid->map[y][x].hasplayer != '\0'){

    temp = grid->map[y][x].hasplayer;
    temp_Address = grid->map[y][x].personAddress;
  } else {
    temp = '\0';
    temp_Address = "";
  }

    grid->map[prevY][prevX].hasplayer = temp;
    grid->map[prevY][prevX].personAddress = temp_Address;
    grid->map[y][x].hasplayer = playerId;
    grid->map[y][x].personAddress = address;
  
  if (grid->map[y][x].gold > 0){
      grid->map[y][x].gold = 0;
  } 
 return temp_Address;

}

void grid_setCharacter(grid_t* grid, int x, int y, char character){ // set the base character of a map

  
  grid->map[y][x].character = character;

}

void grid_spreadGold(grid_t* grid){ //spead gold around randomly

  //srand(getpid());
  //int counter = 0;

  int NumberOfPiles = rand() % (GoldMaxNumPiles - GoldMinNumPiles + 1) + GoldMinNumPiles;
  //fprintf(stdout, "Number of piles: %d\n", NumberOfPiles);

  int toBeDropped = GoldTotal;
  int x;
  int y;
  //int current;

  while (toBeDropped > 0){

    x = rand() % grid->cols;
    y = rand() % grid->rows;
    int current;

    if (grid->map[y][x].character == '.' && grid->map[y][x].gold == 0){
      if(NumberOfPiles == 1) {
        current = toBeDropped;
        toBeDropped = toBeDropped - current;
      } else {
        current = rand() % (50 - NumberOfPiles + 1);
        while(toBeDropped - current < 0) {
          current = rand() % (50 - NumberOfPiles + 1);
        }
        toBeDropped = toBeDropped - current;
        
      }

      //counter += current;


      //if (current == 0){
      //  current++;
      //}

      NumberOfPiles--;
      //toBeDropped = toBeDropped - current;
      //fprintf(stdout, "current drop: %d\n", current);
      grid_setGold(grid, x, y, current);


    }
  }

  //fprintf(stdout, "TOTAL AMOUNT DROPPED: %d\n", counter);
} 

// Function to check if a grid point is a 'room spot'
static bool isRoomSpot(grid_t* grid, int row, int col) {
  if (grid_getCharacter(grid, col, row) == '.') {
    return true;
  }

  return false;
}

// Function to check if a line segment intersects any blocking grid point
static void isBlocking(grid_t* grid, grid_t* map, int pr, int pc, int r, int c) {
    int dr = r - pr;
    int dc = c - pc;
    int inc_r = (dr > 0) ? 1 : -1;
    int inc_c = (dc > 0) ? 1 : -1;
    int curr_r = pr;
    int curr_c = pc;
    int ceil_r = pr;
    int ceil_c = pc;

    dr = abs(dr);
    dc = abs(dc);

    if (dr == 0) {  // Horizontal line
        for (int i = 1; i < dc; i++) {
            curr_c += inc_c;
            if (!isRoomSpot(grid, pr, curr_c)){
                grid_setVisible(map, 2, curr_c, curr_r);
                return;
            }
        }
    } else if (dc == 0) {  // Vertical line
        for (int i = 1; i < dr; i++) {
            curr_r += inc_r;
            if (!isRoomSpot(grid, curr_r, pc)){
                grid_setVisible(map, 2, curr_c, curr_r);
                return;
            }
        }
    } else {  // Diagonal line
        int num_steps = (dr > dc) ? dr : dc;
        double step_r = (double)dr / num_steps;
        double step_c = (double)dc / num_steps;
        double curr_step_r = 0;
        double curr_step_c = 0;

        for (int i = 0; i < num_steps; i++) {
            curr_step_r += step_r;
            curr_step_c += step_c;
            curr_r = pr + (int)(curr_step_r) * inc_r;
            curr_c = pc + (int)(curr_step_c) * inc_c;
            ceil_r = pr + (int)(ceil(curr_step_r)) * inc_r;
            ceil_c = pc + (int)(ceil(curr_step_c)) * inc_c;
            if (!isRoomSpot(grid, curr_r, curr_c)){
                grid_setVisible(map, 2, curr_c, curr_r);
                if ((ceil_c <= map->cols-1) && (ceil_r <= map->rows-1) && ceil_c > 0 && ceil_r > 0){
                  if (!isRoomSpot(grid, ceil_r, ceil_c)){

                    return;
                  }
                } else {
                  return;
                }

            }
        }
    }
        grid_setVisible(map, 2, c, r);
}

void grid_radar(int Player_x, int Player_y, grid_t* blank, grid_t* grid) {
  grid_reset(blank);

  for (int i =0; i<blank->rows; i++){
    for (int j=0; j <blank->cols; j++){
      isBlocking(grid, blank, Player_y, Player_x, i, j);
    }
  }

}
