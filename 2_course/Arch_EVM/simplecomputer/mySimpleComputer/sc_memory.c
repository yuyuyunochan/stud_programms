#include "../include/mySimpleComputer.h"
#include <stdio.h>
#include <stdlib.h>

int RAM[128];
int Accumulator;
int Command_counter;
int Register;

int
sc_memoryInit (void)
{
  for (int i = 0; i < 128; ++i)
    {
      RAM[i] = 0;
    }
  return 0;
}

int
sc_memorySet (int address, int value)
{
  if (address < 0 || address >= 128)
    {
      return -1;
    }
  RAM[address] = value;
  return 0;
}

int
sc_memoryGet (int address, int *value)
{
  if (address < 0 || address >= 128 || value == NULL)
    {
      return -1;
    }
  *value = RAM[address];
  return 0;
}

int
sc_memorySave (char *filename)
{
  if (filename == NULL)
    {
      return -1;
    }
  FILE *file = fopen (filename, "wb");
  if (file == NULL)
    {
      return -1;
    }
  fwrite (RAM, sizeof (int), 128, file);
  fclose (file);
  return 0;
}

int
sc_memoryLoad (char *filename)
{
  if (filename == NULL)
    {
      return -1;
    }
  FILE *file = fopen (filename, "rb");
  if (file == NULL)
    {
      return -1;
    }
  fread (RAM, sizeof (int), 128, file);
  fclose (file);
  return 0;
}
