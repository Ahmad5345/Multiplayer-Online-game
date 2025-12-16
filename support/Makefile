CC = gcc
CFLAGS = -Wall -Werror
LDFLAGS = -shared

# Source files
SRCS = log.c message.c
# Object files
OBJS = $(SRCS:.c=.o)
# Library name
LIBRARY = libmessaging.a

all: $(LIBRARY)

$(LIBRARY): $(OBJS)
			ar rcs $@ $^

%.o: %.c
			$(CC) $(CFLAGS) -c $< -o $@

clean:
			rm -f $(OBJS) $(LIBRARY)

