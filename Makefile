CC=gcc
CFLAGS=-Wall -Wextra -std=c11 -g
OBJS=main.o regex_tree.o parser.o afn.o afd.o minigrep.o
BIN=thompson

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) -o $(BIN) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(BIN) *.dot

.PHONY: all clean
