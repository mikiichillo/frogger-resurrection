#ifndef TANE_H
#define TANE_H
#include "librerie.h"
#include "macro.h"
#include "entities.h"

#define DIST_TANA 10


typedef struct {
    int xLeft, xRight, yUp, yDown, id;
    bool chiusa; 
} Tana;

void printTane(int numTane, Tana *tane, WINDOW *finestra);

#endif