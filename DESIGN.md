# CS50 Nuggets
## Design Spec
### Bytebusters, 24W


According to the [Requirements Spec](REQUIREMENTS.md), the Nuggets game requires two standalone programs: a client and a server.
Our design also includes grid, playerNeededInfo, and serverNeededInfo modules.
We describe each program and module separately.
We do not describe the `support` library nor the modules that enable features that go beyond the spec.
We avoid repeating information that is provided in the requirements spec.

## Player
The *client* acts in one of two modes:

 1. *spectator*, the passive spectator mode described in the requirements spec.
 2. *player*, the interactive game-playing mode described in the requirements spec.

### User interface

Each player will be able to see what they have seen so far and what is currently within their view. Players cannot see through walls, but have 360 vision besides that. They can only see gold and players that are currently within their vision.
Spectators can see the entire board, including all gold and players currently in the game.


### Inputs and outputs

When beginning the game, the user should input a valid server port, server hostname, and an optional player name. If they input a player name, the user will become a player. Otherwise, they will be a spectator. No two players can have the same name.

The player can input any key, but the server can only process 2 different types of keystroke - the keys to move, and `q` to quit. Otherwise, the server will output that that is not a proper message.

The spectator's only processable input is `q` to quit.

Each time any player inputs a valid key, the server broadcasts updates to clients and clients print their stored grids and gold counts.

### Functional decomposition into modules

The client is comprised of a few different processing modules, and continually keeps track of a few different things, including its x and y, the grid it has seen, and the amount of gold that it has.

Initially, each client must determine whether it is a player or spectator, ensure that the host server and host name are both good, and send a `play` (with its playerName) or `spectate` (by itself) message to the server

When the client receives a message from the server, it will call the appropriate function. For example, when the server calls for the player to print out the amount of gold it has, the player will call the `gold()` function to print that value.

### Pseudo code for logic/algorithmic flow


#### parseArgs
	validate number of arguments and server address
	if client joins with a player name
    ensure that player name is <= 50 characters (only spaces or letters)
      otherwise, truncate the name
		tell server that client joined as player & give the player name
	else
		tell server that client joined as spectator
	make sure that there were no issues in sending the message with handleInput and handleMessage

#### handleMessage
	if fatal error
		return true
	otherwise, valid message
		call corresponding function
		messages supported: OK, GRID, GOLD, DISPLAY, QUIT, ERROR

### Major data structures

We will be utilizing a new data structure called `playerInformation` that stores the information that each player needs to keep track of (its grid and its gold).

We will also be making liberal use of `hashtables`, `arrays`, and other structures from `libcs50`

Each client will have a `grid.h` data structure that keeps track of the grid that they have seen and will also have the algorithm for what the client has seen.

We will also be making liberal use of `hashtables`, `arrays`, and other structures from `libcs50`.

---

## Server
### User interface

The server cannot be directly accessed by individuals except the game host. Each client can only call the server through its keystrokes

### Inputs and outputs

Inititally, the host will begin the game by calling from the command line including a grid file. From there, the server will run independently of any input from the host. It will not directly take input from each user, but will instead process inputs given to it by the client module.

The server also will not directly output to any user.

For the spectator, it will provide the map file, the position of each player, and the position of each gold after each keystroke. The client module will then print those directly to the spectator.

For players, it will inititally provide the map file (populated with gold) to each client. From there, each player will keep track of its own viewed map, the gold it has collected, and its own position. The server will keep track of the total gold and the position of each player. 

The server will call each client module to print their grids and gold counts constantly or to print any errors. Any printing to stderr or to stdout will be handled by each individual client module.

### Functional decomposition into modules

We define a `game_t` struct to help hold information about the game, specifically about the players, spectator, grid, and gold.

We further expect to use the following functions:
1. *changeSpectator*, which sets a new spectator
2. *play*, which checks if the number of players is valid and assigns players
3. *handleMessage*, which calls *changeSpectator* or *play*, or handles erroneous messages
4. *parseArgs*, which validates arguments
5. *spreadGold*, which spreads gold piles around the grid
6. *handleMovement*, which changes the x-y position of the player
7. *broadcastAll*, which tells each client to update their grids/gold counts


### Pseudo code for logic/algorithmic flow


The server will run as follows:

	execute from a command line per the requirement spec
	parse the command line, validate parameters
	call initializeGame() to set up data structures
	initialize the 'message' module
	print the port number on which we wait
	call message_loop(), to await clients
	call gameOver() to inform all clients the game has ended
	clean up


### Major data structures

The server will implement the serverNeededInfo structure, which keeps track of the current gold, the map, and the `hashtable` of player names to playerInformations (positions, count of gold)

#### changeSpectator
	tell current spectator that they have been replaced
	set spectator to now be the new address
	display grid and gold to new spectator

#### play
	if number of players is less than 26
		get player's name
		assign them a letter
    initialize playerInformation
    input the player into the array of players
    send an OK message to the player
    tell all players to update
  else
    tell that client that there are too many players

#### handleMessage
	if message is PLAY
		call play()
	if message is SPECTATE
		call changeSpectator()
	if message is KEY
    update the player's position based on the key
    call all clients to update their grids

#### parseArgs
	validate number of arguments 
	if seed is valid
		call srand(seed)
	else
		use srand(getpid()) to produce random behavior
	verify that map file is valid

#### spreadGold
	get a random number of gold piles, between 10 and 30
  have a number of gold to be dropped as 250
	while there is more gold to be dropped
		get a random x,y location on the grid
		if the location is one where gold can be dropped
			get a random amount to drop (ensuring that all other piles will have >0 gold)
			drop that amount in this location using grid_setGold


### Major data structures

The server will implement the serverNeededInfo structure, which keeps track of the current gold, the map, and the `hashtable` of player names to playerInformations (positions, count of gold).

The server also holds the master `grid.h` that stores the entire grid with the gold.

We define a `game_t` struct to hold the players, optional spectator, grid, number of players, and amount of remaining gold.


## Grid module

Initially, `grid.h` will load 2 types of grids: one totally blank one for each player and one filled out one for the server and for the spectator. It will send the players the blank grids and the spectator the filled out grid.

The big algorithm for `grid.h` is the vision algorithm, which extends from the player to each wall. As soon as a wall is encountered, we terminate that search and move on to the next wall character. In that way, it operates similarly to a radar.

It also has a merging algorithm that will merge what the player has seen (which has no gold or players) with what the player can currently see (which could include gold and/or players)

### Functional decomposition into modules
We anticipate the use of the following functions:
1. *grid_new*, which initializes a new grid;
2. *grid_load*, which uses a map to create and populate a new `grid_t` object;
3. *grid_delete*, which deletes the grid and frees related memory;
4. *grid_string*, which gets a string representation of the `grid_t` object;
5. *getcharacter*, which gets the character at a certain point;
6. *grid_setGold*, which drops gold at a certain point;
7. *grid_setPlayer*, which drops a player at a certain point.
8. *radar*, which will find what a player can see

### Pseudo code for logic/algorithmic flow

#### Visuality algorithm
    function radar(Player_x, Player_y, grid, blank):
      for Boundary_x from 0 to COLS:
          markVisibilityX(Player_x, Player_y, 0, Boundary_x, grid, blank)
          markVisibilityX(Player_x, Player_y, ROWS, Boundary_x, grid, blank)
      for Boundary_y from 0 to ROWS:
          markVisibilityY(Player_x, Player_y, Boundary_y, 0, grid, blank)
          markVisibilityY(Player_x, Player_y, Boundary_y, COLS, grid, blank)

    function markVisibilityX(Player_x, Player_y, Boundary_y, Boundary_x, grid, blank):
      Ysign = Boundary_y - Player_y
      Xsign = Boundary_x - Player_x
      if Ysign < 0:
          AddtoY = -1
      else:
          AddtoY = 1
      if Ysign == 0:
          if Xsign > 0:
              AddtoX = 1
          else if Xsign < 0:
              AddtoX = -1
          AddtoY = 0
      else:
          AddtoX = (Boundary_x - Player_x) / (Ysign * AddtoY)
      while Player_y != Boundary_y or Player_x != Boundary_x:
          Player_x += AddtoX
          Player_y += AddtoY
          characterfloor = grid.getCharacter(floor(Player_x), Player_y)
          characterceil = grid.getCharacter(ceil(Player_x), Player_y)
          blank.setCharacter(floor(Player_x), Player_y, characterfloor)
          blank.setCharacter(ceil(Player_x), Player_y, characterceil)
          if characterfloor != '.':
              break


### Major data structures
We define a `point_t` struct and a `grid_t` struct. Beyond that, we use the same data structures as the other modules.


