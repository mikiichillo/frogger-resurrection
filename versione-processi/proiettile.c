#include "proiettile.h"

void movProiettile(){
    Entity proiettile = {0, 0, 0, 0, 0, getpid(), None, Proiettile};
    int dir = 1;
    Entity spawn;

    if(read(pipeproiettile[0], &spawn, sizeof(spawn)) > 0){
        proiettile.xLeft = spawn.xLeft;
        proiettile.xRight = spawn.xRight;
        proiettile.yUp = spawn.yUp;
        //  - (H_TANE + H_SPONDA_SUPERIORE);
        proiettile.yDown = proiettile.yUp;

        proiettile.corsia = (proiettile.yDown - H_STATS_WD - 1) / 2;
        dir = spawn.corsia;

        if(dir == 1){
            proiettile.xLeft = proiettile.xRight;
        } else if(dir == -1){
            proiettile.xRight = proiettile.xLeft;
        }
    }

    proiettile.input = SparoCroc;

    if(write(pipefd[1], &proiettile, sizeof(proiettile)) == -1){
        perror("Errore scrittura pipe proiettile");
    }
    
    proiettile.input = Movimento;
    // FILE *filex;
    // filex = fopen("proiettili.txt", "a");
    // fprintf(filex, "Proiettile: %d %d %d %d %d %d\n", proiettile.xLeft, proiettile.xRight, proiettile.yUp, proiettile.yDown, proiettile.corsia, proiettile.id);
    // fclose(filex);
    

    while(1){
        proiettile.xLeft += dir;
        proiettile.xRight += dir;

        if(write(pipefd[1], &proiettile, sizeof(proiettile)) == -1){
            perror("Errore scrittura pipe proiettile");
        }
        
        usleep(100000);
    }
}

void printProiettile(Entity proiettile, WINDOW *finestra){
    wattron(finestra, COLOR_PAIR(ProiettileColor));
    mvwprintw(finestra, proiettile.yUp, proiettile.xLeft, SPRITE_PROIETTILE);
    wattroff(finestra, COLOR_PAIR(ProiettileColor));
}