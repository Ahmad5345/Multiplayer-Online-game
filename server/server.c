#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include "playerinformation.h"
#include "grid.h"
#include "message.h"
#include "mem.h"
#include "hashtable.h"
#include "log.h"

typedef struct game {

  hashtable_t* players; // key addr_t: value player module
  grid_t* grid;
  addr_t spectator;
  int numPlayers;
  int remainingGold;
  char* leaderboard[26];

} game_t;

void game_delete(game_t* game) {
  if(game != NULL) {
    grid_delete(game->grid);
  }
}

/* Global constants*/
#define MaxPlayers 26
#define GoldTotal 250
#define GoldMinNumPiles 10 // minimum number of gold piles
#define GoldMaxNumPiles 30 // maximum number of gold piles

/* One global variable */
static game_t* game;

/* Function prototypes */
static void changeSpectator(addr_t from);
static void play(addr_t from,  const char* name);
void playerInfo(addr_t addr, char id, const char* name);
void displayMessage(addr_t from, grid_t* seen);
void collectGold(int x, int y, addr_t from);
bool move(player_t* player, addr_t from, int dx, int dy);
void keyHandle(addr_t from, char key);
void iterate_gold(void* arg, const char* key, void* item);
void iterate_display(void* arg, const char* key, void* item);
static bool handleMessage(void* arg, const addr_t from, const char* message);
static int parseArgs(const int argc, char* argv[], int* seed);




static void changeSpectator(addr_t from){

  if (message_isAddr(game->spectator)){
    message_send(game->spectator, "QUIT You have been replaced by a new spectator.");
  }

  game->spectator = from;

  char grid_message[50];
  char gold_message[50];

  sprintf(grid_message, "GRID %d %d", game->grid->rows, game->grid->cols);
  sprintf(gold_message, "GOLD %d %d %d", 0, 0, game->remainingGold);

  message_send(from, grid_message);
  message_send(from, gold_message);
  displayMessage(from, game->grid);
}

static void play(addr_t from, const char* name){
  if (game->numPlayers >= MaxPlayers){
    message_send(from, "QUIT Game is full: no more players can join.");
    return;
  }

  char* str = (char *)mem_malloc_assert((strlen(name) + 1) * sizeof(char), "Error making a copy of name");
  strcpy(str, name);
  char* current = str;
  bool flag = false;
  while (*current) {
    if (!isspace(*current)){
      flag = true;
      break;
    }
      str++;
    }

  if (flag == false){
    message_send(from, "QUIT Sorry - you must provide player's name.");
    return;
  }

  int length = strlen(str);
  for (int i = 0; i < length; i++) {
    if (!isgraph(str[i]) && !isblank(str[i])) {
      str[i] = '_';
    }
  }

 char playerletter = 'A' + game->numPlayers;

 // Creates new player and add to player hashtable
 playerInfo(from, playerletter, name);

}

// Revised playerInfo Func to use playerinformation functions# CS50 Nuggets Implementation

void playerInfo(addr_t addr, char id, const char* name) {
  // Random spawn cord generation
  int x, y;

  char* copy_name = malloc(strlen(name) + 1);
  strcpy(copy_name, name);


  do {
    x = rand() % game->grid->cols;
    y = rand() % game->grid->rows;
  } while(grid_getCharacter(game->grid, x, y) != '.');

  //flog_d(stdout, "\n x = %d; ", x);
  //flog_d(stdout, " y = %d\n", y);


  // Convert map to string
  //char* map = grid_String(grid);

  grid_t* seen = grid_load_blank(game->grid);

  const char* real = message_stringAddr(addr);
  char* copy = malloc(strlen(real) + 1);
  strcpy(copy, real);
  grid_setPlayer(game->grid, -1, -1, x, y, id, copy);
  grid_radar(x, y, seen, game->grid);

  // Create new player
  player_t* newPlayer = player_new(id, copy_name, x, y, seen, addr);

  // Insert player into game hashtable and increase number of players
  hashtable_insert(game->players, copy, newPlayer);

  game->leaderboard[game->numPlayers] = copy;

  game->numPlayers++;

  char ok_message[50];
  char grid_message[50];
  char gold_message[50];

  sprintf(ok_message, "OK %c", id);
  sprintf(grid_message, "GRID %d %d", game->grid->rows, game->grid->cols);
  sprintf(gold_message, "GOLD %d %d %d", 0, 0, game->remainingGold);

  message_send(addr, ok_message);
  message_send(addr, grid_message);
  message_send(addr, gold_message);

  hashtable_iterate(game->players, NULL, iterate_display);

  if (message_isAddr(game->spectator)){

      displayMessage(game->spectator, game->grid);

  }

}

void displayMessage(addr_t from, grid_t* seen) {
  char* seen_str = grid_String(seen, game->grid);
  int gr = ((game->grid->rows * game->grid->cols)+1 + game->grid->rows)+8;
  char *display_message = mem_malloc_assert(gr * sizeof(char), "Error assigning memory for display_message");
  sprintf(display_message, "DISPLAY\n%s", seen_str);
  message_send(from, display_message);
  mem_free(display_message);
}

void iterate_leaderboard(void* arg, const char* key, void* item){

  char* message = (char*)arg;
  player_t* player = (player_t*)item;
  addr_t from = player_get_addr(player);

  message_send(from, message);

  
}


void collectGold(int x, int y, addr_t from) {
  int gold;

  // Check if spot player is on gold pile
  if ((gold = grid_getgold(game->grid, x, y)) > 0) {
    game->remainingGold -= gold;
    const char* address = message_stringAddr(from);
    player_t* player = hashtable_find(game->players,address);
    //mem_free(address);
    player_set_currentGold(player, player_get_currentGold(player) + gold);
    hashtable_iterate(game->players, &gold, iterate_gold);
    char gold_message[50];
    sprintf(gold_message, "GOLD %d %d %d", gold, player_get_currentGold(player), game->remainingGold);
    message_send(from, gold_message);

    if (message_isAddr(game->spectator)){

      char gold_spectator[50];
      sprintf(gold_spectator, "GOLD 0 0 %d", game->remainingGold);
      message_send(game->spectator, gold_spectator);
    }
    if (game->remainingGold <= 0){
      char message[2600] = "QUIT GAME OVER\n";
        
        for (int j = 0;j <game->numPlayers; j++){
            
            char* person = game->leaderboard[j];
            char gold[4];
            
            char id[20];
            player_t* player = hashtable_find(game->players, person);
            sprintf(gold, "%d",player_get_currentGold(player));
            int playerID = player_get_id(player);
            char c = playerID;
            sprintf(id, "%c", c);
            strcat(message, id);
            //strcat(message, player_get_id(player));
            strcat(message, "  ");
            strcat(message, gold);
            strcat(message, "  ");
            strcat(message, player_get_name(player));
            strcat(message, "\n");
            const char * name = player_get_name(player);
            flog_s(stdout, "\n name = %s; ", name);
        }
      
        strcat(message, "\0");

        hashtable_iterate(game->players, &message, iterate_leaderboard);

        if (message_isAddr(game->spectator)){

          displayMessage(game->spectator, game->grid);

        }
        hashtable_delete(game->players, (void (*)(void *))player_delete);
        game_delete(game);
        mem_free(game);
        exit(0);
    }
        
  }
}

bool move(player_t* player, addr_t from, int dx, int dy){

    int x = player_get_x(player);
    int y = player_get_y(player);

  //flog_d(stdout, "\n x = %d; ", x);
  //flog_d(stdout, " y = %d\n", y);

  if (grid_getCharacter(game->grid, x+dx, y + dy) == '.' || grid_getCharacter(game->grid,x + dx, y + dy) == '#') {

    collectGold(x + dx, y + dy, from);
    const char* real = message_stringAddr(from);
    char* copy = malloc(strlen(real) + 1);
    strcpy(copy, real);
    char* temp_Address = grid_setPlayer(game->grid, x, y, x + dx, y + dy, player_get_id(player), copy);
    player_set_x(player, x + dx);
    player_set_y(player, y +dy);
    grid_radar(x + dx, y + dy, player_get_map(player), game->grid);
    if (strcmp(temp_Address, "") != 0){

    player_t* replace_player = hashtable_find(game->players, temp_Address);

    player_set_x(replace_player, x);
    player_set_y(replace_player, y);
    grid_radar(x, y, player_get_map(replace_player), game->grid);
    }
    hashtable_iterate(game->players, NULL, iterate_display);

    if (message_isAddr(game->spectator)){

    displayMessage(game->spectator, game->grid);

    }
    return true;

  } else {
    return false;
  }
}

void handleQuit(addr_t from){

  player_t* quitter = hashtable_find(game->players, message_stringAddr(from));
  int x = player_get_x(quitter);
  int y = player_get_y(quitter);

  grid_setPlayer(game->grid, -1, -1, x, y, '\0', "");

  hashtable_iterate(game->players, NULL, iterate_display);

  if (message_isAddr(game->spectator)){

    displayMessage(game->spectator, game->grid);

  }


  message_send(from, "QUIT Thanks for playing!");

}

void keyHandle(addr_t from, char key) {
  player_t* player = hashtable_find(game->players, message_stringAddr(from));
  bool flag = true;
  if (message_eqAddr(from, game->spectator)){

    return;

  }

  switch (key) {
  case 'Q':
    //Quit
    handleQuit(from);
    break;
  case 'h':
    //left
    move(player, from, -1, 0);
    break;
  case 'l':
    //right
    move(player, from, 1, 0);
    break;
  case 'j':
    //down
     move(player, from, 0, 1);
    break;
  case 'k':
    //up
    move(player, from, 0, -1);
    break;
  case 'y':
    //up and to the left
    move(player, from, -1, -1);
    break;
  case 'u':
    //up and to the right
    move(player, from, 1, -1);
    break;
  case 'b':
    //down and to the left
    move(player, from, -1, 1);
    break;
  case 'n':
    //down and to the right
    move(player, from, 1, 1);
    break;

  case 'H':
    //left Most
    while(flag){
      flag = move(player, from, -1, 0);
    }
    break;
  case 'L':
    //right most
    while(flag){
      flag = move(player, from, 1, 0);
    }
    break;
  case 'J':
    //down most
    while(flag){
     flag = move(player, from, 0, 1);
    }
    break;
  case 'K':
    //up most
    while(flag){
      flag = move(player, from, 0, -1);
    }
    break;
  case 'Y':
    //up and to the left most
    while(flag){
      flag = move(player, from, -1, -1);
    }
    break;
  case 'U':
    //up and to the right most
    while(flag) {
      flag = move(player, from, 1, -1);
    }
    break;
  case 'N':
    while(flag) {
      flag = move(player, from, 1, 1);
    }
    break;
  case 'B':
    while(flag) {
      flag = move(player, from, -1, 1);
    }
    break;
  default:
    message_send(from, "ERROR Usage: Invalid keystorke");
    break;
  }
}

void iterate_gold(void* arg, const char* key, void* item) {
  //int* gold = arg;
  player_t* player = (player_t*)item;
  addr_t from = player_get_addr(player);

  char gold_message[50];
  sprintf(gold_message, "GOLD %d %d %d", 0, 0, game->remainingGold);
  message_send(from, gold_message);
}

void iterate_display(void* arg, const char* key, void* item) {
  player_t* player = (player_t*)item;
  addr_t from = player_get_addr(player);
  displayMessage(from, player_get_map(player));

}

static bool handleMessage(void* arg, const addr_t from, const char* message){

  if (strncmp(message, "PLAY ", strlen("PLAY ")) == 0) {

    const char* playername = message + strlen("PLAY ");

    flog_s(stdout, "\n name = %s; ", playername);
    play(from, playername);

  } else if (strncmp(message, "SPECTATE", strlen("SPECTATE")) == 0) {

    changeSpectator(from);

  } else if (strncmp(message, "KEY ", strlen("KEY ")) == 0) {

    const char* key = message + strlen("KEY ");
    keyHandle(from , key[0]);

  } else{

    fprintf(stderr, "Error: Server cannot use the following message:- %s\n", message);
    return true; //Return true if any fatal error.

  }

  return false;

}

static int parseArgs(const int argc, char* argv[], int* seed){

  // check if the number of arguments are either 1 or 2
  if (argc != 2 && argc != 3){
    fprintf(stderr, "Error: Wrong number of arguments given. Should be:- ./server map.txt [seed]\n");
    return 1;
  }


  if (argc == 3){

    *seed = atoi(argv[2]);

    if (*seed < 1){
      fprintf(stderr, "Error: seed must be positive");
      return 4;
    }


    if (*seed == 0 && strcmp(argv[2], "0") != 0) {
      fprintf(stderr, "Error: Conversion failed or input is not a valid integer.\n");
      return 2;
    }
    srand(*seed);
  } else {

    srand(getpid());
  }

  // Open the file for reading
  FILE* file = fopen(argv[1], "r");
  if (file == NULL) {
    fprintf(stderr, "Error opening Mapfile.\n");
    return 3;
  }
  fclose(file);

  return 0;
}


int main (const int argc, char* argv[]){

  int seed = 0;

  if (parseArgs(argc, argv, &seed) != 0){
    return 1;
  }

  game = malloc(sizeof(game_t));

  game->players= hashtable_new(26);

  char* filename = argv[1];

  FILE* file = fopen(filename, "r"); //do I have to error check again if file is NULL?
  game->grid = grid_load(file);
  fclose(file);

  game->spectator = message_noAddr(); //initialize spectator

  game->remainingGold = GoldTotal;

  grid_spreadGold(game->grid);
  
  // Initialize the leaderboard array with some values
  for (int i = 0; i < 26; i++) {
      game->leaderboard[i] = ""; // Just an example initialization
    }

  if (message_init(stderr) == 0) { // log errors to stderr
      return 2; // failure to initialize message module
  }

  bool ok =  message_loop(NULL, 0, NULL, NULL, handleMessage);

  // shut down the message module
  message_done();

  return ok? 0 : 1; // status code depends on result of message_loop
}
 
