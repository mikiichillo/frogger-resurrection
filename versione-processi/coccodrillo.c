#include "coccodrillo.h"

void funCoccodrillo(int indiceFiglio){
    //usleep(10000);


    Entity croc = {-(LUNGHEZZA_COCCODRILLO-1), croc.xLeft + LUNGHEZZA_COCCODRILLO - 1, LINES - (H_STATS_WD + H_SPONDA_INFERIORE), croc.yUp+ALTEZZA_COCCODRILLO-1, 0, getpid(), None, Coccodrillo};
    croc.xRight = croc.xLeft + LUNGHEZZA_COCCODRILLO - 1;
    croc.yDown = croc.yUp+ALTEZZA_COCCODRILLO-1;

    Corsia corsia;
    Start info;
    
    int dir = 1, speed = 1, posIniziale = 0;
    bool check = true;

    FILE *filex;

    //Riceve un informazione che gli indica in che posizione della corsia spawnare
    while(read(pipestart[indiceFiglio][0], &info, sizeof(info)) > 0){
        if(info.id == croc.id){
            croc.xLeft = info.x;
            croc.xRight = croc.xLeft+LUNGHEZZA_COCCODRILLO-1;
            croc.yUp = info.y;
            croc.yDown = croc.yUp+ALTEZZA_COCCODRILLO-1;


            filex = fopen("file.txt", "a");
            fprintf(filex, "Crocodile %d, x:%d, y:%d\n", croc.id, croc.xLeft, croc.yUp);
            fclose(filex);
        }
    }

    srand(croc.id);
    
    while (1){
        croc.input = None;

        // filex = fopen("file.txt", "a");
        // fprintf(filex, "Crocodile %d, x:%d, y:%d\n", croc.id, croc.xLeft, croc.yUp);
        // fclose(filex);

        while(read(pipecorsia[indiceFiglio][0], &corsia, sizeof(corsia)) > 0){
            if(corsia.id == croc.id){
                dir = corsia.dir;
                speed = corsia.speed;
                croc.corsia = corsia.nCorsia;
            }
        }
        
        // if(check){  //Imposta il coccodrillo nella corsia giusta solo una volta
        //     croc.yUp -= 2 * (croc.corsia+1);
        //     croc.yDown = croc.yUp+ALTEZZA_COCCODRILLO-1;
        //     check = false;
        // }

        
        
        //Sposto il coccodrillo
        if(dir == 1 || dir == -1){
            croc.xLeft += dir;
            croc.xRight += dir;
        }
        
        //Controllo se il coccodrillo è uscito fuori dallo schermo, e eventualmente ripristino la sua posizione all'inizio della corsia
        if(croc.xLeft > COLS){
            croc.xRight = 0;
            croc.xLeft = croc.xRight-(LUNGHEZZA_COCCODRILLO-1);
        } else if(croc.xRight < 0){
            croc.xLeft = COLS;
            croc.xRight = croc.xLeft+LUNGHEZZA_COCCODRILLO-1;
        }

        // if(rand()%PROB_SPARO_PROIETTILE == 0){
        //     croc.input = Sparo;
        // }

        if(write(pipefd[1], &croc, sizeof(croc)) == -1){
            perror("Errore scrittura pipe coccodrillo.\n");
            exit(1);
        }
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
    // mvwprintw(finestra, croc.yUp - (4), croc.xLeft, ">%d, %d, %d<", croc.yUp, croc.yDown, croc.corsia);
}