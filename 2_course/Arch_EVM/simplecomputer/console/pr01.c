#include "../include/mySimpleComputer.h"
#include <stdio.h>

int
main ()
{
  sc_memoryInit ();
  sc_accumulatorInit ();
  sc_icounterInit ();
  sc_regInit ();
  sc_memorySet (0, 10);
  sc_memorySet (1, 20);

  for (int i = 0; i < 128; ++i)
    {
      int value;
      sc_memoryGet (i, &value);
      printf ("Memory[%d] = %d ", i, value);
      if ((i + 1) % 10 == 0 || i == 127)
        printf ("\n");
    }

  int status = sc_memorySet (-1, 30);
  printf ("Status of setting invalid address: %d\n", status);

  sc_regSet (SC_REG_FLAG_A, 1);
  sc_regSet (SC_REG_FLAG_B, 1);

  int flagValue;
  sc_regGet (SC_REG_FLAG_A, &flagValue);
  printf ("Flag A: %d\n", flagValue);

  status = sc_regSet (99, 1);
  printf ("Status of setting invalid flag: %d\n", status);

  sc_accumulatorSet (42);
  int accumulatorValue;
  sc_accumulatorGet (&accumulatorValue);
  printf ("Accumulator: %d\n", accumulatorValue);

  status = sc_accumulatorSet (-1);
  printf ("Status of setting invalid accumulator value: %d\n", status);

  sc_icounterSet (100);
  int icounterValue;
  sc_icounterGet (&icounterValue);
  printf ("Instruction Counter: %d\n", icounterValue);

  status = sc_icounterSet (-1);
  printf ("Status of setting invalid instruction counter value: %d\n", status);

  int decodedSign, decodedCommand, decodedOperand;
  sc_commandDecode (sc_memoryGet (0, NULL), &decodedSign, &decodedCommand,
                    &decodedOperand);
  printf ("Decoded Command: Sign=%d, Command=%d, Operand=%d\n", decodedSign,
          decodedCommand, decodedOperand);

  int encodedValue;
  sc_commandEncode (1, 2, 3, &encodedValue);
  printf ("Encoded Command: %d %o %x\n", encodedValue, encodedValue,
          encodedValue);

  return 0;
}
