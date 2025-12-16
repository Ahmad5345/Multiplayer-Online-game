#include <stdlib.h> // For malloc, free
#include <string.h> // For strcpy, strlen
#include "mem.h"
#include "grid.h"
#include "message.h"

typedef struct player{

  char id;
  char* name;
  int x;
  int y;
  int currentGold;
  grid_t* map;
  addr_t address;

} player_t;

player_t* player_new(char id, char* name, int x, int y, grid_t* map, addr_t addr){

  player_t* player = malloc(sizeof(player_t));

  player->id = id;
  player->name = name;
  player->x = x;
  player->y = y;
  player->currentGold = 0;
  player->map = map;
  player->address = addr;

  return player;

}

void player_delete(void *item) {
  player_t *player = (player_t *)item;
  if (player != NULL) {
    grid_delete(player->map);
    mem_free(player->name);
    mem_free(player);
  }
}

char player_get_id(player_t* player) {
    return player->id;
}

void player_set_id(player_t* player, char id) {
    player->id = id;
}

char* player_get_name(player_t* player) {
    return player->name;
}

void player_set_name(player_t* player, char* name) {
    mem_free(player->name);
    player->name = name;
}

int player_get_x(player_t* player) {
    return player->x;
}

void player_set_x(player_t* player, int x) {
    player->x = x;
}

int player_get_y(player_t* player) {
    return player->y;
}

void player_set_y(player_t* player, int y) {
    player->y = y;
}

int player_get_currentGold(player_t* player) {
    return player->currentGold;
}

void player_set_currentGold(player_t* player, int gold) {
    player->currentGold = gold;
}

grid_t* player_get_map(player_t* player) {
    return player->map;
}

void player_set_map(player_t* player, grid_t* map) {
    grid_delete(player->map);
    player->map = map;
}

void player_set_addr(player_t* player, addr_t addr) {
  player->address = addr;
}

addr_t player_get_addr(player_t* player) {
  return player->address;
}

