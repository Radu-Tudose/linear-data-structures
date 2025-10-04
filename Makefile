THEME = tema1

CC = gcc
CFLAGS = -Wall -Wextra -std=c99

SRC = main.c functii.c
OBJ = $(SRC:.c=.o)

build: $(OBJ)
	$(CC) $(CFLAGS) -o $(THEME) $(OBJ)

run: build
	./$(THEME)

clean:
	rm -f $(THEME) *.o