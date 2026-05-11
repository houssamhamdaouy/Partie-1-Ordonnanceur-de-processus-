CC = gcc
CFLAGS = -Wall -Wextra
SRC = main.c policies/fifo.c policies/sjf.c policies/round_robin.c
EXEC = scheduler

all: $(EXEC)

$(EXEC): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(EXEC)

clean:
	rm -f $(EXEC)