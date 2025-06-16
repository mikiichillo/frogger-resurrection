#include "rana.h"

void* movRana(){
    Entity rana = {(COLS/2 - LUNGHEZZA_RANA/2), rana.xLeft+LUNGHEZZA_RANA-1, LINES - 5, rana.yUp+ALTEZZA_RANA-1, 0, pthread_self(), None, Rana}, temp;
    int c, dir = 0, speed = 0;
    int x, y;

    cbreak();
    noecho();
    keypad(stdscr, true);
    nodelay(stdscr, true);

    FILE *fp;

    while(!killRana) {
        rana.input = None;
        /*if(ranaIsDead){
            //Set posizione rana a inizio manche
            rana.xLeft = (COLS/2 - LUNGHEZZA_RANA/2);
            rana.xRight = rana.xLeft + LUNGHEZZA_RANA - 1;
            rana.yUp = LINES - 5;
            rana.yDown = rana.yUp + ALTEZZA_RANA - 1;
            ranaIsDead = false;
        }*/
        
        // Lettura eventuale aggiornamento posizione dal padre
        if(startManche || (ranaOnCrocBool && rana.yDown < LINES-(H_SPONDA_INFERIORE + H_STATS_WD) && rana.yUp >= (H_TANE + H_SPONDA_SUPERIORE))){
            Entity nuovaRana;

            nuovaRana = ranaOut();

            rana.xLeft = nuovaRana.xLeft;
            rana.xRight = rana.xLeft + LUNGHEZZA_RANA - 1;
            rana.yUp = nuovaRana.yUp;
            rana.yDown = rana.yUp + ALTEZZA_RANA - 1;

            ranaOnCrocBool = false;
            startManche = false;
            
        }
        
        c = (int)getch();
        switch(c) {
            case KEY_UP:  if(rana.yUp-ALTEZZA_RANA >= 0){rana.yUp -= ALTEZZA_RANA; rana.yDown -= ALTEZZA_RANA; rana.input = Movimento;} break;         //La rana salta in avanti e indietro di 2 caselle
            case KEY_DOWN: if(rana.yDown+ALTEZZA_RANA < LINES - H_STATS_WD){rana.yUp += ALTEZZA_RANA; rana.yDown += ALTEZZA_RANA; rana.input = Movimento;} break;
            case KEY_LEFT:  if(rana.xLeft-MOVIMENTO_LATERALE_RANA >= 0){rana.xLeft -= MOVIMENTO_LATERALE_RANA; rana.xRight -= MOVIMENTO_LATERALE_RANA; rana.input = Movimento;} break;       //Si sposta di lato di una sola casella
            case KEY_RIGHT:  if(rana.xRight+MOVIMENTO_LATERALE_RANA < COLS){rana.xLeft += MOVIMENTO_LATERALE_RANA; rana.xRight += MOVIMENTO_LATERALE_RANA; rana.input = Movimento;} break;
            case SPARO: if(rana.yDown < LINES-(H_SPONDA_INFERIORE + H_STATS_WD) && rana.yUp >= (H_TANE + H_SPONDA_SUPERIORE)) rana.input = Sparo; break; //Caso con la barra spaziatrice, per sparare le bombe
            case PAUSA: if(!pausaOn) rana.input = Pausa; break; // Chiamata alla funzione di pausa
            case ESCAPE: rana.input = Escape; break;
        }

        rana.corsia = (rana.yDown - H_STATS_WD - 1) / 2;
        
        if(rana.input != None)
        	bufferIn(rana); //Inserisco la rana nel buffer per la stampa
        usleep(100);
    }
    //killRana = false;
    pthread_exit(NULL);
}

void printRana(Entity rana, WINDOW *finestra, int distance){
    wattron(finestra, COLOR_PAIR(RanaColor));
    mvwprintw(finestra, rana.yUp - (distance), rana.xLeft, SPRITE_RANA_UPPER);
    mvwprintw(finestra, rana.yUp + 1 - (distance), rana.xLeft, SPRITE_RANA_LOWER);
    wattroff(finestra, COLOR_PAIR(RanaColor));
}
