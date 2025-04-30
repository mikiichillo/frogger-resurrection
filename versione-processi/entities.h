#ifndef PERSONAGGI_H
#define PERSONAGGI_H

#include "librerie.h"
#include "macro.h"

// Le dimensioni della rana le tengo in entities.h perché sono identiche alle dimensioni delle tane
#define ALTEZZA_RANA 2
#define LUNGHEZZA_RANA 4


/*
    Sprite della Granata:
    
        @
*/
#define SPRITE_GRANATA '@'


/*
    Sprite del proiettile: 

        *
*/
#define SPRITE_PROIETTILE '*'


typedef enum {Rana, Coccodrillo, Granata, Proiettile} entityType;
typedef struct{
    int id, speed, dir, nCorsia;
} Corsia;

typedef struct {
    int xLeft, xRight, yUp, yDown, corsia, id;
    tipoInput input;
    entityType type;
} Entity;

typedef struct{
    int id, x;
} Start;


void movGranata();

void printGranata(Entity granata, WINDOW *finestra);

#endif