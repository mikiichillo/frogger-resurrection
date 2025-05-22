#ifndef PROIETTILE_H
#define PROIETTILE_H
#include "librerie.h"
#include "macro.h"
#include "entities.h"

/*
    Sprite del proiettile: 

        *
*/
#define SPRITE_PROIETTILE "*"

void movProiettile(Entity spawn);

void printProiettile(Entity proiettile, WINDOW *finestra);

#endif