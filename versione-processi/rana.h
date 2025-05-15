#ifndef RANA_H
#define RANA_H
#include "entities.h"
#include <string.h>


/*
    Sprite della Rana:
        /00\
        \__/
*/
#define SPRITE_RANA_UPPER "/00\\"
#define SPRITE_RANA_LOWER "\\__/"

void movRana();
void printRana(Entity rana, WINDOW *finestra, int distance);

#endif