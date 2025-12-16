#README for the game folder in the nuggets game for CS50
##Team: Bytebusters

The game folder houses the `grid.c` file, which houses the grids that the server is keeping track of for each client and for itself. It houses the visuality algorithm as well, which goes out like a radar until it reaches a wall, then adds that into that player's grid.

Each player's grid stores 0s and 1s as not seen versus seen (respectively) then they reference the master grid from the server to properly print out the grid to the client `ncurses` interface
