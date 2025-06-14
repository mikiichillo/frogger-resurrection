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
#define SPRITE_COCCODRILLO_UPPER_DX "/o\\______"
#define SPRITE_COCCODRILLO_LOWER_DX "|_________"
#define SPRITE_COCCODRILLO_UPPER_SX "______/o\\"
#define SPRITE_COCCODRILLO_LOWER_SX "________|"

void* movCoccodrillo(void* corsia);
void printCoccodrillo(Entity croc, WINDOW *finestra, int numCorsie, int dirCorsie[numCorsie]);

extern KillInput killCoccodrillo[N_COCCODRILLI_MAX];

#endif