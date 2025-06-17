#ifndef THREAD_SYNC_H
#define THREAD_SYNC_H

#include "librerie.h"
#include "entities.h"
#include "macro.h"

extern sem_t semLiberi, semOccupati, semRanaLibero, semRanaOccupato;
extern pthread_mutex_t mutex, mutexRana;
extern pthread_cond_t cond;

extern Entity buffer[N_THREADS], ranaOnCroc;
extern int in, out;
extern bool ranaOnCrocBool, startManche, pausaOn, killRana, ranaIsDead;

void initializeSync();
void destroySync();

void bufferIn(Entity aux);
Entity bufferOut();

void ranaIn(Entity rana);
Entity ranaOut();

void entityPause();


#endif