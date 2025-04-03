#include "../include/mySimpleComputer.h"
#include "../include/myTerm.h"
#include <math.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

void
printFlags (void)
{
  mt_gotoXY (2, 50);
  printf ("Flags: ");
  if (flag_register == 0)
    {
      printf ("None");
    }
  else
    {
      if (flag_register & FLAG_OVERFLOW)
        printf ("O");
      if (flag_register & FLAG_ZERO)
        printf ("Z");
      if (flag_register & FLAG_MEMORY)
        printf ("M");
      if (flag_register & FLAG_INVALID)
        printf ("I");
      if (flag_register & FLAG_TICKS)
        printf ("T");
    }
  printf ("\n");
}

void
printCell (int address, enum colors fg, enum colors bg)
{
  // mt_gotoXY(12, 1);
  if (address < 0 || address >= 256)
    {
      printf ("Invalid address\n");
      return;
    }
  mt_setfgcolor (fg);
  mt_setbgcolor (bg);
  // mt_gotoXY(12 + (address / 16), 14 + (address % 8) * 3);

  printf ("0x%02X\n", address);
  mt_setdefaultcolor ();
}

int
binaryToDecimal (const char *binary)
{
  int decimal = 0;
  int len = 0;
  while (binary[len] != '\0')
    {
      len++;
    }

  for (int i = 0; i < len; ++i)
    {
      if (binary[i] == '1')
        {
          decimal += pow (2, len - 1 - i);
        }
      else if (binary[i] != '0')
        {
          return 0;
        }
    }
  return decimal;
}

void
printBinary (int num, char *bin)
{
  int abs_num = abs (num);

  if (num < 0)
    {
      for (int i = 0; i < 15; ++i)
        {
          bin[i] = ((abs_num >> (14 - i)) & 1) ? '0' : '1';
        }

      int carry = 1;
      for (int i = 14; i >= 0; --i)
        {
          if (bin[i] == '0' && carry == 1)
            {
              bin[i] = '1';
              carry = 0;
            }
          else if (bin[i] == '1' && carry == 1)
            {
              bin[i] = '0';
              carry = 1;
            }
          if (carry == 0)
            break;
        }
    }
  else
    {
      for (int i = 0; i < 15; ++i)
        {
          bin[i] = ((abs_num >> (14 - i)) & 1) ? '1' : '0';
        }
    }

  bin[15] = '\0';
}

void
printDecodedCommand (int value)
{
  mvprintw (26, 20, "                                  ");
  char bin[17];
  int i = 0;
  printBinary (value, bin);
  i = binaryToDecimal (bin);
  mvprintw (26, 2,
            "                                                                 "
            "      ");
  if (value > 0)
    mvprintw (26, 2, "Decimal: %d, Octal: %o, Hex: %X, Bin: %s", value, i, i,
              bin);
  else
    mvprintw (26, 2, "Decimal: %d, Octal: -%o, Hex: -%X, Bin: %s", value, i, i,
              bin);

  refresh ();
}

void
printAccumulator (void)
{
  mt_gotoXY (1, 50);
  printf ("Accumulator: %d", accumulator);
}

void
printCounters (void)
{
  mt_gotoXY (3, 50);
  printf ("Counter: %d", instruction_counter);
}
