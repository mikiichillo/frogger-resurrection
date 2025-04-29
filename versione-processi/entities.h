#ifndef PERSONAGGI_H
#define PERSONAGGI_H

#include "librerie.h"
#include "macro.h"


#define ALTEZZA_RANA 2
#define LUNGHEZZA_RANA 4

#define ALTEZZA_COCCODRILLO 2
#define LUNGHEZZA_COCCODRILLO 9

#define DIST_TANA 10

/*
    Sprite della Rana:
        /00\
        \__/
*/
#define SPRITE_RANA_UPPER "/00\\"
#define SPRITE_RANA_LOWER "\\__/"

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
    int id;
    int speed;
    int dir;
} Msg;

typedef struct {
    int xLeft, xRight, yUp, yDown, id;
    tipoInput input;
    entityType type;
} Entity;

typedef struct {
    int xLeft, xRight, yUp, yDown, id;
    bool chiusa; 
} Tana;

void movRana();
void funCoccodrillo();

void movGranata();

void printRana(Entity rana, WINDOW *finestra, int distance);
void printCoccodrillo(Entity croc, WINDOW *finestra, int numCorsie, int dirCorsie[numCorsie]);

void printTana(Tana tana, WINDOW *finestra);

void printGranata(Entity granata, WINDOW *finestra);

#endif