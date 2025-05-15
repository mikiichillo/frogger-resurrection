#include "librerie.h"
#include "entities.h"
#include "rana.h"
#include "coccodrillo.h"
#include "tane.h"
#include "granata.h"
#include "proiettile.h"

void gioco();

int main(){
    pipe(pipefd); //Inizializzo la pipe
    pipe(pipecorsia);
    pipe(piperana);
    pipe(pipestart);
    pipe(pipegranata);
    pipe(pipeproiettile);
    fcntl(pipefd[0], F_SETFL, O_NONBLOCK); //Imposto la pipe in modalità non bloccante
    fcntl(pipecorsia[0], F_SETFL, O_NONBLOCK); //Imposto la pipe in modalità non bloccante
    fcntl(piperana[0], F_SETFL, O_NONBLOCK); //Imposto la pipe in modalità non bloccante
    fcntl(pipestart[0], F_SETFL, O_NONBLOCK); //Imposto la pipe in modalità non bloccante
    fcntl(pipegranata[0], F_SETFL, O_NONBLOCK); //Imposto la pipe in modalità non bloccante
    fcntl(pipeproiettile[0], F_SETFL, O_NONBLOCK); //Imposto la pipe in modalità non bloccante


    system("printf '\\e[8;31;84t'"); //Comando per forzare le dimensioni del terminale
    usleep(20000);
    initscr(); 
    // noecho(); 
    curs_set(0); 


    gioco();

    endwin();

    return 0;
}

void gioco(){

    ///Chiamate di sistema per inizializzare le funzioni che serviranno successivamente

    start_color(); 
    use_default_colors(); 
    srand(time(NULL));


    ///Creazione finestre
    WINDOW *taneWnd = newwin(H_TANE, COLS, 0, 0);
    WINDOW *spondaSuperiore = newwin(H_SPONDA_SUPERIORE, COLS, H_TANE, 0);
    WINDOW *fiume = newwin(LINES - (H_TANE + H_SPONDA_SUPERIORE + H_SPONDA_INFERIORE + H_STATS_WD), COLS, H_TANE + H_SPONDA_SUPERIORE, 0);
    WINDOW *spondaInferiore = newwin(H_SPONDA_INFERIORE, COLS, H_TANE + H_SPONDA_SUPERIORE + LINES - (H_TANE + H_SPONDA_SUPERIORE + H_SPONDA_INFERIORE + H_STATS_WD), 0);
    WINDOW *stats = newwin(H_STATS_WD, COLS, LINES - H_STATS_WD, 0);

    ///Inizializzazione colori
    init_pair(Sponda, COLOR_YELLOW, COLOR_YELLOW);
    init_pair(TaneBkgd, COLOR_BLACK, COLOR_GREEN);
    init_pair(Fiume, COLOR_GREEN, COLOR_CYAN);
    init_pair(Stats, COLOR_WHITE, COLOR_BLACK);

    init_color(CoccodrilloLine, 4, 196, 90);
    init_pair(CoccodrilloColor, COLOR_CYAN, CoccodrilloLine);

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


    ///Colorazione finestre
    wbkgd(spondaInferiore, COLOR_PAIR(Sponda));
    wbkgd(spondaSuperiore, COLOR_PAIR(Sponda));
    wbkgd(taneWnd, COLOR_PAIR(TaneBkgd));
    wbkgd(fiume, COLOR_PAIR(Fiume));
    wbkgd(stats, COLOR_PAIR(Stats));
    box(stats, ACS_VLINE, ACS_HLINE);
    

    //Variabili utili al funzionamento del gioco
    Entity temp, rana;
    int dirCorsie[N_CORSIE];
    int velCorsie[N_CORSIE] = {3, 2, 1, 4, 7, 4, 3, 1, 2, 3, 2};
    // int velCorsie[] = {3};
    int oldCrocX[N_COCCODRILLI_MAX] = {};
    bool roundOver, dead, gameOver = false, win = false, collisioneCoccodrilli = false, ranaSuCoccodrillo = false, granataSparata = false;
    int vite = N_VITE, points = 0, taneChiuse = 0, t, movOnCoccodrillo, idCoccodrillo = -1, nGranate = 0;
    time_t actual, start;
    

    //VARIABILI TEMPORANEE PER LAVORARE A CASO CHE POTREBBERO SERVIRE IN QUALCHE MODO, EVENTUALMENTE LE SPOSTIAMO DOPO
    int x = 0, p = 0, spari = 0;


    //Inizializzazione direzione corsie
    //dirCorsie[0] = rand()%2; /// 0 corrisponde ad andare verso sinistra (verrà poi modificato in -1), 1 verso destra
    dirCorsie[0] = 1;       /// metto questo valore per provare se le cose vanno bene, dopo lo togliamo 
    if(dirCorsie[0] == 0) dirCorsie[0] = -1;
    for (int i = 0; i < N_CORSIE; i++){
        if(i!=0) dirCorsie[i] = dirCorsie[i-1]*(-1);
    }

    //Inizializzazione tane
    Tana tane[N_TANE] = {0};
    for (int i = 0; i < N_TANE; i++){
        tane[i].yUp = 0;
        tane[i].yDown = H_TANE -1;
        tane[i].chiusa = false;
        if(i==0) tane[i].xLeft = DIST_TANA + 2;
        else tane[i].xLeft = tane[i-1].xRight + DIST_TANA + 1;
        tane[i].xRight = tane[i].xLeft + LUNGHEZZA_RANA -1;
    }
    

    //Inizializzazione processo rana
    pid_t pidRana = fork();
    if(pidRana == 0){
        movRana();
        exit(0);
    } else if(pidRana < 0){
        perror("Errore generazione processo Rana.\n");
        exit(1);
    }

    


    while(!gameOver && !win){
        roundOver = false;

        ///Creazione personaggi
    
        //Set posizione rana a inizio manche
        rana.xLeft = (COLS/2 - LUNGHEZZA_RANA/2);
        rana.xRight = rana.xLeft + LUNGHEZZA_RANA - 1;
        rana.yUp = LINES - 5;
        rana.yDown = rana.yUp + ALTEZZA_RANA - 1;
        write(piperana[1], &rana, sizeof(rana));
        

        //Inizializzazione processi coccodrillo
        pid_t pidCoccodrilli[N_COCCODRILLI_MAX] = {};
        Entity coccodrilli[N_COCCODRILLI_MAX] = {};
        int nCoccodrilliCorsia[N_CORSIE] = {};

        FILE *filex;
                


        for(int i = 0; i < N_COCCODRILLI_MAX; i++){
            
            pidCoccodrilli[i] = fork();
            

            if(pidCoccodrilli[i] == 0){
                filex = fopen("file.txt", "a");
                fprintf(filex, "Crocodile %d\n", getpid());
                fclose(filex);
                funCoccodrillo();
                exit(0);
            } else if(pidCoccodrilli[i] < 0){
                perror("Errore generazione processo Croc.\n");
                p++;
                exit(1);
            }
            coccodrilli[i].id = pidCoccodrilli[i];
            
            //Invio al coccodrillo informazioni sulla corsia in cui si trova
            Corsia msg;

            // msg.id = coccodrilli[i].id;  
            // msg.nCorsia = i%N_CORSIE;
            // msg.dir = dirCorsie[msg.nCorsia];
            // msg.speed = velCorsie[msg.nCorsia];

            // // msg.dir = (rand() % 2) ? 1 : -1;  // Direzione casuale
            // // msg.speed = 1;  // Velocità standard
            // // bool aux = true;
            // // for(int j = 0; j < N_CORSIE && aux; j++){
            // //     if(nCoccodrilliCorsia[j] < MAX_COCCODRILLI_CORSIA){
            // //         nCoccodrilliCorsia[j]++;
            // //         msg.nCorsia = j;
            // //         aux = false;
            // //     }
            // // }

            // // if(nCoccodrilliCorsia[i%N_CORSIE] < MAX_COCCODRILLI_CORSIA){
            // //     nCoccodrilliCorsia[i%N_CORSIE]++;
            // //     msg.nCorsia = i%N_CORSIE;
            // //     aux = false;
            // // }
            

            // write(pipecorsia[1], &msg, sizeof(msg));
            

            //Invia al coccodrillo la posizione della corsia in cui spawnare
            Start info;
            info.x = (COLS/MAX_COCCODRILLI_CORSIA)*(i%MAX_COCCODRILLI_CORSIA);
            info.y = LINES - (H_STATS_WD + H_SPONDA_INFERIORE) - 2*(i%N_CORSIE);
            info.id = coccodrilli[i].id;
            
            msg.id = coccodrilli[i].id;
            msg.nCorsia = (info.y - (H_STATS_WD + H_SPONDA_INFERIORE))/2;
            msg.dir = dirCorsie[msg.nCorsia];
            msg.speed = velCorsie[msg.nCorsia];

            if(write(pipecorsia[1], &msg, sizeof(msg)) == -1){
                perror("Errore scrittura pipe corsia");
            }
            if(write(pipestart[1], &info, sizeof(info)) == -1){
                perror("Errore scrittura pipe corsia");
            }
        }


        //Granate
        pid_t pidGranate[N_GRANATE];
        Entity granate[N_GRANATE];
        bool granataKilled[N_GRANATE] = {true};

        // Proiettili
        pid_t *pidProiettili;
        Entity *proiettili;
        bool *proiettiliKilled;
        int nProiettili = 0;


        
        time(&start);   //Tempo inizio manche

        while(!roundOver){

            //Pulizia di tutto lo schermo
            werase(taneWnd);
            werase(spondaInferiore);
            werase(spondaSuperiore);
            werase(fiume);
            werase(stats);
            box(stats, ACS_VLINE, ACS_HLINE);


            //Aggiornamento variabili
            dead = true;    //Fino a prova contraria, la rana è morta
            collisioneCoccodrilli = false;

    
            //Lettura dalla pipe di tutto il suo contenuto e aggiornamento di ogni entità presente
            while(read(pipefd[0], &temp, sizeof(temp)) > 0){
                if(temp.type == Rana){
                    rana = temp;
                    switch (rana.input){
                        case Movimento: {
                            idCoccodrillo = -1;  //Imposta l'id su cui la rana si trova su -1, controllerà successivamente se si trova ancora su un coccodrillo (e su quale)
                            break;
                        }
                        case Sparo: {
                            if(!granataSparata){
                                int aux = rana.corsia;
                                rana.corsia = 1;    
                                //Imposto temporaneamente il parametro corsia di rana a 1, in modo da poterlo utilizzare per dire alle due granate di doversi 
                                //spostare in due direzioni diverse
                                for (int i = 0; i < N_GRANATE; i++)
                                {
                                    pidGranate[i] = fork();
                                    if(pidGranate[i] == 0){
                                        movGranata();
                                        exit(0);
                                    } else if(pidGranate[i] < 0){
                                        perror("Errore generazione processo Granata.\n");
                                        exit(1);
                                    }
                                    granate[i].id = pidGranate[i];

                                    write(pipegranata[1], &(rana), sizeof(rana));
                                    if(rana.corsia == 1){   //Dopo che una granata ha preso la direzione 1 (verso destra) cambio la direzione per la seconda granata in -1
                                        rana.corsia = -1;
                                    }
                                    nGranate++;
                                    granataKilled[i] = false;
                                }
                                rana.corsia = aux;
                                granataSparata = true;

                            }
                            break;
                        }
                        default:
                            break;
                    }
                } else if(temp.type == Coccodrillo){
                    for (int i = 0; i < N_COCCODRILLI_MAX; i++){
                        if(temp.id == coccodrilli[i].id || coccodrilli[i].id == 0){
                            oldCrocX[i] = coccodrilli[i].xLeft;
                            coccodrilli[i] = temp;
                        }
                        if(coccodrilli[i].input == Sparo){
                            // nProiettili++;
                            // realloc(pidProiettili, nProiettili*sizeof(Entity));
                            // pidProiettili[nProiettili - 1] = fork();
                            // if(pidProiettili[nProiettili - 1] == 0){
                            //     movProiettile();
                            //     exit(0);
                            // } else if (pidProiettili[nProiettili - 1] < 0){
                            //     perror("Errore generazione processo proiettile");
                            //     exit(1);
                            // }
                            // realloc(proiettili, nProiettili*sizeof(Entity));
                            // proiettili[nProiettili - 1].id = pidProiettili[nProiettili - 1];

                            // int aux = coccodrilli[i].corsia;
                            // coccodrilli[i].corsia = dirCorsie[coccodrilli[i].corsia];
                            // write(pipeproiettile[1], &(coccodrilli[i]), sizeof(coccodrilli[i]));
                            // coccodrilli[i].corsia = aux;
                            // realloc(proiettiliKilled, nProiettili*sizeof(bool));
                            // proiettiliKilled[nProiettili - 1] = false;
                        }
                    }
                } else if(temp.type == Granata){
                    for (int i = 0; i < N_GRANATE; i++){
                        if(temp.id == granate[i].id || granate[i].id == 0){
                            granate[i] = temp;
                        }
                    }
                }
            }

            //Passaggio ai coccodrilli delle informazioni sulla corsia in cui si trovano
            for (int i = 0; i < N_COCCODRILLI_MAX; i++){
                
                Corsia corsia;
                corsia.id = coccodrilli[i].id;
                corsia.nCorsia = (coccodrilli[i].yDown - (H_TANE+H_SPONDA_SUPERIORE)) / 2;
                // corsia.nCorsia = i%N_CORSIE;

                // if(nCoccodrilliCorsia[i%N_CORSIE] < MAX_COCCODRILLI_CORSIA){
                //     nCoccodrilliCorsia[i%N_CORSIE]++;
                //     corsia.nCorsia = i%N_CORSIE;
                // }
                corsia.dir = dirCorsie[corsia.nCorsia]; // Direzione casuale
                corsia.speed = velCorsie[corsia.nCorsia]; // Velocità standard
                bool aux = true;
                // for(int j = 0; j < N_CORSIE && aux; j++){
                //     if(nCoccodrilliCorsia[j] < MAX_COCCODRILLI_CORSIA){
                //         nCoccodrilliCorsia[j]++;
                //         corsia.nCorsia = j;
                //         aux = false;
                //     }
                // }

                
                write(pipecorsia[1], &corsia, sizeof(corsia));

            }


            
    


            
            // mvwprintw(stats, 1, 1, "x1:%d, x2:%d, n:%d, sparo:%d, %d, %d", granate[0].xLeft, granate[1].xLeft, nGranate, granataSparata, granataKilled[0], granataKilled[1]); //Debug
            mvwprintw(stats, 1, 1, "x:%d, y:%d, bla:%d", rana.xLeft, rana.yUp, LINES-5); //Debug
            for (int i = 0; i < N_CORSIE; i++){
                mvwprintw(fiume, i*2, 1, "c:%d, n:%d", i, nCoccodrilliCorsia[i]); //Debug
            }
            

            // for (int i = 0; i < N_COCCODRILLI_MAX; i++) {
            //     mvwprintw(fiume, i+2, 1, "Croc %d - x:%d y:%d corsia:%d id:%d", i, coccodrilli[i].xLeft, coccodrilli[i].yUp, coccodrilli[i].corsia, coccodrilli[i].id);
            // }

            //Gestione collisione tra rana e coccodrilli
            if(idCoccodrillo == -1){
                for (int i = 0; i < N_COCCODRILLI_MAX && !collisioneCoccodrilli; i++){
                    if(rana.xLeft >= coccodrilli[i].xLeft && rana.xRight <= coccodrilli[i].xRight && rana.yUp == coccodrilli[i].yUp && rana.yDown == coccodrilli[i].yDown){
                        collisioneCoccodrilli = true;
                        dead = false;
                        idCoccodrillo = i;
                        movOnCoccodrillo = rana.xLeft - coccodrilli[i].xLeft;
                    } else{
                        idCoccodrillo = -1;
                    }
                }
            }

            if(idCoccodrillo != -1){
                rana.xLeft = coccodrilli[idCoccodrillo].xLeft + movOnCoccodrillo;
                rana.xRight = rana.xLeft + LUNGHEZZA_RANA - 1;

                if(rana.xLeft < 0 || rana.xRight > COLS){
                    dead = true;
                    roundOver = true;
                    idCoccodrillo = -1;
                }


                write(piperana[1], &rana, sizeof(rana));
            }

            

            bool entratoTana = false;
            //Gestione del funzionamento delle tane
            for (int i = 0; i < N_TANE; i++){
                if(rana.xLeft >= tane[i].xLeft && rana.xRight <= tane[i].xRight && rana.yUp == tane[i].yUp && rana.yDown == tane[i].yDown){
                    taneChiuse++;
                    roundOver = true;
                    dead = false;
                    if(tane[i].chiusa){
                        dead = true;        //Se la tana era già chiusa, la rana muore
                    } else {
                        tane[i].chiusa = true;
                        entratoTana = true;
                    }
                }
            }

            // Controllo collisione con il bordo verde sopra le tane
            if (rana.yUp < H_SPONDA_SUPERIORE && !entratoTana) {
                dead = true;
                roundOver = true;
            }


        

            // Controllo morte rana
            if(dead && rana.yDown < LINES-(H_SPONDA_INFERIORE + H_STATS_WD) && rana.yUp >= (H_TANE + H_SPONDA_SUPERIORE) && idCoccodrillo == -1){
                // roundOver = true;
                
                if(t == 0){     //Tempo scaduto
                    dead = true;
                    roundOver = true;
                }
            }


            // Controllo morte granata
            if(granataSparata){
                for (int i = 0; i < N_GRANATE; i++){
                    if((granate[i].xLeft < 0 || granate[i].xRight > COLS) && !granataKilled[i]){
                        kill(pidGranate[i], SIGKILL);
                        waitpid(pidGranate[i], NULL, 0);
                        nGranate--;
                        granataKilled[i] = true;
                    }
                    if(nGranate == 0){
                        granataSparata = false;
                    }
                }
            }


            

            
            //Stampa dei coccodrilli nella direzione corretta
            for (int i = 0; i < N_COCCODRILLI_MAX; i++){
                if (coccodrilli[i].yDown < LINES-(H_SPONDA_INFERIORE + H_STATS_WD) && coccodrilli[i].yUp >= (H_TANE + H_SPONDA_SUPERIORE)){
                    printCoccodrillo(coccodrilli[i], fiume, N_CORSIE, dirCorsie);
                }
            }

            //Stampa della rana
            if(rana.yDown<LINES-H_STATS_WD && rana.yUp >= LINES-(H_SPONDA_INFERIORE + H_STATS_WD)){
                printRana(rana, spondaInferiore, LINES-(H_SPONDA_INFERIORE + H_STATS_WD));
                
            } else if (rana.yDown < LINES-(H_SPONDA_INFERIORE + H_STATS_WD) && rana.yUp >= (H_TANE + H_SPONDA_SUPERIORE)){
                printRana(rana, fiume, (H_TANE + H_SPONDA_SUPERIORE));
                
            } else if (rana.yDown < (H_TANE + H_SPONDA_SUPERIORE) && rana.yUp >= H_TANE){
                printRana(rana, spondaSuperiore, H_TANE);
                
            } else {
                printRana(rana, taneWnd, 0);
            }

            //Stampa delle granate
            for (int i = 0; i < N_GRANATE; i++){
                if(granataSparata){
                    printGranata(granate[i], fiume);
                }
            }            

            for (int i = 0; i < nProiettili; i++){
                printProiettile(proiettili[i], fiume);
            }
            

            //Stampa delle tane
            printTane(N_TANE, tane, taneWnd);
            
            
            
    

            //Stampa statistiche
            time(&actual);
            t = MAX_DUR_MANCHE - (int)difftime(actual, start);
            // mvwprintw(stats, 1, 1, "Vite: %d - Tempo rimanente: %d - Tane chiuse: %d - Punti: %d", vite, t, taneChiuse, points);


            //Aggiornamento di tutte le finestre
            {
                wrefresh(taneWnd);
                wrefresh(spondaSuperiore);
                wrefresh(fiume);
                wrefresh(spondaInferiore);
                wrefresh(stats);
            }
            
            //Ricolorazione delle finestre
            {
                wbkgd(spondaInferiore, COLOR_PAIR(Sponda));
                wbkgd(spondaSuperiore, COLOR_PAIR(Sponda));
                wbkgd(taneWnd, COLOR_PAIR(TaneBkgd));
                wbkgd(fiume, COLOR_PAIR(Fiume));
                wbkgd(stats, COLOR_PAIR(Stats));
                box(stats, ACS_VLINE, ACS_HLINE);
            }
    
        }

        //Aggiornamento dati partita
        if(dead){
            vite--;
            points += LOSS_POINTS;
        } else {
            points += WIN_MANCHE_POINTS;
            points += t*TEMPO_RESTANTE_MULTIPLIER;
        }

        roundOver = false;


        //kill(pidRana, SIGKILL);
        //waitpid(pidRana, NULL, 0);
        for (int i = 0; i < N_COCCODRILLI_MAX; i++){
            kill(pidCoccodrilli[i], SIGKILL);
            waitpid(pidCoccodrilli[i], NULL, 0);
        }
        
        //Controllo delle condizioni di fine gioco
        if(vite == 0){
            gameOver = true;
        } else if(taneChiuse == N_TANE){
            //win = true;
        }
        

    }

}