CC=gcc
CFLAGS=-I../support -I../player -I../libcs50 -I../game -Wall
LDFLAGS=-L../support -L../player -L../libcs50 -L../game
LIBS=-lm -lncurses -lcs50-given -lmessaging -lcs50-given

server: server.o ../game/grid.o ../player/playerinformation.o ../support/message.o ../support/log.o
	$(CC) $(LDFLAGS) $^ -o $@ $(LIBS)

server.o: server.c
	$(CC) $(CFLAGS) -c $< -o $@

../game/grid.o: ../game/grid.c ../game/grid.h
	$(CC) $(CFLAGS) -c $< -o $@

../player/playerinformation.o: ../player/playerinformation.c ../player/playerinformation.h
	$(CC) $(CFLAGS) -c $< -o $@

../support/message.o: ../support/message.c ../support/message.h
	$(CC) $(CFLAGS) -c $< -o $@

../support/log.o: ../support/log.c ../support/log.h
	$(CC) $(CFLAGS) -c $< -o $@

test: serverTesting.sh
	bash -v serverTesting.sh

clean:
	rm -f server server.o ../game/grid.o ../player/playerinformation.o ../support/message.o ../support/log.o

