#include "coccodrillo.h"
#include "proiettile.h"
#include <time.h>

void* movCoccodrillo(void* c){
    Entity croc = {-(LUNGHEZZA_COCCODRILLO-1), croc.xLeft + LUNGHEZZA_COCCODRILLO - 1, LINES - (H_STATS_WD + H_SPONDA_INFERIORE), croc.yUp+ALTEZZA_COCCODRILLO-1, 0, pthread_self(), None, Coccodrillo};
    croc.xRight = croc.xLeft + LUNGHEZZA_COCCODRILLO - 1;
    croc.yDown = croc.yUp+ALTEZZA_COCCODRILLO-1;

    Corsia* corsia = (Corsia*)c;
    
    int dir, speed;
  
    croc.xLeft = corsia->xStart;
    croc.xRight = croc.xLeft+LUNGHEZZA_COCCODRILLO-1;
    croc.yUp = corsia->yStart;
    croc.yDown = croc.yUp+ALTEZZA_COCCODRILLO-1;

    dir = corsia->dir;
    speed = corsia->speed;
    croc.corsia = corsia->nCorsia;


    srand(time(NULL) ^ (uintptr_t)pthread_self());
    
    while (1){
        croc.input = Movimento;

        pthread_mutex_lock(&mutex);
        while(pausaOn){
            // Attende che venga segnalata la ripresa
            pthread_cond_wait(&cond, &mutex);
        }
        pthread_mutex_unlock(&mutex);
        
        //Sposto il coccodrillo
        if(dir == 1 || dir == -1){
            croc.xLeft += dir;
            croc.xRight += dir;
        }
        
        //Controllo se il coccodrillo è uscito fuori dallo schermo, e eventualmente ripristino la sua posizione all'inizio della corsia
        if(croc.xLeft > COLS){
            croc.xRight = 0;
            croc.xLeft = croc.xRight-(LUNGHEZZA_COCCODRILLO-1);
        } else if(croc.xRight < 0){
            croc.xLeft = COLS;
            croc.xRight = croc.xLeft+LUNGHEZZA_COCCODRILLO-1;
        }

        if(rand()%PROB_SPARO_PROIETTILE == 0){
            croc.input = Sparo;
        }

        usleep(150000 - (12000*speed)); //Delay basato sul valore di velocità assegnato alla corsia
        bufferIn(croc); //Inserisco il coccodrillo nel buffer per la stampa

    }
    
}

void printCoccodrillo(Entity croc, WINDOW *finestra, int numCorsie, int dirCorsie[numCorsie]){
    if(dirCorsie[(croc.yDown - 4) / 2] == 1){
        for (int i = 0; i < LUNGHEZZA_COCCODRILLO; i++){
            wattron(finestra, COLOR_PAIR(CoccodrilloColor));
            mvwprintw(finestra, croc.yUp - (4), croc.xLeft +i, "%c", SPRITE_COCCODRILLO_UPPER_DX[i]);
            mvwprintw(finestra, croc.yUp - (4) + 1, croc.xLeft +i, "%c", SPRITE_COCCODRILLO_LOWER_DX[i]);
            wattroff(finestra, COLOR_PAIR(CoccodrilloColor));
        }
    } else{
        for (int i = 0; i < LUNGHEZZA_COCCODRILLO; i++){
            wattron(finestra, COLOR_PAIR(CoccodrilloColor));
            mvwprintw(finestra, croc.yUp - (4), croc.xLeft +i, "%c", SPRITE_COCCODRILLO_UPPER_SX[i]);
            mvwprintw(finestra, croc.yUp - (4) + 1, croc.xLeft +i, "%c", SPRITE_COCCODRILLO_LOWER_SX[i]);
            wattroff(finestra, COLOR_PAIR(CoccodrilloColor));
        }
    }
}