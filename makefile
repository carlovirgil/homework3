CC = gcc
CFLAGS = -Wall -I./include
LDFLAGS = -lncurses -lm

SRC = src/algorithms.c src/metrics.c src/report.c src/gui_ncurses.c
OBJ = $(SRC:.c=.o)
EXEC = scheduler_sim

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o $(EXEC) report.md