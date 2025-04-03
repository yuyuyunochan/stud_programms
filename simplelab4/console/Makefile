CC = gcc
CFLAGS = -Wall -Wextra -std=c11
LDFLAGS =-lOtherLibrary -lncursesw

SRC_DIR = .
INCLUDE_DIRS = -I../mySimpleComputer -I../myTerm -I../myBigChars -I../myUI
LIB_DIRS = -L../myUI -L../mySimpleComputer -L../myBigChars -L../myTerm

SRC_FILE = $(SRC_DIR)/font.c
OBJ_FILE = $(SRC_FILE:.c=.o)

LIBS = -lmyUI -lmySimpleComputer -lmyBigChars -lmyTerm -lncurses

EXEC = font.exe

.PHONY: all clean

all: $(EXEC)

$(EXEC): $(OBJ_FILE)
	$(CC) $(CFLAGS) -o $@ $^ $(LIB_DIRS) $(LIBS) $(LDFLAGS)

$(OBJ_FILE): $(SRC_FILE)
	$(CC) $(CFLAGS) $(INCLUDE_DIRS) -c $< -o $@

clean:
	rm -f $(EXEC) $(OBJ_FILE)
