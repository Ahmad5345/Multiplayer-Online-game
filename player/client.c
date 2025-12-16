#include <ncurses.h>
#include <string.h>
#include <stdlib.h>
#include "message.h"
#include <stdio.h>
#include "mem.h"

int maxSize[4];

//Function Prototypes

static void Grid(const char* message);
static void Ok(const char* message);
static void Gold(const char* message);
static void Display(const char* message);
static void Error(const char* message);
static void Quit(const char* message);

static bool handleInput(void* arg);
static bool handleMessage(void* arg, const addr_t from, const char* message);
static int parseArgs(const int argc, const char* argv[]);

static void initialize();

//End of Function Prototypes


static void Grid(const char* message){

  //sends nrows and then ncolumns
  //Splitting message that is Grid NROWS NCOLUMNS

  //const char* coords = message + strlen("GRID ");
  //int* ux;
  //int* uy;
  initialize();
  sscanf(message, "GRID %d %d", &maxSize[0], &maxSize[1]);
  int uy, ux;
  getmaxyx(stdscr, uy, ux);

  if(ux<maxSize[0] || uy < maxSize[1]) {
    mvprintw(0, 0, "Please resize your window to ");
    printw("%d by %d. Press a valid key to continue the game.\n", maxSize[0], maxSize[1]);
  }
}

static void Ok(const char* message){

  //initialize();

  //this will send the character of the currPlayer
  // Iterate through the characters in the message
    const char* ptr;
    int asciiValue;

    // Iterate through the characters in the message
    for (ptr = message + 3; *ptr != '\0'; ++ptr) {
        // Check if the character is a capital letter
        if (*ptr >= 'A' && *ptr <= 'Z') {
            // Convert the capital letter to its ASCII representation
            asciiValue = (int)(*ptr);
            break; // Break the loop once the capital letter is found
        }
    }

    maxSize[2] = asciiValue;

}

static void Gold(const char* message){
  //print out getGold(playerInfo)
  //amount just collected, total it should have after collection, remaining left
  const char* nums = message + strlen("GOLD ");
  int collected;
  int totalCollected;
  int remaining;

  sscanf(nums, "%d %d %d", &collected, &totalCollected, &remaining);


  //mvprintw(25, 20, "%d; %d", maxSize[0], maxSize[1]);
  if(maxSize[3] == 0) {
    mvprintw(maxSize[0]+1, 20, "\nYour total gold: ");
    printw("%d\n", totalCollected);
  }
  mvprintw(maxSize[0]+2, 20, "\nTotal gold remaining: ");
  printw("%d\n", remaining);
  refresh();
  
}

static void Display(const char* message){

  //refresh() should print out everything we need
  int uy, ux;
  getmaxyx(stdscr, ux, uy);

  if(ux < maxSize[0] || uy < maxSize[1]) {
    mvprintw(maxSize[0]+4, 20, "\nPlease resize your window to ");
    printw("%d by %d. When resized, press a valid key to continue the game.\n", maxSize[0], maxSize[1]);
  }

  else {
    //const char* currGrid = message + strlen("DISPLAY ");
    //mvprintw(0, 0, "%s", currGrid);
    const char* ptr;
    move(0,0);

    char id[20];
    int playerID = maxSize[2];
    char c = playerID;
    sprintf(id, "%c", c);

    // Skip "DISPLAY " to start from the grid
    for (ptr = message + 8; *ptr != '\0'; ++ptr) {
        if (*ptr == *id) {
            addch('@');
        } else {
            addch(*ptr);
        }
    }

    int uy = getmaxy(stdscr);

    for(int i = maxSize[0]+4; i < uy; i++) {
      mvaddstr(i, 0, "\n");
    }
    refresh();
  }

}

static void Error(const char* message){

  //const char* currMessage = message + strlen("ERROR ");
  mvaddstr(maxSize[0]+4, 0, message);
  refresh();
}

static void Quit(const char* message){

  endwin();
  
  // print message from server
  char *space_ptr = strchr(message, ' ');
  if (space_ptr != NULL) {
    printf("%s\n", space_ptr+1);
  } else {
    printf("Invalid QUIT message\n");
  }
  message_done();
  exit(0);
  

  //disconnect from server and delete playerInfo

}



static bool handleInput(void* arg){

  // We use 'arg' to receive an addr_t referring to the 'server' correspondent.
  // Defensive checks ensure it is not NULL pointer or non-address value.
  addr_t* serverp = arg;
  if (serverp == NULL) {
    fprintf(stderr, "handleInput called with arg=NULL");
    return true;
  }
  if (!message_isAddr(*serverp)) {
    fprintf(stderr, "handleInput called without a correspondent.");
    return true;
  }

  char message[5] = "KEY ";

  //while((c = getch()) != 'Q') {
    int c = getch();
    char character = c;
    //printw("%c ", character);

    refresh();

    message[4] = character;
    message_send(*serverp, message);
  //}
 
  return false;

}

static bool handleMessage(void* arg, const addr_t from, const char* message){

  if (arg == NULL || message == NULL) {
    return true; //Return true if any fatal error.
  }

  if (strncmp(message, "OK ", strlen("OK ")) == 0) {

    Ok(message);
    
  } else if (strncmp(message, "GRID ", strlen("GRID ")) == 0) {
  
    Grid(message);

  } else if (strncmp(message, "GOLD ", strlen("GOLD ")) == 0){

    Gold(message);
  
  } else if (strncmp(message, "DISPLAY", strlen("DISPLAY")) == 0){

    Display(message);
  
  } else if (strncmp(message, "QUIT ", strlen("QUIT ")) == 0) {

    Quit(message);
  
  } else if (strncmp(message, "ERROR ", strlen("ERROR ")) == 0) {

    Error(message);
  
  } else {
  
    fprintf(stderr, "Error: Client cannot use the following message:- %s\n", message);
    return true; //Return true if any fatal error.

  }

  return false;

}

static int parseArgs(const int argc, const char* argv[]){

  // check if the number of arguments are either 2 or 3
  if (argc != 3 && argc != 4){
    fprintf(stderr, "Error: Wrong number of arguments given. Should be in the form:- ./client hostname port [playername]");
    return 1;
  }

  if (message_init(stderr) == 0) { // log errors to stderr
      return 2; // failure to initialize message module
  }

  const char* serverHost = argv[1];
  const char* serverPort = argv[2];
  addr_t server;

  if (!message_setAddr(serverHost, serverPort, &server)) {
    fprintf(stderr, "can't form address from %s %s\n", serverHost, serverPort);
    return 3; // bad hostname/port
  }

  if (argc == 4){ // joined as a player
    maxSize[3] = 0; // represents player

    int loop;

    if ((loop = strlen(argv[3])) > 50){
      loop = 50; // MAX NAME LENGTH CAN ONLY BE 50
    }
    else {
      loop = strlen(argv[3]);
    }

    char* playername = malloc(loop + 1);

    for (int i =0; i< loop; i++){
      playername[i] = argv[3][i];
    }
    playername[loop+1] = '\0';

    char message[56];
    strcpy(message, "PLAY ");
    strcat(message, playername);
    message_send(server, message);

    
    mem_free(playername);
   
  } else {
    maxSize[3] = 1; // represents spectator
    message_send(server, "SPECTATE");
    initialize();
  }

  bool ok = message_loop(&server, 0, NULL, handleInput, handleMessage);

  // shut down the message module
  message_done();
  
  return ok? 0 : 1; // status code depends on result of message_loop

}

int main(const int argc, const char* argv[]){

  if (parseArgs(argc, argv) != 0){
    return 1;
  }

  return 0;
}

static void initialize() {
  initscr();
  cbreak();
  noecho();

  

  /*int lx, ly;
  getbegyx(stdscr, ly, lx);

  int uy, ux;
  getmaxyx(stdscr, uy, ux);
  
  
  while (ux > maxSize[0] || uy > maxSize[1]) {
    addstr("\nPlease resize the window\n");
    char c = getch();
    getmaxyx(stdscr, uy, ux);
    if (c == '\n'){
      refresh();
      break;
    }

  }*/


  start_color();
  init_pair(1, COLOR_YELLOW, COLOR_BLACK);
  attron(COLOR_PAIR(1));

  
}


