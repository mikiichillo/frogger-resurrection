#include "librerie.h"
#include "entities.h"
#include "macro.h"

void gioco();

int main(){
    pipe(pipefd); //Inizializzo la pipe
    pipe(pipecorsia);
    pipe(piperana);
    fcntl(pipefd[0], F_SETFL, O_NONBLOCK); //Imposto la pipe in modalità non bloccante
    fcntl(pipecorsia[0], F_SETFL, O_NONBLOCK); //Imposto la pipe in modalità non bloccante
    fcntl(piperana[0], F_SETFL, O_NONBLOCK); //Imposto la pipe in modalità non bloccante


    initscr(); noecho(); curs_set(0); 


    gioco();

    endwin();

    return 0;
}

void gioco(){

    ///Creazione personaggi
    
    //Rana
    pid_t pidRana = fork();
    if(pidRana < 0){
        perror("Errore generazione processo Rana.\n");
        exit(1);
    } else if(pidRana == 0){
        close(pipefd[0]);
        movRana();
        exit(0);
    }

    //Coccodrilli
    pid_t pidCoccodrilli[N_COCCODRILLI_MAX] = {0};
    Entity coccodrilli[N_COCCODRILLI_MAX] = {0};
    for(int i = 0; i < N_COCCODRILLI_MAX; i++){
        pidCoccodrilli[i] = fork();
        {
            Msg msg;
            msg.id = coccodrilli[i].id;  
            msg.dir = (rand() % 2) ? 1 : -1;  // Direzione casuale
            msg.speed = 1;  // Velocità standard

            write(pipecorsia[1], &msg, sizeof(msg));
        }
        if(pidCoccodrilli[i] == 0){
            funCoccodrillo();
            exit(0);
        } else if(pidCoccodrilli[i] < 0){
            perror("Errore generazione processo Croc.\n");
            exit(1);
        }
        coccodrilli[i].id = pidCoccodrilli[i];
    }
    
    

    //start_color(); 
    srand(time(NULL));
    
    init_pair(Sponda, COLOR_YELLOW, COLOR_YELLOW);
    init_pair(Tane, COLOR_BLACK, COLOR_GREEN);
    init_pair(Fiume, COLOR_WHITE, COLOR_CYAN);

    init_color(RanaBkgd, 431, 678, 101);
    init_pair(RanaColor, COLOR_WHITE, RanaBkgd);
    
    //Devo organizzare meglio come scrivere le cose con varie macro ma funziona
    WINDOW *tane = newwin(H_TANE, COLS, 0, 0);
    WINDOW *fiume = newwin(LINES - (H_SPONDA_INFERIORE + H_STATS_WD), COLS, H_TANE+H_SPONDA_SUPERIORE, 0);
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
    }
    
    


    //Devo organizzare meglio come scrivere le cose con varie macro ma funziona
    wbkgd(spondaInferiore, COLOR_PAIR(Sponda));
    wbkgd(spondaSuperiore, COLOR_PAIR(Sponda));
    wbkgd(tane, COLOR_PAIR(Tane));
    wbkgd(fiume, COLOR_PAIR(Fiume));
    wbkgd(stats, COLOR_PAIR(Tane));

    box(stats, ACS_VLINE, ACS_HLINE);
    while(1){
        
        //Pulisco tutto lo schermo
        werase(tane);
        werase(spondaInferiore);
        werase(spondaSuperiore);
        werase(fiume);



        //Leggo dalla pipe tutto il suo contenuto e aggiorno ogni entità presente
        while(read(pipefd[0], &temp, sizeof(temp)) > 0){
            if(temp.type == Rana){
                rana = temp;
            } else if(temp.type == Coccodrillo){
                for (int i = 0; i < N_COCCODRILLI_MAX; i++){
                    if(temp.id == coccodrilli[i].id || coccodrilli[i].id == 0)
                        coccodrilli[i] = temp;
                }
            }
        }

        //Debug da togliere
        for (int i = 0; i < N_COCCODRILLI_MAX; i++){
            //mvwprintw(fiume, 1+i, 1, "vel:%d, dir:%d, corsia:%d", velCorsie[(coccodrilli[i].yDown - 4) / 2], dirCorsie[(coccodrilli[i].yDown - 4) / 2], (coccodrilli[i].yDown - 4) / 2);
        }
        
        

        //Passa ai coccodrilli le informazioni sulla corsia in cui si trovano
        for (int i = 0; i < N_COCCODRILLI_MAX; i++){
            Msg corsia;
            corsia.id = coccodrilli[i].id;
            corsia.speed = velCorsie[(coccodrilli[i].yDown - 4) / 2];
            corsia.dir = dirCorsie[(coccodrilli[i].yDown - 4) / 2];
            write(pipecorsia[1], &corsia, sizeof(corsia));
        }


        //Stampa i coccodrilli nella direzione corretta
        for (int i = 0; i < N_COCCODRILLI_MAX; i++){
            if (coccodrilli[i].yDown < LINES-(H_SPONDA_INFERIORE + H_STATS_WD) && coccodrilli[i].yUp >= (H_TANE + H_SPONDA_SUPERIORE)){
                printCoccodrillo(coccodrilli[i], fiume, N_CORSIE, dirCorsie);
            }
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



        //Eliminazione processi coccodrillo
        for (int i = 0; i < N_COCCODRILLI_MAX; i++){
            if(coccodrilli[i].xLeft > COLS || coccodrilli[i].xLeft < 0-LUNGHEZZA_COCCODRILLO-1){
                kill(pidCoccodrilli[i], SIGKILL);
                waitpid(pidCoccodrilli[i], NULL, 0);

                pidCoccodrilli[i] = fork();
                if(pidCoccodrilli[i] == 0){
                    funCoccodrillo();
                    exit(0);
                }
                coccodrilli[i].id = pidCoccodrilli[i];
            }
        }
               

        //Gestione collisione tra rana e coccodrilli
        for (int i = 0; i < N_COCCODRILLI_MAX; i++){
            if(rana.xLeft >= coccodrilli[i].xLeft && rana.xRight <= coccodrilli[i].xRight && rana.yUp == coccodrilli[i].yUp && rana.yDown == coccodrilli[i].yDown){
                rana.xLeft += dirCorsie[(coccodrilli[i].yDown - 4) / 2];
                rana.xRight += dirCorsie[(coccodrilli[i].yDown - 4) / 2];
                write(piperana[1], &rana, sizeof(rana));
            }
        }
        



        //Riaggiorno tutte le finestre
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
        wbkgd(stats, COLOR_PAIR(Tane));

    }

}