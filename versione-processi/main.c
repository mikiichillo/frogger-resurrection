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
    Rana rana = {COLS/2, rana.xLeft+LUNGHEZZA_RANA-1, LINES-2, rana.yUp+ALTEZZA_RANA-1, {"/00\\", "\\__/"}};
    int c;
//
    cbreak();
    keypad(stdscr, true);
    
    write(pipefd[1], &rana, sizeof(rana));

    while(1) {
        c = (int)getch();

        switch(c) {
            case KEY_UP:  if(rana.yUp-2>=0){rana.yUp -= 2; rana.yDown -= 2;} break;         //La rana salta in avanti e indietro di 2 caselle
            case KEY_DOWN: if(rana.yDown+2<LINES){rana.yUp += 2; rana.yDown += 2;} break;
            case KEY_LEFT:  rana.xLeft -= 1; rana.xRight -= 1; break;       //Si sposta di lato di una sola casella
            case KEY_RIGHT:  rana.xLeft += 1; rana.xRight += 1; break;
            case ' ': break; //Caso con la barra spaziatrice, per sparare le bombe
        }
        
        write(pipefd[1], &rana, sizeof(rana));

    }

    //close(pipefd[1]);
}


void gioco(){
    Rana rana;

    while(1){

        for (int i = 0; i < ALTEZZA_RANA; i++){
            for (int j = 0; j < LUNGHEZZA_RANA; j++){
                mvaddch(rana.yUp + i, rana.xLeft + j, ' ');
            }
        }
        
        read(pipefd[0], &rana, sizeof(rana));

        for (int i = 0; i < ALTEZZA_RANA; i++){
            for (int j = 0; j < LUNGHEZZA_RANA; j++){
                mvaddch(rana.yUp + i, rana.xLeft + j, rana.sprite[i][j]);
            }
        }
        
        refresh();

    }
}