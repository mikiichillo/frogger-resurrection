#include "librerie.h"
#include "entities.h"
#include "rana.h"
#include "coccodrillo.h"
#include "tane.h"
#include "granata.h"
#include "proiettile.h"
#include "menu.h"
#include "macro.h"
#include "thread_sync.h"

void gioco();

int main(){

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
        int vite = N_VITE, points = 0, taneChiuse = 0, t, tP = 0, totalPause = 0,  movOnCoccodrillo, nGranate = 0;
        int idCoccodrillo = -1;
        time_t actual, start, pauseStart, pauseEnd;

        FILE *fp;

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

            if(i==0) 
                tane[i].xLeft = DIST_TANA + 2;
            else 
                tane[i].xLeft = tane[i-1].xRight + DIST_TANA + 1;

            tane[i].xRight = tane[i].xLeft + LUNGHEZZA_RANA -1;
        }
        

        initializeSync(); // Inizializza i semafori e mutex per la sincronizzazione dei thread


        // Inizializzazione thread rana
        pthread_t threadRana;
        killRana = false;
        if(pthread_create(&threadRana, NULL, movRana, NULL) != 0){
            perror("Errore generazione thread Rana.\n");
            exit(1);
        }
        rana.id = threadRana;
        
        while(!gameOver && !win && !quit){
            roundOver = false;
            
            // Creazione personaggi
            ranaIsDead = false;
        
            // Set posizione rana a inizio manche
            rana.xLeft = (COLS/2 - LUNGHEZZA_RANA/2);
            rana.xRight = rana.xLeft + LUNGHEZZA_RANA - 1;
            rana.yUp = LINES - 5;
            rana.yDown = rana.yUp + ALTEZZA_RANA - 1;
            
            // Aggiornamento del thread rana
            startManche = true;
            ranaIn(rana);

            

            // Inizializzazione threads coccodrilli
            pthread_t threadCoccodrilli[N_COCCODRILLI_MAX] = {};
            Entity coccodrilli[N_COCCODRILLI_MAX] = {};
            int nCoccodrilliCorsia[N_CORSIE] = {};
            for(int i = 0; i < N_CORSIE; i++){
                nCoccodrilliCorsia[i] = 0; // Inizializzo il numero di coccodrilli per corsia a 0
            }

            // Informazioni da trasfeire ai coccodrilli riguardo la corsia in cui si trovano e la posizione di partenza
            Corsia msg[N_COCCODRILLI_MAX] = {}; 

            for(int i = 0; i < N_COCCODRILLI_MAX; i++){
                // Invio al coccodrillo informazioni sulla corsia in cui si trova
                msg[i].nCorsia = i%N_CORSIE;
                msg[i].dir = dirCorsie[msg[i].nCorsia];
                msg[i].speed = velCorsie[msg[i].nCorsia];
                
                if (msg[i].dir == 1){
                    msg[i].xStart = 0 + (COLS/3)*nCoccodrilliCorsia[i%N_CORSIE];
                } else {
                    msg[i].xStart = COLS - LUNGHEZZA_COCCODRILLO - (COLS/3)*nCoccodrilliCorsia[i%N_CORSIE];
                }
                msg[i].yStart = (H_TANE + H_SPONDA_SUPERIORE) + (i%N_CORSIE)*2;

                if(pthread_create(&threadCoccodrilli[i], NULL, movCoccodrillo, &msg[i]) != 0){
                    perror("Errore generazione thread Coccodrillo.\n");
                    exit(1);
                }
                
                coccodrilli[i].id = threadCoccodrilli[i];
                nCoccodrilliCorsia[i%N_CORSIE]++;
            }

            // Granate
            pthread_t threadGranate[N_GRANATE];
            Entity granate[N_GRANATE];
            bool granataKilled[N_GRANATE];
            for(int i = 0; i < N_GRANATE; i++){
                granataKilled[i] = true; // Aiuta a gestire la creazione e distruzione delle granate
            }

            // Proiettili
            pthread_t threadProiettili[MAX_PROIETTILI]; 
            Entity proiettili[MAX_PROIETTILI];
            Entity proiettiliSpawn[MAX_PROIETTILI]; // Posizione di partenza dei proiettili, che verrà poi modificata in base alla corsia del coccodrillo che ha sparato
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
                
                
                temp = bufferOut(); // Lettura di un elemento dal buffer
                
                if(temp.type == Rana){
                    rana = temp;
                    switch (rana.input){
                        case None:
                            break;
                        case Movimento: {
                            idCoccodrillo = -1;  //Imposta l'id su cui la rana si trova su -1, controllerà successivamente se si trova ancora su un coccodrillo (e su quale)
                            break;
                        }
                        case Sparo: {
                            if(!granataSparata){
                                Entity aux[N_GRANATE];
                                for(int i = 0; i < N_GRANATE; i++){
                                    aux[i] = rana;
                                }
                                aux[0].corsia = 1;   
                                aux[1].corsia = -1;

                                // Imposto temporaneamente il parametro corsia di rana a 1, in modo da poterlo utilizzare per dire alle due granate di doversi spostare in due direzioni diverse
                                for (int i = 0; i < N_GRANATE; i++){
                                    if(pthread_create(&threadGranate[i], NULL, movGranata, &aux[i]) != 0){
                                        perror("Errore generazione processo Granata.\n");
                                        exit(1);
                                    }
                                    granate[i].id = threadGranate[i];

                                    nGranate++;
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
                        if(pthread_equal(temp.id, coccodrilli[i].id)){
                            coccodrilli[i] = temp;
                            switch (coccodrilli[i].input){
                                case Sparo: {
                                    // Controllo se il coccodrillo ha sparato un proiettile
                                    bool sparo = false;
                                    if(nProiettili < MAX_PROIETTILI){
                                        for (int j = 0; j < MAX_PROIETTILI && !sparo; j++){

                                            if(proiettiliKilled[j]){
                                                proiettiliSpawn[j] = coccodrilli[i];
                                                int aux = proiettiliSpawn[j].corsia;
                                                proiettiliSpawn[j].corsia = dirCorsie[proiettiliSpawn[j].corsia];   //Imposto temporaneamente il parametro corsia al valore della direzione della corsia corrispondente, in modo da poterlo utilizzare per dire al proiettile in che direzione muoversi
                                                nProiettili++;
                                                sparo = true;
                                                
                                                if(pthread_create(&threadProiettili[j], NULL, movProiettile, &proiettiliSpawn[j]) != 0){
                                                    perror("Errore generazione thread Proiettile.\n");
                                                    exit(1);
                                                }

                                                proiettili[j].id = threadProiettili[j];
                                                proiettiliSpawn[j].id = -1;
                                                // L'id di proiettiliSpawn viene impostato a -1 in modo che il thread proiettile non venga subito aggiornato, in quanto il proiettile è stato appena creato e non ha ancora una posizione valida
                                                proiettiliKilled[j] = false;
                                            }

                                        }
                                    }
                                    break;
                                }
                            }
                        }
                    }
                } else if(temp.type == Granata){
                    for (int i = 0; i < N_GRANATE; i++){
                        if(pthread_equal(temp.id, granate[i].id)){
                            granate[i] = temp;
                        }
                    }
                } else if(temp.type == Proiettile){
                    for (int i = 0; i < MAX_PROIETTILI; i++){
                        if(pthread_equal(temp.id, proiettili[i].id)){
                            proiettili[i] = temp;
                            proiettiliSpawn[i].id = 0;
                            // Una volta che il proiettile è stato aggiornato la prima volta, aggiorno l'id di proiettiliSpawn per far capire al resto del programma che può iniziare a fare i controlli sulla posizione del proiettile
                        }
                    }
                }
                

                // Gestione della pausa
                if(rana.input == Pausa){
                    // Inizio pausa
                    time(&pauseStart);
                    
                    pthread_mutex_lock(&mutex);
                    pausaOn = true;  // Imposto la pausa come attiva
                    pthread_mutex_unlock(&mutex);
                    
                    // Attesa della ripresa della pausa
                    if (pausa() == ESCAPE){
                        quit = true; endGame = true; gameOver = true; roundOver = true;
                    }
                    rana.input = None;
                    
                    // Fine pausa
                    pthread_mutex_lock(&mutex);
                    pausaOn = false;

                    pthread_cond_broadcast(&cond);  // Notifica a tutti i thread in attesa che la pausa è finita
                    pthread_mutex_unlock(&mutex);

                    time(&pauseEnd);
                    start += pauseEnd - pauseStart; // Aggiorno il tempo di inizio manche con il tempo trascorso in pausa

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
                if(idCoccodrillo != -1 && !ranaOnCrocBool){
                    // La rana è su un coccodrillo, aggiorno la sua posizione
                    rana.xLeft = coccodrilli[idCoccodrillo].xLeft + movOnCoccodrillo;
                    rana.xRight = rana.xLeft + LUNGHEZZA_RANA - 1;
                    rana.yUp = coccodrilli[idCoccodrillo].yUp;
                    rana.yDown = rana.yUp + ALTEZZA_RANA - 1;

                    if(rana.xLeft < 0 || rana.xRight > COLS){   // Se la rana esce dallo schermo, muore
                        dead = true;
                        roundOver = true;
                        idCoccodrillo = -1;
                    } else {
                        // Se la rana è su un coccodrillo, informo il thread della rana
                        ranaIn(rana);
                        ranaOnCrocBool = true;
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
                                
                                // Terminazione thread granata
                                if(pthread_cancel(threadGranate[i]) != 0){
                                    perror("Errore uccisione granata in partita");
                                    exit(1);
                                }
                                // Attesa della terminazione thread granata
                                if(pthread_join(threadGranate[i], NULL) != 0){
                                    perror("Errore join granata");
                                    exit(1);
                                }

                                // Terminazione thread proiettile
                                if(pthread_cancel(threadProiettili[i])!= 0){
                                    perror("Errore uccisione proiettile in partita");
                                    exit(1);
                                }
                                // Attesa della terminazione thread proiettile
                                if(pthread_join(threadProiettili[i], NULL)!= 0){
                                    perror("Errore join proiettile bordo");
                                    exit(1);
                                }

                                beep();

                                granataKilled[i] = true;
                                proiettiliKilled[j] = true;

                                proiettiliSpawn[j].id = -1; // Imposto l'id del proiettile a -1 per indicare che è stato rimosso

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
                            if(pthread_cancel(threadGranate[i]) != 0){
                                perror("Errore uccisione granata bordo");
                                exit(1);
                            }
                            // Attesa della terminazione thread granata
                            if(pthread_join(threadGranate[i], NULL) != 0){
                                perror("Errore join granata");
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
                        if((proiettili[i].xLeft < 0 || proiettili[i].xRight > COLS) && !proiettiliKilled[i] && proiettiliSpawn[i].id != -1){
                            // Se il proiettile è fuori dallo schermo, viene ucciso e rimosso
                            if(pthread_cancel(threadProiettili[i])!= 0){
                                perror("Errore uccisione proiettile bordo");
                                exit(1);
                            }
                            // Attesa della terminazione thread proiettile
                            if(pthread_join(threadProiettili[i], NULL)!= 0){
                                perror("Errore join proiettile bordo");
                                exit(1);
                            }
                            proiettiliKilled[i] = true;
                            proiettiliSpawn[i].id = -1; // Imposto l'id del proiettile a -1 per indicare che è stato rimosso
                            nProiettili--;
                        }
                    }
                }



                // Controllo collisione tra rana e proiettili
                for (int i = 0; i < MAX_PROIETTILI; i++){
                    if(!proiettiliKilled[i] &&
                        (proiettili[i].xLeft >= rana.xLeft && proiettili[i].xLeft <= rana.xRight) && 
                        (proiettili[i].yUp  >= rana.yUp - (H_SPONDA_SUPERIORE+H_TANE) && proiettili[i].yUp <= rana.yDown - (H_SPONDA_SUPERIORE+H_TANE))){
                        
                        dead = true;
                        roundOver = true;
                        idCoccodrillo = -1;
                    }
                }
                
                
                // Stampa dei coccodrilli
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
                
                // Stampa delle tane
                printTane(N_TANE, tane, taneWnd);
                
        
                // Calcolo del tempo rimanente
                time(&actual);
                t = MAX_DUR_MANCHE + totalPause - (int)difftime(actual, start);

                // Stampa delle statistiche
                mvwprintw(stats, 1, 1, "Vite: %d - Tempo rimanente: %d - Tane chiuse: %d - Punti: %d", vite, t, taneChiuse, points);


                for (int i = 0; i < MAX_PROIETTILI; i++)
                {
                    // mvwprintw(stats, 1, 1+i*2, "%d", proiettiliKilled[i]);
                }
                

                // Controllo morte rana
                if((dead && rana.yDown < LINES-(H_SPONDA_INFERIORE + H_STATS_WD) && rana.yUp >= (H_TANE + H_SPONDA_SUPERIORE) && idCoccodrillo == -1) || t == 0){
                    dead = true;    // Linea aggiunta per il caso in cui il tempo si esaurisca ma la rana non sia morta
                    roundOver = true;
                    ranaOnCrocBool = false;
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

            
            // Terminazione dei coccodrilli
            for (int i = 0; i < N_COCCODRILLI_MAX; i++){
                // Terminazione del thread coccodrillo
                if(pthread_cancel(coccodrilli[i].id) != 0){
                    perror("Errore uccisione coccodrillo");
                    exit(1);
                }
                // Attesa della terminazione del thread coccodrillo
                if(pthread_join(coccodrilli[i].id, NULL) != 0){
                    perror("Errore join coccodrillo");
                    exit(1);
                }
            }
            
            // Terminazione delle granate
            if(granataSparata){
                for (int i = 0; i < N_GRANATE; i++){
                    if(granataKilled[i] == false){
                        // Terminazione del thread granata
                        if(pthread_cancel(threadGranate[i]) != 0){
                            perror("Errore uccisione granata in partita");
                            exit(1);
                        }
                        // Attesa della terminazione del thread granata
                        if(pthread_join(threadGranate[i], NULL) != 0){
                            perror("Errore join granata");
                            exit(1);
                        }
                        granataKilled[i] = true;
                        nGranate--;
                    }
                }
                granataSparata = false;
            }
            // Terminazione dei proiettili
            for (int i = 0; i < MAX_PROIETTILI; i++){
                if(!proiettiliKilled[i]){
                    // Terminazione del thread proiettile
                    if(pthread_cancel(threadProiettili[i])!= 0){
                        perror("Errore uccisione proiettile in partita");
                        exit(1);
                    }
                    // Attesa della terminazione del thread proiettile
                    if(pthread_join(threadProiettili[i], NULL)!= 0){
                        perror("Errore join proiettile bordo");
                        exit(1);
                    }
                    proiettiliKilled[i] = true;
                    proiettiliSpawn[i].id = -1; // Imposto l'id del proiettile a -1 per indicare che è stato rimosso
                    nProiettili--;
                }
            }
            
            ranaIsDead = true;


            // Aggiornamento dati partita
            if(dead){
                vite--;
                points += LOSS_POINTS;
            } else {
                points += WIN_MANCHE_POINTS;
                points += t*TEMPO_RESTANTE_MULTIPLIER;
            }

            roundOver = false;

            // Controllo delle condizioni di fine gioco
            if(vite == 0){
                gameOver = true;
                killRana = true;
            } else if(taneChiuse == N_TANE){
                win = true;
                killRana = true;
            }

        }

        // Terminazione del thread rana
        if(pthread_cancel(rana.id) != 0){
            perror("Errore uccisione rana");
            exit(1);
        }
        // Attesa della terminazione del thread rana
        if(pthread_join(threadRana, NULL) != 0){
            perror("Errore join rana");
            exit(1);
        }

        destroySync(); // Distrugge i semafori e mutex utilizzati per la sincronizzazione dei thread
        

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
            
            // Controllo se il gioco è finito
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
            
            usleep(100000); // Breve attesa per mostrare il messaggio finale

            // Mostra il messaggio finale una sola volta e attende il tasto 'q' o 'r'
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

