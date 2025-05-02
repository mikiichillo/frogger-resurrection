#include "granata.h"

void movGranata(){
    Entity granata = {0, 0, 0, 0, 0, getpid(), None, Granata};
    int direzione = 1;
    Entity spawn;

    if(read(pipex[0], &spawn, sizeof(spawn)) > 0){
        granata.xLeft = granata.xRight = spawn.xRight;
        granata.yDown = granata.yUp = spawn.yUp;
    }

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