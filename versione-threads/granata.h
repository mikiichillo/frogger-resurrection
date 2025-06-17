#ifndef GRANATA_H
#define GRANATA_H
#include "librerie.h"
#include "macro.h"
#include "entities.h"
#include "thread_sync.h"

/*
    Sprite della Granata:
    
        @
*/
#define SPRITE_GRANATA "@"


void* movGranata(void* aux);

void printGranata(Entity granata, WINDOW *finestra);

#endif