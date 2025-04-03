#define NCURSES_WIDECHAR_CODE
#include "../include/myUI.h"
#include "../include/myBigChars.h"
#include "../include/mySimpleComputer.h"
#include "../include/myTerm.h"
#include <locale.h>
#include <ncurses.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <wchar.h>
#include <wctype.h>

int instructionCounter;
int cacheProcessor[10];

int
drawingBoxes ()
{
  if (bc_box (1, 1, 78, 22))
    return -1;
  if (bc_box (79, 1, 28, 3))
    return -1;
  if (bc_box (79, 4, 28, 3))
    return -1;
  if (bc_box (107, 4, 29, 3))
    return -1;
  if (bc_box (107, 1, 29, 3))
    return -1;
  if (bc_box (79, 7, 57, 22))
    return -1;
  if (bc_box (101, 29, 35, 12))
    return -1;
  if (bc_box (79, 29, 22, 12))
    return -1;
  if (bc_box (1, 24, 78, 5))
    return -1;
  if (bc_box (1, 29, 78, 12))
    return -1;
  return 0;
}

int
drawingTexts ()
{
  init_pair (1, COLOR_RED, COLOR_BLACK);
  init_pair (2, COLOR_GREEN, COLOR_WHITE);
  init_pair (3, COLOR_RED, COLOR_WHITE);
  attron (COLOR_PAIR (1));
  mvprintw (1, 36, " RAM ");
  mvprintw (1, 85, " Accumulator ");
  mvprintw (4, 82, " Instruction Counter ");
  mvprintw (4, 114, " Command ");
  mvprintw (1, 110, " Flags Register ");
  attroff (COLOR_PAIR (1));

  attron (COLOR_PAIR (3));
  mvprintw (7, 95, " Enlarged Symbol (increased) ");
  mvprintw (24, 27, " Editable Cell (format) ");
  attroff (COLOR_PAIR (3));

  attron (COLOR_PAIR (2));
  mvprintw (29, 112, " keyboard ");
  mvprintw (29, 86, " IN-OUT ");
  mvprintw (29, 32, " Processor Cache ");
  attroff (COLOR_PAIR (2));

  char *hotK[] = { "t  - Step", "q  - Exit" };

  for (int i = 0; i < (int)(sizeof (hotK) / sizeof (*hotK)); ++i)
    {
      mvprintw (31 + i, 106, "%s", hotK[i]);
    }

  refresh ();
  return 0;
}

static int prevCell = -1;

int
drawingMemoryCell (int index, bool highlight)
{
  int row = 2 + (index / 12);
  int col = 3 + (6 * (index % 12));
  int tmp = memory[index];

  if (highlight)
    attron (A_REVERSE);

  char bin[17];
  int i = 0;
  printBinary (tmp, bin);
  i = binaryToDecimal (bin);
  if ((tmp >> 14) & 1)
    {
      mvprintw (row, col, "      ");
      mvprintw (row, col, "-%04X", i);
    }
  else
    {
      mvprintw (row, col, "      ");
      mvprintw (row, col, "+%04X", i);
    }

  if (highlight)
    attroff (A_REVERSE);

  return 0;
}

int
drawingMemoryFull ()
{
  for (int i = 0; i < 240; ++i)
    {
      drawingMemoryCell (i, i == currentCell);
    }
  refresh ();
  return 0;
}

int
drawingMemoryUpdate ()
{
  if (prevCell != -1)
    {
      drawingMemoryCell (prevCell, false);
    }

  drawingMemoryCell (currentCell, true);

  prevCell = currentCell;
  refresh ();
  return 0;
}

int
drawingEditableCell (int address)
{
  int value = memory[address];

  printDecodedCommand (value);

  refresh ();
  return 0;
}

int
drawingFlags ()
{
  char tmp[] = { 'O', 'Z', 'M', 'I', 'T' };
  for (int i = 0; i < 5; ++i)
    {
      int value;
      if (sc_regGet (i, &value))
        return -1;

      if (value)
        {
          mvprintw (2, 115 + (i * 2), "%c", tmp[i]);
        }
      else
        {
          mvprintw (2, 115 + (i * 2), "_");
        }
    }
  return 0;
}
void
clearInOutBlock ()
{
  int row_start = 30;
  int col_start = 83;

  for (int i = 0; i < IN_OUT_HEIGHT; ++i)
    {
      move (row_start + i, col_start);
      clrtoeol ();
    }
}
int
drawingInOut ()
{
  clearInOutBlock ();
  printTerm (0, memory);

  return 0;
}

int
drawingBigChars ()
{
  int tmp = memory[currentCell];
  char bin[17];
  printBinary (tmp, bin);
  tmp = binaryToDecimal (bin);

  if (!((tmp >> 14) & 1))
    bc_printBigChar (bc[16], 80, 12, GREEN);
  else
    {
      bc_printBigChar (bc[17], 80, 12, GREEN);
    }

  for (int i = 0; i < 4; ++i)
    {
      int ch = (tmp & (0b1111 << (4 * (3 - i)))) >> (4 * (3 - i));
      bc_printBigChar (bc[ch], 80 + 8 * (i + 1) + 2 * (i + 1), 12, GREEN);
    }
  if (currentCell > 127)
    {
      currentCell = 0;
    }
  mvprintw (24, 88, "                                        ");
  mvprintw (24, 88, "Number Editable Cell: %d", currentCell);

  refresh ();
  return 0;
}

int
ui_initial ()
{
  mt_clrscr ();
  if (drawingBoxes ())
    return -1;
  if (drawingTexts ())
    return -1;
  refresh ();
  return 0;
}

int
ui_update ()
{
  if (currentCell > 239)
    {
      currentCell = 0;
    }

  sc_regSet (FLAG_MEMORY, 1);
  sc_regSet (FLAG_INVALID, 1);

  if (drawingMemoryFull ())
    return -1;
  if (drawingFlags ())
    return -1;
  if (drawingBigChars ())
    return -1;
  if (drawingEditableCell (currentCell))
    return -1;
  if (drawingInOut ())
    return -1;

  sc_accumulatorSet (0);
  sc_icounterSet (0);
  mvprintw (2, 85, "sc: +%04d  hex: 0000", accumulator);
  mvprintw (5, 85, "T:%02d   IC: +000E", instruction_counter);
  mvprintw (5, 115, "+00 : 00");
  refresh ();
  return 0;
}
