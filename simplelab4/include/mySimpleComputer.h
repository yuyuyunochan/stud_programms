#ifndef MYSIMPLECOMPUTER_H
#define MYSIMPLECOMPUTER_H

#define MAX_COMMAND 15
#define MAX_OPERAND 127

#endif

#define FLAG_OVERFLOW 0x01
#define FLAG_ZERO 0x02
#define FLAG_MEMORY 0x04
#define FLAG_INVALID 0x08
#define FLAG_TICKS 0x16
#define ALLOWED_FLAGS                                                         \
  (FLAG_OVERFLOW | FLAG_ZERO | FLAG_MEMORY | FLAG_INVALID | FLAG_TICKS)

#define MAX_MEMORY 10

extern int memory2[256];
extern int memory[MAX_MEMORY];

extern int accumulator;
extern int instruction_counter;
extern int flag_register;

int sc_commandEncode (int sign, int command, int operand, int *value);
int sc_commandDecode (int value, int *sign, int *command, int *operand);
int sc_commandValidate (int command);

int sc_regInit (void);

int sc_regSet (int reg, int value);

int sc_regGet (int reg, int *value);

int sc_accumulatorInit (void);

int sc_accumulatorSet (int value);

int sc_accumulatorGet ();

int sc_icounterInit (void);

int sc_icounterSet (int value);

int sc_icounterGet ();

int binaryToDecimal (const char *binary);

void printBinary (int num, char *bin);

void printFlags (void);

void printDecodedCommand (int value);

void printAccumulator (void);

void printCounters (void);

int sc_memoryInit (void);

int sc_memorySet (int address, int value);

int sc_memoryGet (int address, int *value);

int sc_memorySave (char *filename);

int sc_memoryLoad (char *filename);
