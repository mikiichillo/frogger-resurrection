#include "granata.h"

void movGranata(){
    Entity granata = {-1, -1, -1, -1, 0, getpid(), None, Granata};
    int dir = 1;
    Entity spawn;
    bool pausa = false;

    if(read(pipegranata[0], &spawn, sizeof(spawn)) > 0){
        granata.xLeft = spawn.xLeft;
        granata.xRight = spawn.xRight;
        granata.yUp = spawn.yUp - (H_TANE + H_SPONDA_SUPERIORE);
        granata.yDown = granata.yUp;;

        granata.corsia = (granata.yDown - H_STATS_WD - 1) / 2;
        dir = spawn.corsia;
        
        if(dir == 1){
            granata.xLeft = granata.xRight;
        } else if(dir == -1){
            granata.xRight = granata.xLeft;
        }
    }
    
    Corsia msg;
    
    while(1){
        while(read(pipegranata[0], &msg, sizeof(msg)) > 0){
            if(msg.id == granata.id){
                if(msg.dir == Pausa){
                    pausa = true;
                } else if(msg.dir != Pausa){
                    pausa = false;
                }
            }
        }

        if(!pausa){
            granata.xLeft += dir;
            granata.xRight += dir;
            
            if(write(pipefd[1], &granata, sizeof(granata)) == -1){
                perror("Errore scrittura pipe granata");
            }
        }
        usleep(75000);
    }
}


void printGranata(Entity granata, WINDOW *finestra){
    wattron(finestra, COLOR_PAIR(GranataColor));
    mvwprintw(finestra, granata.yUp, granata.xLeft, SPRITE_GRANATA);
    wattroff(finestra, COLOR_PAIR(GranataColor));
}