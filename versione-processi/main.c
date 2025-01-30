#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <pthread.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <stdio.h>

#include "personaggi.h"

void movRana();
void gioco();


int pipefd[2];

int main(){

    pid_t pidRana;
    pipe(pipefd); //Inizializzo la pipe

    initscr(); noecho(); curs_set(0); 

    pidRana = fork();
    if(pidRana < 0){
        perror("Errore generazione processo Guardia.\n");
        exit(1);
    } else if(pidRana == 0){
        close(pipefd[0]);
        movRana();
        exit(0);
    }

    close(pipefd[1]);
    gioco();

    endwin();

    kill(pidRana, SIGKILL);
    waitpid(pidRana, NULL, 0);
    
}

void movRana(){
    Rana rana = {COLS/2, rana.xLeft+LUNGHEZZA_RANA-1, LINES-5, rana.yUp+ALTEZZA_RANA-1, {"/00\\", "\\__/"}};
    int c;

    cbreak();
    keypad(stdscr, true);
    
    write(pipefd[1], &rana, sizeof(rana));

    while(1) {
        c = (int)getch();

        switch(c) {
            case KEY_UP:  if(rana.yUp-2>=0){rana.yUp -= 2; rana.yDown -= 2;} break;         //La rana salta in avanti e indietro di 2 caselle
            case KEY_DOWN: if(rana.yDown+2<LINES-3){rana.yUp += 2; rana.yDown += 2;} break;
            case KEY_LEFT:  rana.xLeft -= 1; rana.xRight -= 1; break;       //Si sposta di lato di una sola casella
            case KEY_RIGHT:  rana.xLeft += 1; rana.xRight += 1; break;
            case ' ': break; //Caso con la barra spaziatrice, per sparare le bombe
        }
        
        write(pipefd[1], &rana, sizeof(rana));

    }

    //close(pipefd[1]);
}


void gioco(){

    start_color();
    
    init_pair(1, COLOR_BLACK, COLOR_GREEN);
    init_pair(2, COLOR_WHITE, COLOR_CYAN);
    init_pair(3, COLOR_BLACK, COLOR_YELLOW);
    
    //Devo organizzare meglio come scrivere le cose con varie macro ma funziona
    WINDOW *tane = newwin(2, COLS, 0, 0);
    WINDOW *fiume = newwin(LINES - 7, COLS, 4, 0);
    WINDOW *spondaSuperiore = newwin(2, COLS, 2, 0);
    WINDOW *spondaInferiore = newwin(2, COLS, LINES - 5, 0);
    WINDOW *stats = newwin(3, COLS, LINES - 3, 0);



    Rana rana;

    //Devo organizzare meglio come scrivere le cose con varie macro ma funziona
    wbkgd(tane, COLOR_PAIR(1));
    wbkgd(fiume, COLOR_PAIR(2));
    wbkgd(spondaInferiore, COLOR_PAIR(3));
    wbkgd(spondaSuperiore, COLOR_PAIR(3));

    box(stats, ACS_VLINE, ACS_HLINE);


    while(1){
        
        werase(tane);
        werase(spondaInferiore);
        werase(spondaSuperiore);
        werase(fiume);

        read(pipefd[0], &rana, sizeof(rana));
        

        //Devo organizzare meglio come scrivere le cose con varie macro ma funziona
        for (int i = 0; i < ALTEZZA_RANA; i++){
            for (int j = 0; j < LUNGHEZZA_RANA; j++){
                if(rana.yDown<LINES-3 && rana.yUp >= LINES-5){
                    mvwaddch(spondaInferiore, rana.yUp + i - (LINES-5), rana.xLeft + j, rana.sprite[i][j]);
                } else if (rana.yDown < LINES-5 && rana.yUp >= 4){
                    mvwaddch(fiume, rana.yUp + i - (4), rana.xLeft + j, rana.sprite[i][j]);
                } else if (rana.yDown < 4 && rana.yUp >= 2){
                    mvwaddch(spondaSuperiore, rana.yUp + i - (2), rana.xLeft + j, rana.sprite[i][j]);
                } else {
                    mvwaddch(tane, rana.yUp + i, rana.xLeft + j, rana.sprite[i][j]);
                }
            }
        }
        
        wrefresh(tane);
        wrefresh(spondaSuperiore);
        wrefresh(fiume);
        wrefresh(spondaInferiore);
        wrefresh(stats);

        box(stats, ACS_VLINE, ACS_HLINE);
        
        wbkgd(tane, COLOR_PAIR(1));
        wbkgd(fiume, COLOR_PAIR(2));
        wbkgd(spondaInferiore, COLOR_PAIR(3));
        wbkgd(spondaSuperiore, COLOR_PAIR(3));

    }
}