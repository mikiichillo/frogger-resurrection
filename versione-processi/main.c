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
    int velCorsie[N_CORSIE] = {3, 2, 1, 4, 7, 4, 3, 1, 2, 3, 2};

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
        mvwprintw(fiume, 8, 7, "speed %d", velCorsie[(croc.yDown - 4) / 2]);
        mvwprintw(fiume, 9, 7, "corsia %d", (croc.yDown - 4) / 2);
        
        //int corsia = ((croc.yDown - 4) / 2);
        //write(pipespeed[1], &velCorsie[(croc.yDown - 4) / 2], sizeof(velCorsie[(croc.yDown - 4) / 2]));


        //Stampa il coccodrillo nella direzione corretta
        if (croc.yDown < LINES-(H_SPONDA_INFERIORE + H_STATS_WD) && croc.yUp >= (H_TANE + H_SPONDA_SUPERIORE)){
            printCoccodrillo(croc, fiume, N_CORSIE, dirCorsie);
        }
        
        //Stampa la rana
        if(rana.yDown<LINES-H_STATS_WD && rana.yUp >= LINES-(H_SPONDA_INFERIORE + H_STATS_WD)){
            printRana(rana, spondaInferiore, LINES-(H_SPONDA_INFERIORE + H_STATS_WD));

        } else if (rana.yDown < LINES-(H_SPONDA_INFERIORE + H_STATS_WD) && rana.yUp >= (H_TANE + H_SPONDA_SUPERIORE)){
            printRana(rana, fiume, (H_TANE + H_SPONDA_SUPERIORE));

        } else if (rana.yDown < (H_TANE + H_SPONDA_SUPERIORE) && rana.yUp >= H_TANE){
            printRana(rana, spondaSuperiore, H_TANE);

        } else {
            printRana(rana, tane, 0);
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