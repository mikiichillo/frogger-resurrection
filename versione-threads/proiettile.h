#ifndef PROIETTILE_H
#define PROIETTILE_H
#include "librerie.h"
#include "macro.h"
#include "entities.h"
#include "thread_sync.h"

/*
    Sprite del proiettile: 

        *
*/
#define SPRITE_PROIETTILE "*"

void* movProiettile(void* aux);

void printProiettile(Entity proiettile, WINDOW *finestra);

#endif