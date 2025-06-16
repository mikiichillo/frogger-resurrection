#include "granata.h"

void* movGranata(void* s){
    Entity granata = {-1, -1, -1, -1, 0, pthread_self(), None, Granata};
    int dir = 1;

    Entity* spawn = (Entity*)s;

    granata.yUp = granata.yDown = spawn->yUp - (H_TANE + H_SPONDA_SUPERIORE);

    granata.corsia = (granata.yDown - H_STATS_WD - 1) / 2;
    dir = spawn->corsia;
    
    if(dir == 1){
        granata.xLeft = granata.xRight = spawn->xRight;
    } else if(dir == -1){
        granata.xRight = granata.xLeft = spawn->xLeft;
    }
    
    granata.input = Movimento;

    while(1){

        pthread_mutex_lock(&mutex);
        while(pausaOn){
            // Attende che venga segnalata la ripresa
            pthread_cond_wait(&cond, &mutex);
        }
        pthread_mutex_unlock(&mutex);

        granata.xLeft += dir;
        granata.xRight += dir;
        
        usleep(65000);
        bufferIn(granata); //Inserisco la granata nel buffer per la stampa
    }
}


void printGranata(Entity granata, WINDOW *finestra){
    wattron(finestra, COLOR_PAIR(GranataColor));
    mvwprintw(finestra, granata.yUp, granata.xLeft, SPRITE_GRANATA);
    wattroff(finestra, COLOR_PAIR(GranataColor));
}