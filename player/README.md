#README.md for the client module for the nuggets game in CS50
##Team: Bytebusters

##Overview
The client module mainly handles messages input from the server module. Because the server handles keeping track of most of the information for each player, the client only keeps track of a few variables.

Specifically, it keeps track of the size of the grid, the character of itself (stored as ASCII), and whether it is a spectator or a player (stored as 0 for a player and 1 for a spectator).

The client is initialized through a call to the main, which then calls parseArgs to ensure that the client properly input all of those arguments. From there, it initializes itself and ncurses to the server. Finally, it waits for either a message from the person handling the computer or a message from the server.

No matter what the key stroke is, the client sends that directly to the server.

When the server sends Grid, it then sends the number of rows and columns in the grid, which the client then stores.

The server's Ok message sends the player's character name, which the client also stores in order to replace that with an `@` symbol while the player is playing. Ok also will run the initializing algorithm for ncurses.

When the server sends Gold, it then sends the amount just collected, the total the player has, and the remaining amount left. We store those using sscanf, but do not store those in a global variable, instead simply printing them out to the ncurses. If the client is a spectator, it will only print out the remaining amount left.

The Display message is the grid, which the client will print directly to the ncurses interface. Both the player and the spectator will get this message, and handle it exactly the same way. The display function also ensures that the window is the correct size. If it is not, the game's window will not update until the client resizes their window.

The Error message will print at the bottom of the screen but the player can continue to play afterwards.

The Quit message quits for both the spectator and the player. If it is the end of the game, both of them will also receive the leaderboard standings.

`handleInput` utilizes the `ncurses` library to get the character typed without requiring the client to press `Enter` each time.It will automatically send those characters to the server, no matter what the character typed is.

`handleMessage` simply calls the functions for each message from the server.
