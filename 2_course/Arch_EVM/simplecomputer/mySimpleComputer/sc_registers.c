#include "../include/mySimpleComputer.h"
#include <stdlib.h>

int
sc_regInit (void)
{
  Register = 0;
  return 0;
}

int
sc_regSet (int register_num, int value)
{
  if (register_num != SC_REG_FLAG_A && register_num != SC_REG_FLAG_B)
    {
      return -1;
    }
  if (register_num == SC_REG_FLAG_A)
    {
      Register |= (value & 1);
    }
  else if (register_num == SC_REG_FLAG_B)
    {
      Register |= ((value & 1) << 1);
    }
  return 0;
}

int
sc_regGet (int register_num, int *value)
{
  if ((register_num != SC_REG_FLAG_A && register_num != SC_REG_FLAG_B)
      || value == NULL)
    {
      return -1;
    }
  if (register_num == SC_REG_FLAG_A)
    {
      *value = Register & 1;
    }
  else if (register_num == SC_REG_FLAG_B)
    {
      *value = (Register >> 1) & 1;
    }
  return 0;
}

int
sc_accumulatorInit (void)
{
  Accumulator = 0;
  return 0;
}

int
sc_accumulatorSet (int value)
{
  if (value < 0)
    {
      return -1;
    }
  Accumulator = value;
  return 0;
}

int
sc_accumulatorGet (int *value)
{
  if (value == NULL)
    {
      return -1;
    }
  *value = Accumulator;
  return 0;
}

int
sc_icounterInit (void)
{
  Command_counter = 0;
  return 0;
}

int
sc_icounterSet (int value)
{
  if (value < 0)
    {
      return -1;
    }
  Command_counter = value;
  return 0;
}

int
sc_icounterGet (int *value)
{
  if (value == NULL)
    {
      return -1;
    }
  *value = Command_counter;
  return 0;
}
