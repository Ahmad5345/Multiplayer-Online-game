# CS50 Nuggets
## README for Server
### Bytebusters, 24W

## Introduction
Server handles input from each client and broadcasts messages back to them to update their displays.

## Messages Server Sends
Server first creates the grid and populates it with a randomized `spreadGold` function, as well as spawning players. When the game first starts, the server sends back an `OK` message to each client with the player's ID (letters A through Z), a `GRID` message containing a representation of the whole grid, and a `GOLD` message with information about gold collected / remaining / total.

Throughout the game, the server will send a `DISPLAY` with the grid to be printed, as well as `ERROR` messages. It also sends `QUIT` messages with the game over message, or a "thanks for playing" message if the client finishes early using the letter Q.

## Handling User Input
Server updates display in response to user keyboard input, moving the character across the screen and broadcasting a new display to each client. It will quit when Q is pressed. It sends error if invalid keys are pressed. 

