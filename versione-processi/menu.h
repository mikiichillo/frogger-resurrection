#ifndef MENU_H
#define MENU_H
#include "librerie.h"
#include "macro.h"
#include <string.h>

#define N_RIGHE 2

typedef enum {Play, Comandi, Crediti, Exit} Scelte;

int menu();
void comandi();
void crediti();
int pausa();

#endif