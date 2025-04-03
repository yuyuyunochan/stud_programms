#ifndef MYUI_H
#define MYUI_H
#include <ncurses.h>
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>
extern int instructionCounter;

extern unsigned int bc[][2];

int ui_initial ();

int ui_update ();

int drawingBoxes ();

int drawingTexts ();

int drawingMemory ();

int drawingFlags ();

int drawingBigChars ();

#endif
