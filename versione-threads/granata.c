#include "granata.h"

void* movGranata(void* aux){
    Entity granata = {-1, -1, -1, -1, 0, pthread_self(), None, Granata};
    int dir = 1;

    Entity* spawn = (Entity*) aux;  // Riceve l'entità spawn che contiene le informazioni sulla posizione della rana

    granata.yUp = granata.yDown = spawn->yUp - (H_TANE + H_SPONDA_SUPERIORE); // Imposta la posizione verticale della granata in base alla posizione della rana

    granata.corsia = (granata.yDown - H_STATS_WD - 1) / 2;
    dir = spawn->corsia;    // Ottiene la direzione della corsia dalla rana (che viene utilizzata per determinare la direzione della granata)
    
    // In base alla direzione della corsia, imposta la posizione orizzontale della granata
    if(dir == 1){
        granata.xLeft = granata.xRight = spawn->xRight;
    } else if(dir == -1){
        granata.xRight = granata.xLeft = spawn->xLeft;
    }
    
    granata.input = Movimento;

    while(1){
        entityPause(); // Controlla se la pausa è attiva, e se lo è, attende la ripresa
        
        // Sposta la granata in base alla direzione della corsia
        granata.xLeft += dir;
        granata.xRight += dir;
        
        usleep(65000);
        bufferIn(granata); // Inserisce la granata nel buffer
    }
}


void printGranata(Entity granata, WINDOW *finestra){
    wattron(finestra, COLOR_PAIR(GranataColor));
    mvwprintw(finestra, granata.yUp, granata.xLeft, SPRITE_GRANATA);
    wattroff(finestra, COLOR_PAIR(GranataColor));
}