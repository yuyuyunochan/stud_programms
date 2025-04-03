#include "../include/myTerm.h"
#include "../include/mySimpleComputer.h"
#include <ncurses.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

struct InOutLine in_out_lines[IN_OUT_HEIGHT];
int in_out_current = -1;
int currentCell = 0;

int
mt_clrscr (void)
{
  return write (STDOUT_FILENO, "\033[H\033[2J", 7) == 7 ? 0 : -1;
}

void
mt_gotoXY (int x, int y)
{
  move (y, x);
  refresh ();
}

int
mt_getscreensize (int *rows, int *cols)
{
  struct winsize ws;
  if (ioctl (STDOUT_FILENO, TIOCGWINSZ, &ws) == -1)
    {
      return -1;
    }
  *rows = ws.ws_row;
  *cols = ws.ws_col;
  return 0;
}

int
mt_setfgcolor (enum colors color)
{
  char buffer[10];
  int len = snprintf (buffer, sizeof (buffer), "\033[%dm", color);
  int bytes_written = write (STDOUT_FILENO, buffer, len);

  return bytes_written == len ? 0 : -1;
}

int
mt_setbgcolor (enum colors color)
{
  char buffer[10];
  int bg_color = color + 10;
  if (bg_color < 40 || bg_color > 47)
    return -1;

  int len = snprintf (buffer, sizeof (buffer), "\033[%dm", bg_color);
  return write (STDOUT_FILENO, buffer, len) == len ? 0 : -1;
}

int
mt_setdefaultcolor (void)
{
  return write (STDOUT_FILENO, "\033[0m", 4) == 4 ? 0 : -1;
}

int
mt_setcursorvisible (int value)
{
  return write (STDOUT_FILENO, value ? "\033[?25h" : "\033[?25l", 6) == 6 ? 0
                                                                          : -1;
}

int
mt_delline (void)
{
  return write (STDOUT_FILENO, "\033[2K", 4) == 4 ? 0 : -1;
}

int
printCommand (int index, int *memory)
{
  if (index < 0 || index > 128)
    return -1;
  return memory[index];
}

void
printTerm (int startAddress, int *memory)
{
  int row_start = 30;
  int col_start = 83;
  for (int i = 0; i < IN_OUT_HEIGHT; ++i)
    {
      move (row_start + i, col_start);
      clrtoeol ();
    }

  for (int i = 0; i < IN_OUT_HEIGHT; ++i)
    {
      int address = startAddress + i;
      if (address >= 0 && address < 128)
        {
          int value = memory[address];
          char sign = ((value >> 14) & 1) ? '-' : '+';

          mt_gotoXY (col_start, row_start + i);
          printw ("%02d > %c%04X", address, sign, value & 0x7FFF);
        }
    }

  refresh ();
}
