#ifndef MACRO_H
#define MACRO_H

#define N_CORSIE 11
#define MOVIMENTO_LATERALE_RANA 1

#define H_TANE 2
#define H_SPONDA_SUPERIORE 2
#define H_SPONDA_INFERIORE 2
#define H_STATS_WD 3

//int speedCorsie[N_CORSIE] = {3, 2, 1, 4, 7, 4, 3, 1, 2, 3, 2};
typedef enum {Sponda, Tane, Fiume, RanaBkgd, RanaColor, CoccodrilloColor, GranataColor, ProiettileColor} Colori;

int pipefd[2];
int pipedir[2];
int pipecorsia[2];

#endif