#include "librerie.h"
#include "entities.h"
#include "macro.h"

void gioco();

int main(){

    pid_t pidRana, pidCroc;
    pipe(pipefd); //Inizializzo la pipe

    initscr(); noecho(); curs_set(0); 

    pidRana = fork();
    if(pidRana < 0){
        perror("Errore generazione processo Rana.\n");
        exit(1);
    } else if(pidRana == 0){
        close(pipefd[0]);
        movRana();
        exit(0);
    }
    pidCroc = fork();
    if(pidCroc < 0){
        perror("Errore generazione processo Coccodrillo.\n");
        exit(1);
    } else if(pidCroc == 0){
        close(pipefd[0]);
        funCoccodrillo();
        exit(0);
    }

    close(pipefd[1]);
    gioco();

    endwin();

    kill(pidRana, SIGKILL);
    waitpid(pidRana, NULL, 0);
    
}

void gioco(){

    start_color(); srand(time(NULL));
    
    init_pair(Sponda, COLOR_BLACK, COLOR_YELLOW);
    init_pair(Tane, COLOR_BLACK, COLOR_GREEN);
    init_pair(Fiume, COLOR_WHITE, COLOR_CYAN);

    init_color(RanaBkgd, 431, 678, 101);
    init_pair(RanaColor, COLOR_WHITE, RanaBkgd);
    
    //Devo organizzare meglio come scrivere le cose con varie macro ma funziona
    WINDOW *tane = newwin(H_TANE, COLS, 0, 0);
    WINDOW *fiume = newwin(LINES - (H_SPONDA_INFERIORE + H_SPONDA_SUPERIORE + H_STATS_WD), COLS, H_TANE+H_SPONDA_SUPERIORE, 0);
    WINDOW *spondaSuperiore = newwin(H_SPONDA_SUPERIORE, COLS, H_TANE, 0);
    WINDOW *spondaInferiore = newwin(H_SPONDA_INFERIORE, COLS, LINES - (H_SPONDA_INFERIORE+H_STATS_WD), 0);
    WINDOW *stats = newwin(H_STATS_WD, COLS, LINES - H_STATS_WD, 0);
    

    Entity temp, rana, croc;
    int dirCorsie[N_CORSIE];

    //dirCorsie[0] = rand()%2; /// 0 corrisponde ad andare verso sinistra (verrà poi modificato in -1), 1 verso destra

    dirCorsie[0] = 1;       /// metto questo valore per provare se le cose vanno bene, dopo lo togliamo 
    
    if(dirCorsie[0] == 0) dirCorsie[0] = -1;
    for (int i = 0; i < N_CORSIE; i++){
        if(i!=0) dirCorsie[i] = dirCorsie[i-1]*(-1);
        write(pipedir[1], &dirCorsie[i], sizeof(dirCorsie[i]));
    }
    

    //Devo organizzare meglio come scrivere le cose con varie macro ma funziona
    wbkgd(spondaInferiore, COLOR_PAIR(Sponda));
    wbkgd(spondaSuperiore, COLOR_PAIR(Sponda));
    wbkgd(tane, COLOR_PAIR(Tane));
    wbkgd(fiume, COLOR_PAIR(Fiume));

    box(stats, ACS_VLINE, ACS_HLINE);




    while(1){
        
        werase(tane);
        werase(spondaInferiore);
        werase(spondaSuperiore);
        werase(fiume);

        read(pipefd[0], &temp, sizeof(temp));

        if(temp.type == Rana)
            rana = temp;
        else if(temp.type == Coccodrillo)
            croc = temp;

        
/// Roba per il debug di cose che ancora non funzionano
        mvwprintw(fiume, 7, 7, "dir %d", dirCorsie[(croc.yDown - 4) / 2]);
        //mvwprintw(fiume, 8, 7, "speed %d", speedCorsie[(croc.yDown - 4) / 2]);
        mvwprintw(fiume, 9, 7, "corsia %d", (croc.yDown - 4) / 2);
        
        int corsia = (croc.yDown - 4) / 2;
        //write(pipecorsia[1], &corsia, sizeof(corsia));


        for (int i = 0; i < croc.yDown - croc.yUp +1; i++){     ///Stampa il coccodrillo nella direzione corretta
            if (croc.yDown < LINES-5 && croc.yUp >= 4){
                if(dirCorsie[(croc.yDown - 4) / 2] == 1){
                    mvwprintw(fiume, croc.yUp - (4), croc.xLeft, SPRITE_COCCODRILLO_UPPER_DX);
                    mvwprintw(fiume, croc.yUp + 1 - (4), croc.xLeft, SPRITE_COCCODRILLO_LOWER_DX);
                } else{
                    mvwprintw(fiume, croc.yUp - (4), croc.xLeft, SPRITE_COCCODRILLO_UPPER_SX);
                    mvwprintw(fiume, croc.yUp + 1 - (4), croc.xLeft, SPRITE_COCCODRILLO_LOWER_SX);
                }
            }
        }
        
        for (int i = 0; i < rana.yDown - rana.yUp +1; i++) {
            if(rana.yDown<LINES-3 && rana.yUp >= LINES-5){
                wattron(spondaInferiore, COLOR_PAIR(RanaColor));
                mvwprintw(spondaInferiore, rana.yUp - (LINES-5), rana.xLeft, SPRITE_RANA_UPPER);
                mvwprintw(spondaInferiore, rana.yUp + 1 - (LINES-5), rana.xLeft, SPRITE_RANA_LOWER);
                wattroff(spondaInferiore, COLOR_PAIR(RanaColor));
            } else if (rana.yDown < LINES-5 && rana.yUp >= 4){
                wattron(fiume, COLOR_PAIR(RanaColor));
                mvwprintw(fiume, rana.yUp - (4), rana.xLeft, SPRITE_RANA_UPPER);
                mvwprintw(fiume, rana.yUp + 1 - (4), rana.xLeft, SPRITE_RANA_LOWER);
                wattroff(fiume, COLOR_PAIR(RanaColor));
            } else if (rana.yDown < 4 && rana.yUp >= 2){
                wattron(spondaSuperiore, COLOR_PAIR(RanaColor));
                mvwprintw(spondaSuperiore, rana.yUp - (2), rana.xLeft, SPRITE_RANA_UPPER);
                mvwprintw(spondaSuperiore, rana.yUp + 1 - (2), rana.xLeft, SPRITE_RANA_LOWER);
                wattroff(spondaSuperiore, COLOR_PAIR(RanaColor));
            } else {
                wattron(tane, COLOR_PAIR(RanaColor));
                mvwprintw(tane, rana.yUp, rana.xLeft, SPRITE_RANA_UPPER);
                mvwprintw(tane, rana.yUp + 1, rana.xLeft, SPRITE_RANA_LOWER);
                wattroff(tane, COLOR_PAIR(RanaColor));
            }
        }
           
        


        wrefresh(tane);
        wrefresh(spondaSuperiore);
        wrefresh(fiume);
        wrefresh(spondaInferiore);
        wrefresh(stats);

        box(stats, ACS_VLINE, ACS_HLINE);
        
        wbkgd(spondaInferiore, COLOR_PAIR(Sponda));
        wbkgd(spondaSuperiore, COLOR_PAIR(Sponda));
        wbkgd(tane, COLOR_PAIR(Tane));
        wbkgd(fiume, COLOR_PAIR(Fiume));

    }

}