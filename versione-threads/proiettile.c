#include "proiettile.h"

void* movProiettile(void* aux){
    Entity proiettile = {0, 0, 0, 0, 0, pthread_self(), None, Proiettile};
    int dir = 1;

    Entity* spawn = (Entity*)aux;
    proiettile.yDown = proiettile.yUp = spawn->yUp - (H_SPONDA_SUPERIORE + H_TANE);

    proiettile.corsia = (proiettile.yDown - H_STATS_WD - 1) / 2;
    dir = spawn->corsia;

    if(dir == 1){
        proiettile.xLeft = proiettile.xRight = spawn->xRight;
    } else if(dir == -1){
        proiettile.xRight = proiettile.xLeft = spawn->xLeft;
    }
    
    proiettile.input = Movimento;

    while(1){
        entityPause(); // Controlla se la pausa è attiva, e se lo è, attende la ripresa

        //Sposta il proiettile in base alla direzione della corsia
        proiettile.xLeft += dir;
        proiettile.xRight += dir;

        usleep(75000);
        bufferIn(proiettile); //Inserisce il proiettile nel buffer
    }
}

void printProiettile(Entity proiettile, WINDOW *finestra){
    wattron(finestra, COLOR_PAIR(ProiettileColor));
    mvwprintw(finestra, proiettile.yUp, proiettile.xLeft, SPRITE_PROIETTILE);
    wattroff(finestra, COLOR_PAIR(ProiettileColor));
}