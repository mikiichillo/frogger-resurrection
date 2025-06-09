#ifndef GRANATA_H
#define GRANATA_H
#include "librerie.h"
#include "macro.h"
#include "entities.h"

/*
    Sprite della Granata:
    
        @
*/
#define SPRITE_GRANATA "@"


void movGranata(Entity spawn);

void printGranata(Entity granata, WINDOW *finestra);

#endif