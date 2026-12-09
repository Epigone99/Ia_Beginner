CC = gcc
CFLAGS = -Wall -Wextra -Werror -O2 -g
LDFLAGS = -lm

SRCS = main.c matrix.c nn.c
OBJS = $(SRCS:.c=.o)
TARGET = nn

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c matrix.h nn.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

re: clean all

.PHONY: all clean re
