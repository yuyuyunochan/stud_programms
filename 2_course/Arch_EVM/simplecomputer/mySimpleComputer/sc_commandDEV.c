#include "../include/mySimpleComputer.h"

int
sc_commandEncode (int sign, int command, int operand, int *value)
{
  if (sign < 0 || sign > 1 || command < 0 || command > 15 || operand < 0
      || operand > 255)
    {
      return -1;
    }
  *value = (sign << 15) | (command << 11) | operand;
  return 0;
}

int
sc_commandDecode (int value, int *sign, int *command, int *operand)
{
  if (value < 0 || value > 65535)
    {
      return -1;
    }
  *sign = (value >> 15) & 1;
  *command = (value >> 11) & 15;
  *operand = value & 1023;
  return 0;
}

int
sc_commandValidate (int command)
{
  if (command < 0 || command > 15)
    {
      return -1;
    }
  return 0;
}
