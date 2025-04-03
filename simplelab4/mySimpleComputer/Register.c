#include "../include/mySimpleComputer.h"
#include <stdio.h>
#include <stdlib.h>

int memory[MAX_MEMORY] = { 0 };
int memory2[256] = { 0 };
int accumulator = 0;
int instruction_counter = 0;
int flag_register = 0;

int
sc_regInit (void)
{
  flag_register = 0;
  return 0;
}

int
sc_regSet (int reg, int value)
{
  if ((reg & ~ALLOWED_FLAGS) != 0)
    {
      return -1;
    }
  if (value != 0 && value != 1)
    {
      return -1;
    }
  if (value)
    {
      flag_register |= reg;
    }
  else
    {
      flag_register &= ~reg;
    }
  return 0;
}

int
sc_regGet (int reg, int *value)
{
  if (!value
      || (reg
          & ~(FLAG_OVERFLOW | FLAG_ZERO | FLAG_MEMORY | FLAG_INVALID
              | FLAG_TICKS)))
    {
      return -1;
    }
  *value = (flag_register & reg) ? 1 : 0;
  return 0;
}

int
sc_accumulatorInit (void)
{
  accumulator = 0;
  return 0;
}

int
sc_accumulatorSet (int value)
{
  if (value < 0 || value > 0x7FFF)
    {
      return -1;
    }
  accumulator = value;
  return 0;
}

int
sc_accumulatorGet (int *value)
{
  if (!value)
    {
      return -1;
    }
  *value = accumulator;
  return 0;
}

int
sc_icounterInit (void)
{
  instruction_counter = 0;
  return 0;
}

int
sc_icounterSet (int value)
{
  if (value < 0)
    {
      return -1;
    }
  instruction_counter = value;
  return 0;
}

int
sc_icounterGet (int *value)
{
  if (!value)
    {
      return -1;
    }
  *value = instruction_counter;
  return 0;
}
