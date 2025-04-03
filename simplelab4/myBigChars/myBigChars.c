#include "../include/myBigChars.h"
#include "../include/mySimpleComputer.h"
#include <ncurses.h>
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>
unsigned int bc[][2] = {
  { 0xE7E7FFFF, 0xFFFFE7E7 }, { 0x1CDC7C3C, 0xFFFF1C1C },
  { 0xFF07FFFF, 0xFFFFE0FF }, { 0xFF07FFFF, 0xFFFF07FF },
  { 0xFFE7E7E7, 0x070707FF }, { 0xFFE0FFFF, 0xFFFF07FF },
  { 0xFFE0FFFF, 0xFFFFE7FF }, { 0x1C0EFFFE, 0x3838FE38 },
  { 0x7EE7FF7E, 0x7EFFE77E }, { 0xFFE7FFFF, 0xFFFF07FF },
  { 0xFFE7FF7E, 0xE7E7E7FF }, { 0xFEE7FFFE, 0xFEFFE7FE },
  { 0xE0E7FF7E, 0x7EFFE7E0 }, { 0xE7E7FFF8, 0xF8FFE7E7 },
  { 0xFFE0FFFF, 0xFFFFE0FF }, { 0xFFE0FFFF, 0xE0E0E0FF },
  { 0x7E180000, 0x00000018 }, { 0x7E000000, 0x00000000 },
};

int
bc_printA (char ch)
{
  printf ("\033(0%c\033(B", ch);
  return 0;
}

int
bc_box (int x, int y, int width, int height)
{
  mvaddch (y, x, ACS_ULCORNER);
  mvaddch (y, x + width - 1, ACS_URCORNER);
  mvaddch (y + height - 1, x, ACS_LLCORNER);
  mvaddch (y + height - 1, x + width - 1, ACS_LRCORNER);

  for (int i = 1; i < width - 1; ++i)
    {
      mvaddch (y, x + i, ACS_HLINE);
      mvaddch (y + height - 1, x + i, ACS_HLINE);
    }

  for (int i = 1; i < height - 1; ++i)
    {
      mvaddch (y + i, x, ACS_VLINE);
      mvaddch (y + i, x + width - 1, ACS_VLINE);
    }
  return 0;
}

int
bc_printBigChar (unsigned int *big, int x, int y, int colorFG)
{
  (void)colorFG;
  for (int i = 0; i < 8; ++i)
    {
      for (int j = 0; j < 8; ++j)
        {
          int value;
          if (bc_getBigCharPos (big, i, j, &value))
            {
              return -1;
            }

          if (value)
            {
              mvaddch (y + i, x + j, ACS_CKBOARD);
            }
          else
            {
              mvprintw (y + i, x + j, " ");
            }
        }
    }
  refresh ();

  return 0;
}

int
bc_setBigCharPos (unsigned int *big, int x, int y, int value)
{
  if (x < 0 || x > 7 || y < 0 || y > 7)
    return -1;

  int block = y / 4;
  int bitPos = 8 * (y % 4) + (7 - x);

  if (value)
    big[block] |= (1 << bitPos);
  else
    big[block] &= ~(1 << bitPos);

  return 0;
}

int
bc_getBigCharPos (unsigned int *big, int x, int y, int *value)
{
  if (x < 0 || x > 7 || y < 0 || y > 7)
    return -1;

  int block = x / 4;
  int bitPos = 8 * (x % 4) + (7 - y);

  *value = (big[block] & (1 << bitPos)) ? 1 : 0;
  return 0;
}

int
bc_bigCharWrite (int fd, const unsigned int *big, int count)
{
  return (write (fd, big, count * 2 * sizeof (unsigned int)) == -1) ? -1 : 0;
}

int
bc_bigCharRead (int fd, unsigned int *big, int need_count, int *count)
{
  *count = 0;
  for (int i = 0; i < need_count * 2; ++i)
    {
      if (read (fd, &big[i], sizeof (unsigned int)) == -1)
        return -1;
      if (!((i + 1) % 2))
        (*count)++;
    }
  return 0;
}
