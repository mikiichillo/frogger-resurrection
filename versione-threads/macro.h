#ifndef MACRO_H

#include "librerie.h"
#include "entities.h"

#define MACRO_H

#define N_CORSIE 11 
#define N_COCCODRILLI_MAX (N_CORSIE*MAX_COCCODRILLI_CORSIA)
#define MAX_COCCODRILLI_CORSIA 3


#define MOVIMENTO_LATERALE_RANA 1

#define N_GRANATE 2

#define MAX_PROIETTILI 15


#define N_THREADS (1 + N_COCCODRILLI_MAX + N_GRANATE + MAX_PROIETTILI)


#define N_VITE 5
#define N_TANE 5
#define MAX_DUR_MANCHE 180 //durata massima manche in secondi

#define H_TANE 2
#define H_SPONDA_SUPERIORE 2
#define H_SPONDA_INFERIORE 2
#define H_STATS_WD 3

//Come vengono assegnati i punti al giocatore?
/*
    Vittoria manche: +100 punti
    Tempo restante: +t*10 punti
    Esplosione proiettile coccodrillo: +50 punti

    Perdita manche: -300 punti

    Fine partita: +ViteRimanenti*500 punti
*/
#define WIN_MANCHE_POINTS 100
#define TEMPO_RESTANTE_MULTIPLIER 10
#define EXPLOSION_POINTS 50
#define LOSS_POINTS (-300)
#define VITE_RIMANENTI_MULTIPLIER 500

#define SPARO ' '
#define PAUSA 'p'
#define ESCAPE 27
#define VEL_CORSIE 3, 2, 1, 4, 7, 4, 3, 1, 2, 3, 2

#define PROB_SPARO_PROIETTILE 7 //Più il numero è alto, meno le probabilità che un coccodrillo spari un proiettile saranno alte


typedef enum {Sponda = 8, TaneBkgd, Tane, TaneClosedBkgd, TaneClosed, Fiume, EndBkgd, WinColor, LoseColor, RanaBkgd, RanaColor, CoccodrilloLine, CoccodrilloColor,  GranataBkgd, GranataColor, ProiettileBkgd, ProiettileColor, Stats} Colori;


extern sem_t semLiberi, semOccupati, semRanaLibero, semRanaOccupato;

extern Entity buffer[N_THREADS];
extern int in, out;
extern pthread_mutex_t mutex, mutexRana;

extern pthread_cond_t cond;

extern void bufferIn(Entity aux);
extern Entity bufferOut();

extern void ranaIn(Entity rana);
extern Entity ranaOut();

extern Entity ranaOnCroc;
extern bool ranaOnCrocBool, startManche, pausaOn;

extern bool killRana, ranaIsDead;

#endif
