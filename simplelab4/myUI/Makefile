CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude
LDFLAGS = -lncursesw

SRC = $(wildcard *.c)
OBJ = $(SRC:.c=.o)
LIB = myUI.a

all: $(LIB)

$(LIB): $(OBJ)
	ar rcs $@ $(OBJ) 

$(EXECUTABLE): $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(LIB)

.PHONY: all clean
