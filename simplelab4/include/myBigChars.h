#ifndef MYBIGCHARS_H
#define MYBIGCHARS_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <ncurses.h>

#include "../include/myTerm.h"

extern unsigned int bc[][2];

extern int instructionCounter;

int bc_printA (char ch);

int bc_box (int x, int y, int width, int height);

int bc_printBigChar (unsigned int *big, int x, int y, int colorFG);

int bc_setBigCharPos (unsigned int *big, int x, int y, int value);

int drawingBigChars ();

int bc_getBigCharPos (unsigned int *big, int x, int y, int *value);

int bc_bigCharWrite (int fd, const unsigned int *big, int count);

int bc_bigCharRead (int fd, unsigned int *big, int need_count, int *count);

#endif
