#include "../include/myBigChars.h"
#include "../include/mySimpleComputer.h"
#include "../include/myTerm.h"
#include "../include/myUI.h"
#include <fcntl.h>
#include <locale.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define CURRENT_CELL 6
#define FONT_SIZE 16
char charset[] = "0123456789ABCDEF+";

int
handleKeyPress (int ch)
{
  switch (ch)
    {
    case 't':
      currentCell = (currentCell + 1) % 128;
      ui_update ();
      break;
    case 'q':
      return -1;
    default:
      break;
    }
  return 0;
}

int
main ()
{
  setlocale (LC_ALL, "ru_RU.utf8");
  int rows, cols;

  if (!isatty (STDOUT_FILENO))
    {
      fprintf (stderr, "Error: Output is not a terminal.\n");
      return 1;
    }

  if (mt_getscreensize (&rows, &cols) == -1)
    {
      fprintf (stderr, "Error: Unable to get terminal size.\n");
      return 1;
    }

  if (rows < 25 || cols < 80)
    {
      fprintf (stderr, "Error: Terminal size is too small.\n");
      return 1;
    }

  initscr ();
  cbreak ();
  noecho ();
  sc_regInit ();
  sc_accumulatorInit ();
  sc_icounterInit ();
  keypad (stdscr, TRUE);

  if (has_colors ())
    {
      start_color ();
      init_pair (1, COLOR_GREEN, COLOR_BLACK);
      init_pair (2, COLOR_WHITE, COLOR_BLACK);
    }

  sc_accumulatorSet (13);
  sc_icounterSet (13);

  ui_initial ();

  for (int i = 0; i < MAX_MEMORY; i++)
    {
      sc_memorySet (i, (rand () % (16383 - (-16384) + 1)) + (-16384));
      if (i == CURRENT_CELL)
        {
          continue;
        }
    }

  sc_memorySet (0, -2);
  sc_memorySet (1, -16384);
  sc_memorySet (2, 16383);

  keypad (stdscr, TRUE);
  curs_set (0);
  ui_update ();

  while (1)
    {
      int ch = getch ();
      if (handleKeyPress (ch) == -1)
        {
          break;
        }
    }

  endwin ();
  return 0;
}
