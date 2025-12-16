# CS50 Nuggets Implementation
### ByteBusters, Winter, 2024

## Server Module
Module to set up a server to run the game on.

### Data Structures
```
typedef struct game {
  hashtable* players; // key addr_t: value player module
  grid_t* grid;
  addr_t spectator;
  int numPlayers;
  int remainingGold;
} game_t;
```

#### Game Struct:

Contains the main information about the current match/game. It uses a hashtable to hold all players, a grid structure for the game map, and a addr_t structure to hold info about the current spectator.

Additionally, the game structure has two int variables for player count and gold count.

### Functions
```
static void changeSpectator(addr_t* from);
static void play(addr_t* from, char* name);
void playerInfo(addr_t* addr, char id, const char* name);
void displayMessage(addr_t from, grid_t* seen);
void collectGold(int x, int y, addr_t from);
void move(player_t* player, addr_t from, int dx, int dy);
void keyHandle(addr_t from, char* key);
void iterate_gold(void* arg, const char* key, void* item);
void iterate_display(void* arg, const char* key, void* item);
static bool handleMessage(void* arg, const addr_t from, const char* message);
static int parseArgs(const int argc, char* argv[], int* seed);
```

### Pseudocode

#### changeSpectator
```
if there is a spectator
   send message: You have been replaced
set spectator to input address
set up GRID, GOLD, and DISPLAY messages
send GRID, GOLD, DISPLAY messages
```

#### play
```
if game is full
   send message about game being full
   return
flag = false
while traversing name string
      if name is not a space
         flag = true
         break
      increment location in name string array
if flag is false
   send invalid name message
   return
go through name
   replace any spaces or invalid characters with '_'
set player letter to letter A-Z
call playerInfo
```

#### playerInfo
```
generate random x and y coords until a valid spot is found
set player on grid, reveal area they can see
create a new player
insert into player hashtable
increment total amount of players
send OK, GRID, GOLD, and DISPLAY messages
```

#### displayMessage
```
convert grid that a player has seen to a string
create the display message
send it to address passed in
```

#### collectGold
```
create gold variable
if a player is on a spot with gold
   subtract that gold amount from game's total gold amount
   find player in game's player hashtable
   add gold amount to players gold count
   send GOLD message to player
   send message about remaining gold to all players
```

#### move
```
check if spot player moved to has gold
set player to space they mvoed to
update what the player has seen
update every player display accordingly
```

#### keyHandle
```
find player in players hashtable using passed in address
depending on key pressed
   quit game for that player
      break
   move left
      break
   move right
      break
   move up
      break
   move down
      break
```

#### iterate_gold
```
gold = arg
cast item to player_t
get player address
send GOLD message to current address
```

#### iterate_display
```
cast item to player_t
get player address
call displayMessage
```

#### handleMessage
```
if message is PLAY
   exract player name
   call play
else if message is SPECTATE
   call changeSpectator
else if message is KEY
   extract key
   call KeyHandle
else
    print error message
    return true
return false
```

#### parseArgs
Checks if there are enough arguments and if they are all valid.
If all valid returns 0, else returns non-zero error code.

### Error Handling
- Return Code 0: Successful execution
- Return Code 1: Not enough arguments
- Return Code 2: Invalid seed or was not converted
- Return Code 3: Cannot open map file
- Return Code 4: Negative seed value

### Testing
Testing for this module shall include:

1. Invalid argument amount test

2. Invalid seed test, such as a negative seed or unconvertable seed test

3. Invalid map file test

4. A successful server set up test

## Client Module

### Data Structures

### Functions
```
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
```

### Pseudocode

#### Grid
```
parse message to extract nrows and ncols
set maxSize[0] to nrows and maxSize[1] to ncols
```

#### Ok
```
call initialize
```

#### Gold
```
sends total gold collected, total collected, remaining collected
```

#### Display
```
if terminal too small
   send message to resize
print terminal
```

#### Error
```
print error message
```

#### Quit
```
close ncurses
print thank you message
shutdown message module
exit
```

#### handleInput
```
get server address
parse message and call function based on wanted message
if message is unknown
   sebd error to stdout
   print true
```

#### handleMessage
```
if arg or message is null
   return true
if message is one known
   call appropriate message
else print error to stdout
```

### Error Handling
- Return Code 0: Successful execution
- Return Code 1: Invalid amount of arguments
- Return Code 2: Failure to initialize message module
- Return Code 3: Invalid host name or port

### Testing
Testing for this module shall include:

1. Invalid argument amount test

2. Invalid host name or port test

3. Successful client initialization as a player

4. Successful client initialization as a spectator

## Grid Module

### Data Structures
```
typedef struct point {
    char hasplayer;
    char character;
    int gold;
} point_t;
```
#### Point:
Defines a point on the map. It contains a variable if a player is at that point, what player, and how much gold is at that point (if any).
```
typedef struct grid {
    int cols;
    int rows;
    point_t** map;
} grid_t;
```

#### Grid:
A structure to store a map file as a grid of rows * cols.

### Functions
```
void grid_delete(grid_t* grid);
char* grid_String(grid_t* grid, grid_t* original);
void grid_setGold(grid_t* grid, int x, int y, int gold);
void grid_setPlayer(grid_t* grid, int prevX, int prevY, int x, int y, char playerId);
grid_t* grid_load(FILE* map);
grid_t* grid_load_blank(grid_t* original);
char grid_getCharacter(grid_t* grid, int x, int y);
void grid_setCharacter(grid_t* grid, int x, int y, char character);
void grid_spreadGold(grid_t* grid);
void grid_reset(grid_t* toReset);
void grid_setVisible(grid_t* grid, int visible, int x, int y);
int grid_getgold(grid_t* grid, int x, int y);
void grid_radar(int Player_x, int Player_y, grid_t* blank, grid_t* grid); 
```

### Pseudocode 

#### grid_delete
```
free memory allocated for map array and grid struct
```

#### grid_String
```
allocate mem for string
convert grid to string
return string
```

#### grid_setGold
```
set gold attribute to random points
```

#### grid_setPlayer
```
set player from one x,y to another
return address of moved player
```

#### grid_load
```
determine number of rows and cols from map file
allocate mem for grid
initialize grid with map file content
return grid
```

#### grid_load_blank
```
allocate mem for grid
initialize map with blank characters
return blank grid
```

#### grid_getCharacter
```
return character at a certain x,y grid
```

#### grid_setCharacter
```
set character at a x,y point in grid
```

#### grid_spreadGold
```
generate random number of gold piles
spread gold randomly
update grid with gold distrib
```

#### grid_reset
```
resets grid to initial state
```

#### grid_setVisible
```
set point in grid as visible
```

#### grid_getgold
```
return gold amount at a point in the map
```

#### grid_radar
```
reset players blank grid
iterate through points in grid
   check if anything blocks visibility and update visibility accordingly
```

### Error Handling
Codes used in testing:
- Return Code 0: Successful Execution
- Return Code 1: Error in function execution

### Testing
Testing for this module shall include:

1. Loading a valid map into a grid

2. Setting gold piles on grid

3. Setting a player in a grid position.

4. Converting the grid to a string

5. Deleting the grid after previous tests are done

## Visualization Module

### Data Structures
None declared in this module!

### Functions
```
bool isRoomSpot(grid_t* grid, int row, int col);
void isBlocking(grid_t* map, int pr, int pc, int r, int c);
```
### Error Handling
- Return Code 0: Successful Execution
- Return Code 1: Error opening map file

### Testing
Testing the grid module consists of setting up a map and grid, dropping a `player` into the map, and running the visualization program to check and see what a player can see. 






## Plan for division of labor

> Update your plan for distributing the project work among your 3(4) team members.
> Who writes the client program, the server program, each module?
> Who is responsible for various aspects of testing, for documentation, etc?

## Limitations

> Bulleted list of any limitations of your implementation.
> This section may not be relevant when you first write your Implementation Plan, but could be relevant after completing the implementation.
