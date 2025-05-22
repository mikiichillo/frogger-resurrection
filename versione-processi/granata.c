#include "granata.h"

void movGranata(){
    Entity granata = {-1, -1, -1, -1, 0, getpid(), None, Granata};
    int dir = 1;
    Entity spawn;

    if(read(pipegranata[0], &spawn, sizeof(spawn)) > 0){
        granata.yUp = granata.yDown = spawn.yUp - (H_TANE + H_SPONDA_SUPERIORE);

        granata.corsia = (granata.yDown - H_STATS_WD - 1) / 2;
        dir = spawn.corsia;
        
        if(dir == 1){
            granata.xLeft = granata.xRight = spawn.xRight;
        } else if(dir == -1){
            granata.xRight = granata.xLeft = spawn.xLeft;
        }
    }

    if(write(pipefd[1], &granata, sizeof(granata)) == -1){
        perror("Errore scrittura pipe granata");
    }
    
    granata.input = Movimento;
    
    while(1){
        granata.xLeft += dir;
        granata.xRight += dir;
        
        if(write(pipefd[1], &granata, sizeof(granata)) == -1){
            perror("Errore scrittura pipe granata");
        }
        usleep(65000);
    }
}


void printGranata(Entity granata, WINDOW *finestra){
    wattron(finestra, COLOR_PAIR(GranataColor));
    mvwprintw(finestra, granata.yUp, granata.xLeft, SPRITE_GRANATA);
    wattroff(finestra, COLOR_PAIR(GranataColor));
}