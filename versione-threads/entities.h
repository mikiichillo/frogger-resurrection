#ifndef PERSONAGGI_H
#define PERSONAGGI_H

#include "librerie.h"
// #include "macro.h"

// Le dimensioni della rana le tengo in entities.h perché sono identiche alle dimensioni delle tane
#define ALTEZZA_RANA 2
#define LUNGHEZZA_RANA 4


typedef enum {Rana, Coccodrillo, Granata, Proiettile} entityType;
typedef enum {None, Movimento, Sparo, SparoCroc, Pausa, Escape} tipoInput;

typedef struct{
    int id, speed, dir, nCorsia, xStart, yStart;
} Corsia;

typedef struct {
    int xLeft, xRight, yUp, yDown, corsia;
    pthread_t id;
    tipoInput input;
    entityType type;
} Entity;

typedef struct{
    int id, x, y;
} Start;

typedef struct {
    pthread_t id;
    bool kill;
} KillInput;

#endif