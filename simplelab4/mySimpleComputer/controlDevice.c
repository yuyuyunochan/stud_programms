#include "../include/mySimpleComputer.h"
#include <stdio.h>

int
sc_commandEncode (int sign, int command, int operand, int *value)
{
  if (sign < 0 || sign > 1 || command < 0 || command > MAX_COMMAND
      || operand < 0 || operand > MAX_OPERAND)
    {
      return -1;
    }
  *value = (sign << 15) | (command << 10) | operand;
  return 0;
}

int
sc_commandDecode (int value, int *sign, int *command, int *operand)
{
  if (sign == NULL || command == NULL || operand == NULL)
    {
      return -1;
    }
  *sign = (value >> 15) & 1;
  *command = (value >> 10) & MAX_COMMAND;
  *operand = value & MAX_OPERAND;
  return 0;
}

int
sc_commandValidate (int command)
{
  return (command >= 0 && command <= MAX_COMMAND) ? 0 : -1;
}
