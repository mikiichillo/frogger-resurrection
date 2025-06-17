#include "librerie.h"
#include "entities.h"
#include "rana.h"
#include "coccodrillo.h"
#include "tane.h"
#include "granata.h"
#include "proiettile.h"
#include "menu.h"

void gioco();

int main(){
    
    // Inizializzo le pipe
    pipe(pipefd); 
    pipe(piperana);

    // Imposto le pipe in modalità non bloccante
    fcntl(pipefd[0], F_SETFL, O_NONBLOCK); 
    fcntl(piperana[0], F_SETFL, O_NONBLOCK); 

    system("printf '\\e[8;31;84t'"); // Comando per forzare le dimensioni del terminale
    usleep(20000);
    initscr(); 
    // noecho(); 
    curs_set(0); 

    int scelta;
    
    // Attivazione menu iniziale
    do{
        scelta = menu();
        if(scelta == Comandi)
            comandi();
        if(scelta == Crediti)
            crediti();

    } while (scelta != Play && scelta != Exit);
    
    // Inizio gioco
    if(scelta == Play)
        gioco();

    endwin();

    return 0;
}

void gioco(){
    bool endGame = false;

    // Chiamate di sistema per inizializzare le funzioni che serviranno successivamente
    while(!endGame){
        // Attivazione dei colori nel terminale
        start_color(); 
        use_default_colors(); 
        srand(time(NULL));


        // Creazione finestre
        WINDOW *taneWnd = newwin(H_TANE, COLS, 0, 0);
        WINDOW *spondaSuperiore = newwin(H_SPONDA_SUPERIORE, COLS, H_TANE, 0);
        WINDOW *fiume = newwin(LINES - (H_TANE + H_SPONDA_SUPERIORE + H_SPONDA_INFERIORE + H_STATS_WD), COLS, H_TANE + H_SPONDA_SUPERIORE, 0);
        WINDOW *spondaInferiore = newwin(H_SPONDA_INFERIORE, COLS, H_TANE + H_SPONDA_SUPERIORE + LINES - (H_TANE + H_SPONDA_SUPERIORE + H_SPONDA_INFERIORE + H_STATS_WD), 0);
        WINDOW *stats = newwin(H_STATS_WD, COLS, LINES - H_STATS_WD, 0);

        // Inizializzazione colori
        init_pair(Sponda, COLOR_YELLOW, COLOR_YELLOW);
        init_pair(TaneBkgd, COLOR_BLACK, COLOR_GREEN);
        init_pair(Fiume, COLOR_GREEN, COLOR_CYAN);
        init_pair(Stats, COLOR_WHITE, COLOR_BLACK);

        init_color(CoccodrilloLine, 4, 196, 90);
        init_pair(CoccodrilloColor, COLOR_GREEN, CoccodrilloLine);

        init_color(RanaBkgd, 431, 678, 101);
        init_pair(RanaColor, COLOR_WHITE, RanaBkgd);

        init_color(TaneBkgd, 600, 400, 200);
        init_pair(Tane, TaneBkgd, TaneBkgd);

        init_color(TaneClosedBkgd, 333, 333, 333);
        init_pair(TaneClosed, TaneClosedBkgd, TaneClosedBkgd);

        init_color(GranataBkgd, 674, 0, 1000);
        init_pair(GranataColor, COLOR_WHITE, GranataBkgd);

        init_color(ProiettileBkgd, 700, 0, 0);
        init_pair(ProiettileColor, COLOR_BLACK, ProiettileBkgd);


        // Colorazione finestre
        wbkgd(spondaInferiore, COLOR_PAIR(Sponda));
        wbkgd(spondaSuperiore, COLOR_PAIR(Sponda));
        wbkgd(taneWnd, COLOR_PAIR(TaneBkgd));
        wbkgd(fiume, COLOR_PAIR(Fiume));
        wbkgd(stats, COLOR_PAIR(Stats));
        box(stats, ACS_VLINE, ACS_HLINE);
        

        // Variabili utili al funzionamento del gioco
        Entity temp, rana;
        int dirCorsie[N_CORSIE];
        int velCorsie[N_CORSIE] = {VEL_CORSIE};
        
        bool quit = false, roundOver, dead, gameOver = false, win = false, collisioneCoccodrilli = false, ranaSuCoccodrillo = false, granataSparata = false;
        int vite = N_VITE, points = 0, taneChiuse = 0, t, tP = 0, totalPause = 0,  movOnCoccodrillo, idCoccodrillo = -1, nGranate = 0;
        time_t actual, start, pauseStart, pauseEnd;


        // Inizializzazione direzione corsie
        dirCorsie[0] = rand()%2; // 0 corrisponde ad andare verso sinistra (verrà poi modificato in -1), 1 verso destra
        if(dirCorsie[0] == 0) dirCorsie[0] = -1;
        for (int i = 1; i < N_CORSIE; i++){
            dirCorsie[i] = dirCorsie[i-1]*(-1);
        }

        // Inizializzazione tane
        Tana tane[N_TANE] = {0};
        for (int i = 0; i < N_TANE; i++){
            tane[i].yUp = 0;
            tane[i].yDown = H_TANE -1;
            tane[i].chiusa = false;
            if(i==0) tane[i].xLeft = DIST_TANA + 2;
            else tane[i].xLeft = tane[i-1].xRight + DIST_TANA + 1;
            tane[i].xRight = tane[i].xLeft + LUNGHEZZA_RANA -1;
        }
        

        // Inizializzazione processo rana
        pid_t pidRana = fork();
        if(pidRana == 0){
            movRana();
            exit(0);
        } else if(pidRana < 0){
            perror("Errore generazione processo Rana.\n");
            exit(1);
        }
        rana.id = pidRana;
        
        
        while(!gameOver && !win && !quit){
            roundOver = false;

            // Creazione personaggi
        
            // Set posizione rana a inizio manche
            rana.xLeft = (COLS/2 - LUNGHEZZA_RANA/2);
            rana.xRight = rana.xLeft + LUNGHEZZA_RANA - 1;
            rana.yUp = LINES - 5;
            rana.yDown = rana.yUp + ALTEZZA_RANA - 1;

            // Aggiornamento del processo rana
            if(write(piperana[1], &rana, sizeof(rana)) == -1){
                perror("Errore scrittura pipe rana");
            }
            

            // Inizializzazione processi coccodrillo
            pid_t pidCoccodrilli[N_COCCODRILLI_MAX] = {};
            Entity coccodrilli[N_COCCODRILLI_MAX] = {};
            int nCoccodrilliCorsia[N_CORSIE] = {};
            for(int i = 0; i < N_CORSIE; i++){
                nCoccodrilliCorsia[i] = 0; // Inizializzo il numero di coccodrilli per corsia a 0
            }
            

            for(int i = 0; i < N_COCCODRILLI_MAX; i++){
                // Invio al coccodrillo informazioni sulla corsia in cui si trova
                Corsia msg;
                
                msg.nCorsia = i%N_CORSIE;
                msg.dir = dirCorsie[msg.nCorsia];
                msg.speed = velCorsie[msg.nCorsia];
                
                if (msg.dir == 1){
                    msg.xStart = 0 + (COLS/3)*nCoccodrilliCorsia[i%N_CORSIE];
                } else {
                    msg.xStart = COLS - LUNGHEZZA_COCCODRILLO - (COLS/3)*nCoccodrilliCorsia[i%N_CORSIE];
                }
                msg.yStart = (H_TANE + H_SPONDA_SUPERIORE) + (i%N_CORSIE)*2;

                pidCoccodrilli[i] = fork();
                
                if(pidCoccodrilli[i] == 0){
                    movCoccodrillo(msg);
                    exit(0);
                } else if(pidCoccodrilli[i] < 0){
                    perror("Errore generazione processo Croc.\n");
                    exit(1);
                }
                coccodrilli[i].id = pidCoccodrilli[i];
                nCoccodrilliCorsia[i%N_CORSIE]++;
            }



            // Granate
            pid_t pidGranate[N_GRANATE];
            Entity granate[N_GRANATE];
            bool granataKilled[N_GRANATE];
            for(int i = 0; i < N_GRANATE; i++){
                granataKilled[i] = true; // Aiuta a gestire la creazione e distruzione delle granate
            }

            // Proiettili
            pid_t pidProiettili[MAX_PROIETTILI] = {0};
            Entity proiettili[MAX_PROIETTILI];
            bool proiettiliKilled[MAX_PROIETTILI];  // Aiuta a gestire la creazione e distruzione dei proiettili
            int nProiettili = 0;

            for (int i = 0; i < MAX_PROIETTILI; i++) {
                proiettiliKilled[i] = true; // Inizializzo lo stato dei proiettili come "liberi" (non attivi)
            }
                        
            time(&start);   // Tempo inizio manche
            tP = MAX_DUR_MANCHE;

            // Ciclo principale del gioco
            while(!roundOver && !quit){

                // Pulizia di tutto lo schermo
                werase(taneWnd);
                werase(spondaInferiore);
                werase(spondaSuperiore);
                werase(fiume);
                werase(stats);
                box(stats, ACS_VLINE, ACS_HLINE);


                // Aggiornamento variabili
                dead = true;    // Fino a prova contraria, la rana è morta, verrà valutato successivamente se è ancora viva o meno
                collisioneCoccodrilli = false; // Fino a prova contraria, la rana non è su un coccodrillo, verrà valutato successivamente se è su un coccodrillo o meno


                // Controllo se si possono sparare altre granate
                if(nGranate == 0){
                    granataSparata = false;
                }  
        
                // Lettura dalla pipe di tutto il suo contenuto e aggiornamento di ogni entità presente
                while(read(pipefd[0], &temp, sizeof(temp)) > 0){
                    if(temp.type == Rana){
                        rana = temp;
                        switch (rana.input){
                            case None:
                                break;
                            case Movimento: {
                                idCoccodrillo = -1;  // Imposta l'id su cui la rana si trova su -1, controllerà successivamente se si trova ancora su un coccodrillo (e su quale)
                                break;
                            }
                            case Sparo: {
                                if(!granataSparata){
                                    Entity aux = rana;
                                    aux.corsia = 1;   

                                    // Imposto temporaneamente il parametro corsia di rana a 1, in modo da poterlo utilizzare per dire alle due granate di doversi spostare in due direzioni diverse
                                    for (int i = 0; i < N_GRANATE; i++){
                                        pidGranate[i] = fork();
                                        if(pidGranate[i] == 0){
                                            movGranata(aux);
                                            exit(0);
                                        } else if(pidGranate[i] < 0){
                                            perror("Errore generazione processo Granata.\n");
                                            exit(1);
                                        }
                                        granate[i].id = pidGranate[i];
                                        nGranate++;
                                        
                                        // Dopo che una granata ha preso la direzione 1 (verso destra) cambio la direzione per la seconda granata in -1
                                        if(aux.corsia == 1){   
                                            aux.corsia = -1;
                                        }
                                        
                                        granataKilled[i] = false;
                                    }
                                    // Non posso sparare altre granate fino a quando non sono state tutte uccise
                                    granataSparata = true;

                                }
                                break;
                            }
                            case Escape: 
                                quit = true; endGame = true; gameOver = true; roundOver = true; 
                                break;
                            default:
                                break;
                        }
                    } else if(temp.type == Coccodrillo){
                        for (int i = 0; i < N_COCCODRILLI_MAX; i++){
                            if(temp.id == coccodrilli[i].id || coccodrilli[i].id == 0){
                                coccodrilli[i] = temp;
                                switch (coccodrilli[i].input){
                                    case Sparo: {
                                        // Controllo se il coccodrillo ha sparato un proiettile
                                        bool sparo = false;
                                        if(nProiettili < MAX_PROIETTILI){
                                            for (int j = 0; j < MAX_PROIETTILI && !sparo; j++){
                                                if(proiettiliKilled[j]){

                                                    int aux = coccodrilli[i].corsia;
                                                    coccodrilli[i].corsia = dirCorsie[coccodrilli[i].corsia];    //Imposto temporaneamente il parametro corsia di rana a 1, in modo da poterlo utilizzare per dire al proiettile di doversi
                                                    nProiettili++;
                                                    sparo = true;
                                                    
                                                    pidProiettili[j] = fork();
                                                    if(pidProiettili[j] == 0){
                                                        movProiettile(coccodrilli[i]);
                                                        exit(0);
                                                    } else if(pidProiettili[j] < 0){
                                                        perror("Errore generazione processo Proiettile.\n");
                                                        exit(1);
                                                    }
                                                    proiettili[j].id = pidProiettili[j];
                                                    proiettiliKilled[j] = false;
                                                    coccodrilli[i].corsia = aux;
                                                }
                                            }
                                        }
                                        break;
                                    }
                                    default:
                                        break;
                                }
                            }
                        }
                    } else if(temp.type == Granata){
                        for (int i = 0; i < N_GRANATE; i++){
                            if(temp.id == granate[i].id || granate[i].id == 0){
                                granate[i] = temp;
                            }
                        }
                    } else if(temp.type == Proiettile){
                        for (int i = 0; i < MAX_PROIETTILI; i++){
                            if(temp.id == proiettili[i].id && !proiettiliKilled[i]){
                                proiettili[i] = temp;
                            }
                        }
                    }
                    
                }

                // Gestione della pausa
                if(rana.input == Pausa){
                    // La pipe viene completamente svuotata
                    while(read(pipefd[0], &temp, sizeof(temp)) > 0);

                    // Inizio pausa
                    time(&pauseStart);

                    // Messa in pausa di tutti i processi
                    for (int i = 0; i < N_COCCODRILLI_MAX; i++){
                        if(kill(pidCoccodrilli[i], SIGSTOP) == -1){
                            perror("Errore pausa coccodrillo");
                            exit(1);
                        }
                    }
                    if(granataSparata){
                        for (int i = 0; i < N_GRANATE; i++){
                            if(!granataKilled[i]){
                                if(kill(pidGranate[i], SIGSTOP) == -1){
                                    perror("Errore pausa granata");
                                    exit(1);
                                }
                            }
                        }
                    }
                    for (int i = 0; i < MAX_PROIETTILI; i++){
                        if(!proiettiliKilled[i]){
                            if(kill(pidProiettili[i], SIGSTOP) == -1){
                                perror("Errore pausa proiettile");
                                exit(1);
                            }
                        }
                    }
                    if(kill(pidRana, SIGSTOP) == -1){
                        perror("Errore pausa rana");
                        exit(1);
                    }

                    // Attesa della ripresa della pausa
                    if (pausa() == ESCAPE){
                        quit = true; endGame = true; gameOver = true; roundOver = true;
                    }

                    // Riattivazione di tutti i processi
                    for (int i = 0; i < N_COCCODRILLI_MAX; i++){
                        if(kill(pidCoccodrilli[i], SIGCONT) == -1){
                            perror("Errore ripartenza coccodrillo");
                            exit(1);
                        }
                    }
                    if(granataSparata){
                        for (int i = 0; i < N_GRANATE; i++){
                            if(!granataKilled[i]){
                                if(kill(pidGranate[i], SIGCONT) == -1){
                                    perror("Errore ripartenza granata");
                                    exit(1);
                                }
                            }
                        }
                    }
                    for (int i = 0; i < MAX_PROIETTILI; i++){
                        if(!proiettiliKilled[i]){
                            if(kill(pidProiettili[i], SIGCONT) == -1){
                                perror("Errore ripartenza proiettile");
                                exit(1);
                            }
                        }
                    }
                    if(kill(pidRana, SIGCONT) == -1){
                        perror("Errore ripartenza rana");
                        exit(1);
                    }

                    // Fine pausa
                    time(&pauseEnd);
                    start += pauseEnd - pauseStart; // Aggiorno il tempo di inizio manche con il tempo trascorso in pausa

                    rana.input = None;
                }

                // Gestione collisione tra rana e coccodrilli
                if(idCoccodrillo == -1){
                    for (int i = 0; i < N_COCCODRILLI_MAX && !collisioneCoccodrilli; i++){
                        if(rana.xLeft >= coccodrilli[i].xLeft && rana.xRight <= coccodrilli[i].xRight && rana.yUp == coccodrilli[i].yUp && rana.yDown == coccodrilli[i].yDown){
                            collisioneCoccodrilli = true;
                            dead = false;   // La rana non è morta, è su un coccodrillo
                            idCoccodrillo = i;  // Salvo l'id del coccodrillo su cui si trova la rana
                            movOnCoccodrillo = rana.xLeft - coccodrilli[i].xLeft;   // Salvo la posizione della rana rispetto al coccodrillo, per poterla ripristinare successivamente

                        }
                    }
                }

                // Se la rana è su un coccodrillo, aggiorno la sua posizione
                if(idCoccodrillo != -1){
                    // La rana è su un coccodrillo, aggiorno la sua posizione
                    rana.xLeft = coccodrilli[idCoccodrillo].xLeft + movOnCoccodrillo;
                    rana.xRight = rana.xLeft + LUNGHEZZA_RANA - 1;

                    if(rana.xLeft < 0 || rana.xRight > COLS){   // Se la rana esce dallo schermo, muore
                        dead = true;
                        roundOver = true;
                        idCoccodrillo = -1;
                    }

                    // Aggiornamento del processo rana
                    if(write(piperana[1], &rana, sizeof(rana)) == -1){
                        perror("Errore scrittura pipe rana");
                    }
                }

                

                // Gestione del funzionamento delle tane
                bool inTana = false;
                for (int i = 0; i < N_TANE; i++){
                    if(rana.xLeft >= tane[i].xLeft && rana.xRight <= tane[i].xRight && rana.yUp == tane[i].yUp && rana.yDown == tane[i].yDown){
                        // Il round è finito, la rana entra nella tana
                        roundOver = true;
                        dead = false;
                        if(tane[i].chiusa){
                            dead = true;        // Se la tana era già chiusa, la rana muore
                        } else {
                            tane[i].chiusa = true;
                            taneChiuse++;
                            inTana = true;
                        }
                    }
                }

                // Controllo collisione con il bordo verde sopra le tane
                if (rana.yUp < H_SPONDA_SUPERIORE && !inTana) {
                    dead = true;
                    roundOver = true;
                }

                // Controllo collisione tra granate e proiettili
                if(nProiettili > 0 && nGranate > 0){
                    for (int i = 0; i < N_GRANATE; i++){
                        for (int j = 0; j < MAX_PROIETTILI; j++){
                            // Se la granata e il proiettile si sovrappongono, vengono uccisi e rimossi
                            if(granataSparata && 
                                !granataKilled[i] && !proiettiliKilled[j] &&
                                granate[i].xLeft == proiettili[j].xLeft && granate[i].xRight == proiettili[j].xRight && 
                                granate[i].yUp == proiettili[j].yUp && granate[i].yDown == proiettili[j].yDown){
                                
                                // Terminazione processo granata
                                if(kill(pidGranate[i], SIGKILL) == -1){
                                    perror("Errore uccisione granata in partita");
                                    exit(1);
                                }
                                // Attesa della terminazione processo granata
                                if(waitpid(pidGranate[i], NULL, 0) == -1){
                                    perror("Errore waitpid granata");
                                    exit(1);
                                }

                                // Terminazione processo proiettile
                                if(kill(pidProiettili[j], SIGKILL) == -1){
                                    perror("Errore uccisione proiettile in partita");
                                    exit(1);
                                }
                                // Attesa della terminazione processo proiettile
                                if(waitpid(pidProiettili[j], NULL, 0) == -1){
                                    perror("Errore waitpid proiettile");
                                    exit(1);
                                }

                                beep();

                                granataKilled[i] = true;
                                proiettiliKilled[j] = true;

                                points += EXPLOSION_POINTS;
                                nGranate--;
                                nProiettili--;
                            }
                        }
                    }     
                }
                
                // Controllo morte granata per uscita dallo schermo
                if(granataSparata){
                    for (int i = 0; i < N_GRANATE; i++){
                        if((granate[i].xLeft < 0 || granate[i].xRight > COLS) && !granataKilled[i] && granate[i].xLeft != -3){
                            // Se la granata è fuori dallo schermo, viene uccisa e rimossa
                            if(kill(pidGranate[i], SIGKILL) == -1){
                                perror("Errore uccisione granata bordo");
                                exit(1);
                            }
                            // Attesa della terminazione processo granata
                            if(waitpid(pidGranate[i], NULL, 0) == -1){
                                perror("Errore waitpid granata");
                                exit(1);
                            }
                            nGranate--;
                            granataKilled[i] = true;
                            granate[i].xLeft = granate[i].xRight = -3;
                        }
                    }  
                }

                // Controllo morte proiettile per uscita dallo schermo
                if(nProiettili > 0){
                    for (int i = 0; i < MAX_PROIETTILI; i++){
                        if((proiettili[i].xLeft < 0 || proiettili[i].xRight > COLS) && !proiettiliKilled[i]){
                            // Se il proiettile è fuori dallo schermo, viene ucciso e rimosso
                            if(kill(pidProiettili[i], SIGKILL) == -1){
                                perror("Errore uccisione proiettile bordo");
                                exit(1);
                            }
                            // Attesa della terminazione processo proiettile
                            if(waitpid(pidProiettili[i], NULL, 0) == -1){
                                perror("Errore waitpid proiettile bordo");
                                exit(1);
                            }
                            nProiettili--;
                            proiettiliKilled[i] = true;
                        }
                    }
                }



                // Controllo collisione tra rana e proiettili
                for (int i = 0; i < MAX_PROIETTILI; i++){
                    if(!proiettiliKilled[i] &&
                        (proiettili[i].xLeft >= rana.xLeft && proiettili[i].xLeft <= rana.xRight) && 
                        (proiettili[i].yUp  >= rana.yUp - (H_SPONDA_SUPERIORE+H_TANE) && proiettili[i].yUp <= rana.yDown - (H_SPONDA_SUPERIORE+H_TANE)))
                        {
                        dead = true;
                        roundOver = true;
                        idCoccodrillo = -1;
                    }
                }
                
                
                
                // Stampa dei coccodrilli nella direzione corretta
                for (int i = 0; i < N_COCCODRILLI_MAX; i++){
                    if (coccodrilli[i].yDown < LINES-(H_SPONDA_INFERIORE + H_STATS_WD) && coccodrilli[i].yUp >= (H_TANE + H_SPONDA_SUPERIORE)){
                        printCoccodrillo(coccodrilli[i], fiume, N_CORSIE, dirCorsie);
                    }
                }

                // Stampa della rana
                if(rana.yDown<LINES-H_STATS_WD && rana.yUp >= LINES-(H_SPONDA_INFERIORE + H_STATS_WD)){
                    printRana(rana, spondaInferiore, LINES-(H_SPONDA_INFERIORE + H_STATS_WD));
                    
                } else if (rana.yDown < LINES-(H_SPONDA_INFERIORE + H_STATS_WD) && rana.yUp >= (H_TANE + H_SPONDA_SUPERIORE)){
                    printRana(rana, fiume, (H_TANE + H_SPONDA_SUPERIORE));
                    
                } else if (rana.yDown < (H_TANE + H_SPONDA_SUPERIORE) && rana.yUp >= H_TANE){
                    printRana(rana, spondaSuperiore, H_TANE);
                    
                } else {
                    printRana(rana, taneWnd, 0);
                }

                // Stampa delle granate
                for (int i = 0; i < N_GRANATE; i++){
                    if(!granataKilled[i] && granataSparata){
                        printGranata(granate[i], fiume);
                    }
                }            

                // Stampa dei proiettili
                for (int i = 0; i < MAX_PROIETTILI; i++){
                    if(!proiettiliKilled[i]){
                        printProiettile(proiettili[i], fiume);
                    }
                }
                
                //Stampa delle tane
                printTane(N_TANE, tane, taneWnd);
                
        
                // Calcolo del tempo rimanente
                time(&actual);
                t = MAX_DUR_MANCHE + totalPause - (int)difftime(actual, start);
                
                // Stampa delle statistiche
                mvwprintw(stats, 1, 1, "Vite: %d - Tempo rimanente: %d - Tane chiuse: %d - Punti: %d", vite, t, taneChiuse, points);



                // Controllo morte rana
                if((dead && rana.yDown < LINES-(H_SPONDA_INFERIORE + H_STATS_WD) && rana.yUp >= (H_TANE + H_SPONDA_SUPERIORE) && idCoccodrillo == -1) || t == 0){
                    dead = true;    // Linea aggiunta per il caso in cui il tempo si esaurisca ma la rana non sia morta
                    roundOver = true;
                }




                // Aggiornamento di tutte le finestre
                {
                    wrefresh(taneWnd);
                    wrefresh(spondaSuperiore);
                    wrefresh(fiume);
                    wrefresh(spondaInferiore);
                    wrefresh(stats);
                }
                
                // Ricolorazione delle finestre
                {
                    wbkgd(spondaInferiore, COLOR_PAIR(Sponda));
                    wbkgd(spondaSuperiore, COLOR_PAIR(Sponda));
                    wbkgd(taneWnd, COLOR_PAIR(TaneBkgd));
                    wbkgd(fiume, COLOR_PAIR(Fiume));
                    wbkgd(stats, COLOR_PAIR(Stats));
                    box(stats, ACS_VLINE, ACS_HLINE);
                }
        
            }

            // Aggiornamento dati partita
            if(dead){
                vite--;
                points += LOSS_POINTS;
            } else {
                points += WIN_MANCHE_POINTS;
                points += t*TEMPO_RESTANTE_MULTIPLIER;
            }

            roundOver = false;


            // Terminazione processi coccodrillo
            for (int i = 0; i < N_COCCODRILLI_MAX; i++){
                if(kill(pidCoccodrilli[i], SIGKILL) == -1){
                    perror("Errore uccisione coccodrillo post round");
                    exit(1);
                }
                if(waitpid(pidCoccodrilli[i], NULL, 0) == -1){
                    perror("Errore waitpid coccodrillo");
                    exit(1);
                }
            }

            // Terminazione processi granata
            if(granataSparata){
                for (int i = 0; i < N_GRANATE; i++){
                    if(granataKilled[i] == false){
                        if(kill(pidGranate[i], SIGKILL) == -1){
                            perror("Errore uccisione granata post round");
                            exit(1);
                        }
                        if(waitpid(pidGranate[i], NULL, 0) == -1){
                            perror("Errore waitpid granata");
                            exit(1);
                        }
                        granataKilled[i] = true;
                        nGranate--;
                    }
                }
                granataSparata = false;
            }

            // Terminazione processi proiettile
            for (int i = 0; i < MAX_PROIETTILI; i++){
                if(!proiettiliKilled[i]){
                    if(kill(pidProiettili[i], SIGKILL) == -1){
                        perror("Errore uccisione proiettile post round");
                        exit(1);
                    }
                    if(waitpid(pidProiettili[i], NULL, 0) == -1){
                        perror("Errore waitpid proiettile");
                        exit(1);
                    }
                    proiettiliKilled[i] = true;
                }
            }
            
            
            // Controllo delle condizioni di fine gioco
            if(vite == 0){
                gameOver = true;
            } else if(taneChiuse == N_TANE){
                win = true;
            }
            
        }

        // Terminazione processo rana
        if(kill(pidRana, SIGKILL) == -1){
            perror("Errore uccisione rana");
            exit(1);
        }
        if(waitpid(pidRana, NULL, 0) == -1){
            perror("Errore waitpid rana");
            exit(1);
        }

        // Pulizia di tutto lo schermo e eliminazione delle finestre
        werase(taneWnd);
        werase(spondaInferiore);
        werase(spondaSuperiore);
        werase(fiume);
        werase(stats);

        wrefresh(taneWnd);
        wrefresh(spondaSuperiore);
        wrefresh(fiume);
        wrefresh(spondaInferiore);
        wrefresh(stats);

        delwin(taneWnd);
        delwin(spondaInferiore);
        delwin(spondaSuperiore);
        delwin(fiume);
        delwin(stats);

        // Se il giocatore ha deciso di uscire, non mostro il messaggio finale
        if(!quit){
            WINDOW *endWnd = newwin(LINES, COLS, 0, 0);

        init_pair(EndBkgd, COLOR_YELLOW, COLOR_BLACK);
        init_pair(LoseColor, COLOR_RED, COLOR_BLACK);    // Rosso su nero per "perso"
        init_pair(WinColor, COLOR_GREEN, COLOR_BLACK);  // Verde su nero per "vinto"

        wbkgd(endWnd, COLOR_PAIR(EndBkgd));
        werase(endWnd);
        
        //Controllo se il gioco è finito
        char *string;
        int color_pair = 0;
        if(gameOver){
            string = "perso";
            color_pair = LoseColor;
        } else if(win){
            string = "vinto";
            color_pair = WinColor;
        } else {
            string = "errore";
            color_pair = 0;
        }

        // Stampa messaggio finale con colore in base al risultato

        wattron(endWnd, COLOR_PAIR(color_pair));
        mvwprintw(endWnd, LINES/2-1, 25, "Hai %s! Punteggio finale: %d", string, points);
        wattroff(endWnd, COLOR_PAIR(color_pair));
        wrefresh(endWnd);
        
        wbkgd(endWnd, COLOR_PAIR(EndBkgd));
        
        usleep(1000000); // Breve attesa per mostrare il messaggio finale

        // Mostra il messaggio finale una sola volta e attende il tasto 'q' o 'r
        werase(endWnd);
        wbkgd(endWnd, COLOR_PAIR(EndBkgd)); // Imposta lo sfondo
        mvwprintw(endWnd, LINES/2-1, 25, "Grazie per aver giocato!");
        mvwprintw(endWnd, LINES/2+1, 25, "Premi 'q' per uscire...");
        mvwprintw(endWnd, LINES/2+2, 25, "Premi 'r' per rigiocare...");
        wrefresh(endWnd);
        noecho();

        int ch;
        do {
            ch = wgetch(endWnd); // Aspetta input utente sulla finestra corretta
            if (ch == 'r') {
                gameOver = false; // L'utente vuole rigiocare
            } else if (ch == 'q') {
                endGame = true;
            }
            
            } while(ch != 'q' && ch != 'r'); // Se preme 'q', GameOver resta true (fine del gioco)
            // Pulizia della finestra finale
            werase(endWnd);
            delwin(endWnd);
        }
    } // Fine del ciclo del gioco

    usleep(1000); // Breve attesa
}

