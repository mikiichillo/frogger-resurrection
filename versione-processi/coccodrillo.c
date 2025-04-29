#include "coccodrillo.h"

void funCoccodrillo(){
    Entity croc = {0-LUNGHEZZA_COCCODRILLO-1, croc.xLeft+LUNGHEZZA_COCCODRILLO-1, LINES-5, croc.yUp+ALTEZZA_COCCODRILLO-1, 0, getpid(), None, Coccodrillo};
    Corsia corsia;
    int dir = 1, speed = 1, posIniziale = 0, h;

    h = rand()%N_CORSIE;
    croc.yUp-=2*h;
    croc.yDown-=2*h;
    
    int i = 0;
    while(read(pipecorsia[0], &corsia, sizeof(corsia)) > 0){
        if(corsia.id == croc.id){
            dir = corsia.dir;
            speed = corsia.speed;
            croc.corsia = corsia.nCorsia;
            if(i == 0){
                if(dir == -1){
                    croc.xLeft = COLS;
                    croc.xRight = croc.xLeft+LUNGHEZZA_COCCODRILLO-1;
                }
                i++;
            }
        }
    }    

    write(pipefd[1], &croc, sizeof(croc));
    i = 0;
    while (1){
        while(read(pipecorsia[0], &corsia, sizeof(corsia)) > 0){
            if(corsia.id == croc.id){
                dir = corsia.dir;
                speed = corsia.speed;
                croc.corsia = corsia.nCorsia;
                if(i == 0){
                    if(dir == -1){  //Imposta la posizione iniziale del coccodrillo a seconda della corsia in cui si trova
                        croc.xLeft = COLS;
                        croc.xRight = croc.xLeft+LUNGHEZZA_COCCODRILLO-1;
                    }
                    i++;
                }
            }
        }
        
        if(dir == 1 || dir == -1){
            croc.xLeft += dir;
            croc.xRight += dir;
        }
        
        write(pipefd[1], &croc, sizeof(croc));
        usleep(150000 - (12000*speed)); //Delay basato sul valore di velocità assegnato alla corsia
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