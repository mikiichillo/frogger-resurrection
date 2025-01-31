#ifndef PERSONAGGI_H
#define PERSONAGGI_H

#define ALTEZZA_RANA 2
#define LUNGHEZZA_RANA 4

#define ALTEZZA_COCCODRILLO 2
#define LUNGHEZZA_COCCODRILLO 8

/* 
    Sprite del Coccodrillo:
          __
        / o \____

*/

/*
    Sprite della Rana:
        /00\
        \__/
*/

typedef struct {
    int xLeft, xRight, yUp, yDown;
    char sprite[ALTEZZA_RANA][LUNGHEZZA_RANA];
} Rana;

typedef struct {
    int xLeft, xRight;
    char sprite[ALTEZZA_COCCODRILLO][LUNGHEZZA_COCCODRILLO];
} Coccodrillo;

#endif