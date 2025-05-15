#ifndef COCCODRILLO_H
#define COCCODRILLO_H
#include "librerie.h"
#include "macro.h"
#include "entities.h"

#define ALTEZZA_COCCODRILLO 2
#define LUNGHEZZA_COCCODRILLO 9

/* 
    Sprite del Coccodrillo:
          __
        / o \____

             __
        ____/ o \

*/
#define SPRITE_COCCODRILLO_UPPER_DX "     __  "
#define SPRITE_COCCODRILLO_LOWER_DX "____/ o \\"
#define SPRITE_COCCODRILLO_UPPER_SX "  __     "
#define SPRITE_COCCODRILLO_LOWER_SX "/ o \\____"

void funCoccodrillo(int indiceFiglio);
void printCoccodrillo(Entity croc, WINDOW *finestra, int numCorsie, int dirCorsie[numCorsie]);

#endif