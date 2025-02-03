#include "entities.h"

void movRana(){
    Entity rana = {COLS/2, rana.xLeft+LUNGHEZZA_RANA-1, LINES-5, rana.yUp+ALTEZZA_RANA-1, Rana};
    int c;

    cbreak();
    keypad(stdscr, true);
    
    write(pipefd[1], &rana, sizeof(rana));

    while(1) {
        c = (int)getch();

        switch(c) {
            case KEY_UP:  if(rana.yUp-ALTEZZA_RANA>=0){rana.yUp -= ALTEZZA_RANA; rana.yDown -= ALTEZZA_RANA;} break;         //La rana salta in avanti e indietro di 2 caselle
            case KEY_DOWN: if(rana.yDown+ALTEZZA_RANA<LINES-3){rana.yUp += ALTEZZA_RANA; rana.yDown += ALTEZZA_RANA;} break;
            case KEY_LEFT:  rana.xLeft -= MOVIMENTO_LATERALE_RANA; rana.xRight -= MOVIMENTO_LATERALE_RANA; break;       //Si sposta di lato di una sola casella
            case KEY_RIGHT:  rana.xLeft += MOVIMENTO_LATERALE_RANA; rana.xRight += MOVIMENTO_LATERALE_RANA; break;
            case ' ': break; //Caso con la barra spaziatrice, per sparare le bombe
        }
        
        write(pipefd[1], &rana, sizeof(rana));

    }

}

void funCoccodrillo(){
    Entity croc = {COLS/2, croc.xLeft+LUNGHEZZA_COCCODRILLO-1, LINES-13, croc.yUp+ALTEZZA_COCCODRILLO-1, Coccodrillo};

    write(pipefd[1], &croc, sizeof(croc));
    int dir, corsia;
    dir = -1;
    //read(pipedir[0], &dir, sizeof(dir)); //non funziona, non legge bene dalla pipe la direzione e prende un valore a caso

    while (1){
        
        //read(pipecorsia[0], &corsia, sizeof(corsia));
        
        for (int i = 0; i < /*speedCorsie[(croc.yDown - 4) / 2]*/ 0; i++){
            croc.xLeft += dir;
            croc.xRight += dir;
        }

        write(pipefd[1], &croc, sizeof(croc));
        usleep(150000);
    }
    
}