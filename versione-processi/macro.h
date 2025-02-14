#ifndef MACRO_H
#define MACRO_H

#define N_CORSIE 11
#define N_COCCODRILLI_MAX 5
#define MOVIMENTO_LATERALE_RANA 1
#define N_VITE 5
#define N_TANE 5
#define MAX_DUR_MANCHE 180 //durata massima manche in secondi

#define H_TANE 2
#define H_SPONDA_SUPERIORE 2
#define H_SPONDA_INFERIORE 2
#define H_STATS_WD 3

typedef enum {Sponda, TaneBkgd, Tane, Fiume, RanaBkgd, RanaColor, CoccodrilloLine, CoccodrilloColor,  GranataColor, ProiettileColor, Stats} Colori;

extern int pipefd[2];
extern int pipecorsia[2];
extern int piperana[2];

#endif