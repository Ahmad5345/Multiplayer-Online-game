#ifndef PLAYERINFORMATION_H
#define PLAYERINFORMATION_H

#include "grid.h"
#include "message.h"

typedef struct player player_t;

player_t* player_new(char id, const char* name, int x, int y, grid_t* map, addr_t addr);
void player_delete(player_t* player);

char player_get_id(player_t* player);
void player_set_id(player_t* player, char id);

const char* player_get_name(player_t* player);
void player_set_name(player_t* player, const char* name);

int player_get_x(player_t* player);
void player_set_x(player_t* player, int x);

int player_get_y(player_t* player);
void player_set_y(player_t* player, int y);

int player_get_currentGold(player_t* player);
void player_set_currentGold(player_t* player, int gold);

grid_t* player_get_map(player_t* player);
void player_set_map(player_t* player, grid_t* map);

void player_set_addr(player_t* player, addr_t addr);
addr_t player_get_addr(player_t* player);

#endif /* PLAYERINFORMATION_H */

