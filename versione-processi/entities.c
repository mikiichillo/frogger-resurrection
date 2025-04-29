#include "entities.h"

void movGranata(){
    Entity granata = {0, 0, 0, 0, 0, getpid(), false, Granata};
    int direzione;

    direzione = 1;

    while(1){
        granata.xRight += direzione;
        granata.xLeft = granata.xRight;
        write(pipefd[1], &granata, sizeof(granata));
        usleep(150000);
    }
}




void printGranata(Entity granata, WINDOW *finestra){
    wattron(finestra, COLOR_PAIR(RanaColor));
    mvwprintw(finestra, granata.yUp, granata.xLeft, "%c", SPRITE_GRANATA);
    wattroff(finestra, COLOR_PAIR(RanaColor));
}