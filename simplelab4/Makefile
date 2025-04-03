CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude

MYSIMPLE_DIR = ./mySimpleComputer
MYTERM_DIR = ./myTerm
MYBIG_CHARS_DIR = ./myBigChars
CONSOLE_DIR = ./console
MYUI_DIR = ./myUI

MYSIMPLE_LIB = $(MYSIMPLE_DIR)/mySimpleComputer.a
MYTERM_LIB = $(MYTERM_DIR)/myTerm.a
MYBIG_CHARS_LIB = $(MYBIG_CHARS_DIR)/myBigChars.a
MYUI_LIB = $(MYUI_DIR)/myUI.a

CONSOLE_SRC = $(wildcard $(CONSOLE_DIR)/*.c)
CONSOLE_OBJ = $(CONSOLE_SRC:.c=.o)

EXEC = font.exe

all: $(MYUI_LIB) $(MYSIMPLE_LIB) $(MYBIG_CHARS_LIB) $(MYTERM_LIB) $(EXEC)

$(MYSIMPLE_LIB):
	$(MAKE) -C $(MYSIMPLE_DIR)

$(MYTERM_LIB):
	$(MAKE) -C $(MYTERM_DIR)

$(MYBIG_CHARS_LIB):
	$(MAKE) -C $(MYBIG_CHARS_DIR)

$(MYUI_LIB):
	$(MAKE) -C $(MYUI_DIR)

$(EXEC): $(CONSOLE_OBJ) $(MYUI_LIB) $(MYSIMPLE_LIB) $(MYBIG_CHARS_LIB) $(MYTERM_LIB)
	$(CC) $(CFLAGS) -o $@ $(CONSOLE_OBJ) $(MYUI_LIB) $(MYSIMPLE_LIB) $(MYBIG_CHARS_LIB) $(MYTERM_LIB) -lncurses -lm

$(CONSOLE_DIR)/%.o: $(CONSOLE_DIR)/%.c
	$(CC) $(CFLAGS) -I$(MYSIMPLE_DIR) -I$(MYTERM_DIR) -I$(MYBIG_CHARS_DIR) -I$(MYUI_DIR) -c $< -o $@

run:
	./$(EXEC)

clean:
	$(MAKE) -C $(MYSIMPLE_DIR) clean
	$(MAKE) -C $(MYTERM_DIR) clean
	$(MAKE) -C $(MYBIG_CHARS_DIR) clean
	$(MAKE) -C $(MYUI_DIR) clean
	rm -f $(CONSOLE_OBJ) $(EXEC)

.PHONY: all clean run
