#include "proiettile.h"

void movProiettile(){
    Entity proiettile = {0, 0, 0, 0, 0, getpid(), None, Proiettile};
    int dir = 1;
    Entity spawn;

    if(read(pipeproiettile[0], &spawn, sizeof(spawn)) > 0){
        proiettile.xLeft = spawn.xLeft;
        proiettile.xRight = spawn.xRight;
        proiettile.yDown = spawn.yUp - (H_TANE + H_SPONDA_SUPERIORE);
        proiettile.yUp = spawn.yUp - (H_TANE + H_SPONDA_SUPERIORE);
        proiettile.corsia = (proiettile.yDown - H_STATS_WD - 1) / 2;
        dir = spawn.corsia;
        if(dir == 1){
            proiettile.xLeft = proiettile.xRight;
        } else if(dir == -1){
            proiettile.xRight = proiettile.xLeft;
        }
    }

    while(1){
        proiettile.xLeft += dir;
        proiettile.xRight += dir;
        write(pipefd[1], &proiettile, sizeof(proiettile));
        usleep(75000);
    }
};

void printProiettile(Entity proiettile, WINDOW *finestra){
    wattron(finestra, COLOR_PAIR(ProiettileColor));
    mvwprintw(finestra, proiettile.yUp, proiettile.xLeft, SPRITE_PROIETTILE);
    wattroff(finestra, COLOR_PAIR(ProiettileColor));
}