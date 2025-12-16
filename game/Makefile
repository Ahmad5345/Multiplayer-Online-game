CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I../libcs50
LDFLAGS = -L../libcs50 -lcs50-given -lmessaging -lcs50 -lm

LIB_SRCS = grid.c
LIB_OBJS = $(LIB_SRCS:.c=.o)
LIBRARY = libgrid.a

.PHONY: all clean

all: $(LIBRARY)

$(LIBRARY): $(LIB_OBJS)
	ar rcs $@ $(LIB_OBJS)

%.o: %.c %.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(LIB_OBJS) $(LIBRARY)

