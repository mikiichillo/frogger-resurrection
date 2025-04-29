#include "entities.h"

void movRana(){
    Entity rana = {(COLS/2 - LUNGHEZZA_RANA/2), rana.xLeft+LUNGHEZZA_RANA-1, LINES - 5, rana.yUp+ALTEZZA_RANA-1, getpid(), None, Rana}, temp;
    Msg corsia;
    int c, dir = 0, speed = 0;
    int x, y;

    cbreak();
    keypad(stdscr, true);
    nodelay(stdscr, true);

    fcntl(piperana[0], F_SETFL, O_NONBLOCK);
    
    write(pipefd[1], &rana, sizeof(rana));

    while(1) {
        rana.input = None;
        
        // Lettura eventuale aggiornamento posizione dal padre
        Entity nuovaRana;
        if (read(piperana[0], &nuovaRana, sizeof(nuovaRana)) > 0) {
            rana.xLeft = nuovaRana.xLeft;
            rana.xRight = rana.xLeft + LUNGHEZZA_RANA - 1;
            rana.yUp = nuovaRana.yUp;
            rana.yDown = rana.yUp + ALTEZZA_RANA - 1;
        }
        
        
        c = (int)getch();
        switch(c) {
            case KEY_UP:  if(rana.yUp-ALTEZZA_RANA >= 0){rana.yUp -= ALTEZZA_RANA; rana.yDown -= ALTEZZA_RANA; rana.input = Movimento;} break;         //La rana salta in avanti e indietro di 2 caselle
            case KEY_DOWN: if(rana.yDown+ALTEZZA_RANA < LINES - H_STATS_WD){rana.yUp += ALTEZZA_RANA; rana.yDown += ALTEZZA_RANA; rana.input = Movimento;} break;
            case KEY_LEFT:  if(rana.xLeft-MOVIMENTO_LATERALE_RANA >= 0){rana.xLeft -= MOVIMENTO_LATERALE_RANA; rana.xRight -= MOVIMENTO_LATERALE_RANA; rana.input = Movimento;} break;       //Si sposta di lato di una sola casella
            case KEY_RIGHT:  if(rana.xRight+MOVIMENTO_LATERALE_RANA <= COLS){rana.xLeft += MOVIMENTO_LATERALE_RANA; rana.xRight += MOVIMENTO_LATERALE_RANA; rana.input = Movimento;} break;
            case 's': rana.input = Sparo; break; //Caso con la barra spaziatrice, per sparare le bombe
        }
        
        
        write(pipefd[1], &rana, sizeof(rana));
        
    }

}

void funCoccodrillo(){
    Entity croc = {0-LUNGHEZZA_COCCODRILLO-1, croc.xLeft+LUNGHEZZA_COCCODRILLO-1, LINES-5, croc.yUp+ALTEZZA_COCCODRILLO-1, getpid(), None, Coccodrillo};
    Msg corsia;
    int dir = 1, speed = 1, posIniziale = 0, h;

    h = rand()%N_CORSIE;
    croc.yUp-=2*h;
    croc.yDown-=2*h;
    
    int i = 0;
    while(read(pipecorsia[0], &corsia, sizeof(corsia)) > 0){
        if(corsia.id == croc.id){
            dir = corsia.dir;
            speed = corsia.speed;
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



void movGranata(){
    Entity granata = {0, 0, 0, 0, getpid(), false, Granata};
    int direzione;

    direzione = 1;

    while(1){
        granata.xRight += direzione;
        granata.xLeft = granata.xRight;
        write(pipefd[1], &granata, sizeof(granata));
        usleep(150000);
    }
}


void printRana(Entity rana, WINDOW *finestra, int distance){
    wattron(finestra, COLOR_PAIR(RanaColor));
    mvwprintw(finestra, rana.yUp - (distance), rana.xLeft, SPRITE_RANA_UPPER);
    mvwprintw(finestra, rana.yUp + 1 - (distance), rana.xLeft, SPRITE_RANA_LOWER);
    wattroff(finestra, COLOR_PAIR(RanaColor));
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

void printTana(Tana tana, WINDOW *finestra){
    if(tana.chiusa){
        //Aggiungere colore per indicare la tana chiusa (presumibilmente grigio)
    } else {
        wattron(finestra, COLOR_PAIR(Tane));    //Colore da cambiare, pensavo a un marrone
    }
    for (int j = 0; j < LUNGHEZZA_RANA; j++){
        mvwprintw(finestra, tana.yUp, tana.xLeft + j, " ");
        mvwprintw(finestra, tana.yUp + 1, tana.xLeft + j, " ");
    }
    wattroff(finestra, COLOR_PAIR(Tane));
}

void printGranata(Entity granata, WINDOW *finestra){
    wattron(finestra, COLOR_PAIR(RanaColor));
    mvwprintw(finestra, granata.yUp, granata.xLeft, "%c", SPRITE_GRANATA);
    wattroff(finestra, COLOR_PAIR(RanaColor));
}