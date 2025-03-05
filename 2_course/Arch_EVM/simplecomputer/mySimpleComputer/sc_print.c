#include "../include/mySimpleComputer.h"
#include <stdio.h>

void
printCell (int address)
{
  int value;
  sc_memoryGet (address, &value);
  printf ("Address %d: Value %d\n", address, value);
}

void
printFlags (void)
{
  int flagA, flagB;
  sc_regGet (SC_REG_FLAG_A, &flagA);
  sc_regGet (SC_REG_FLAG_B, &flagB);
  printf ("Flags: A=%d, B=%d\n", flagA, flagB);
}

void
printDecodedCommand (int value)
{
  int sign, command, operand;
  sc_commandDecode (value, &sign, &command, &operand);
  printf ("Decoded Command: Sign=%d, Command=%d, Operand=%d\n", sign, command,
          operand);
}

void
printAccumulator (void)
{
  int value;
  sc_accumulatorGet (&value);
  printf ("Accumulator: %d\n", value);
}

void
printCounters (void)
{
  int value;
  sc_icounterGet (&value);
  printf ("Instruction Counter: %d\n", value);
}