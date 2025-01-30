#ifndef PERSONAGGI_H
#define PERSONAGGI_H

#define ALTEZZA_RANA 2
#define LUNGHEZZA_RANA 4

/*
    Sprite della Rana:
        /00\
        \__/
*/

typedef struct {
    int xLeft, xRight, yUp, yDown;
    char sprite[ALTEZZA_RANA][LUNGHEZZA_RANA];
} Rana;

#endif