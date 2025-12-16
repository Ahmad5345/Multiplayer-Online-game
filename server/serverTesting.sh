#!/bin/bash
#
# serverTesting.sh - Test for client module

gcc -o server server.c ../game/grid.c ../player/playerinformation.c ../support/message.c ../support/log.c -I../support -L../support -lm -lncurses -I. -I../player -L../player -I../libcs50 -L../libcs50 -lcs50-given -I../game -L../game

# Not enough args
echo "Test 1: Not enough args"
./server

# Invalid map
echo -e "\n"
echo "Test 2: Invalid Map"
./server ../maps/invalid.txt

# Invalid seed
echo -e "\n"
echo "Test 3: Invalid Seed"
./server ../maps/main.txt -1

# Too many args
echo -e "\n"
echo "Test 4: Too many args"
./server ../maps/main.txt 23 123

# Valid map
echo -e "\n"
echo "Test 5: Valid map and seed"
./server ../maps/main.txt 23
