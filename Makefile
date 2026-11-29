CC = gcc
WARN = -Wall -Wextra -Werror
CFLAGS = -std=c11 -O2 $(WARN)

ALG_SRCS = src/basicos/bubble.c
SRCS = src/main.c $(ALG_SRCS)
OBJS = $(SRCS:.c=.o)
TARGET = sort_main

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
