#ifndef MYTERM_H
#define MYTERM_H

#include <termios.h>
#include <unistd.h>

#define IN_OUT_HEIGHT 8

struct InOutLine
{
  int address;
  int input;
  int value;
  int sign;
};

extern struct InOutLine in_out_lines[IN_OUT_HEIGHT];
extern int in_out_current;
extern int currentCell;

enum colors
{
  BLACK = 30,
  RED = 31,
  GREEN = 32,
  YELLOW = 33,
  BLUE = 34,
  MAGENTA = 35,
  CYAN = 36,
  WHITE = 37,
  DEFAULT = 39
};

int mt_clrscr (void);
void mt_gotoXY (int x, int y);
int mt_getscreensize (int *rows, int *cols);
int mt_setfgcolor (enum colors color);
int mt_setbgcolor (enum colors color);
int mt_setdefaultcolor (void);
int mt_setcursorvisible (int value);
int mt_delline (void);
void printCell (int address, enum colors fg, enum colors bg);
int printCommand (int index, int *memory);
void printTerm (int address, int *memory);

#endif
