CC = gcc
CFLAGS = -I../support -I../libcs50 -Wall
LDFLAGS = -L../support -lm -lncurses -L../libcs50 -lcs50-given -lmessaging

client: client.o ../support/message.o ../support/log.o
			$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

client.o: client.c ../support/message.h ../support/log.h
			$(CC) $(CFLAGS) -c $< -o $@

../support/message.o: ../support/message.c ../support/message.h
			$(CC) $(CFLAGS) -c $< -o $@

../support/log.o: ../support/log.c ../support/log.h
			$(CC) $(CFLAGS) -c $< -o $@

clean:
			rm -f client client.o ../support/message.o ../support/log.o

