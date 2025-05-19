#include "rana.h"

void pausa() {
    int ch;
    int row, col;
    getmaxyx(stdscr, row, col);
    
    const char *msg = "Gioco in pausa. Premi 'P' per continuare...";
    int msg_len = strlen(msg);
    int msg_row = row / 2;
    int msg_col = (col - msg_len) / 2;
    
    // Crea una nuova finestra larga quanto il messaggio, posizionata al centro
    WINDOW *pause_win = newwin(1, msg_len, msg_row, msg_col);
    
    // Visualizza il messaggio in grassetto nella finestra
    wattron(pause_win, A_BOLD);
    mvwprintw(pause_win, 0, 0, "%s", msg);
    wattroff(pause_win, A_BOLD);
    wrefresh(pause_win);
    
    // Imposta l'input in modalità bloccante per attendere la pressione del tasto
    nodelay(stdscr, FALSE);
    
    while ((ch = getch()) != 'P' && ch != 'p') {
        // Rimani in attesa che venga premuto 'P' o 'p'
    }
    
    // Elimina la finestra della pausa: questo la rimuove dallo schermo
    delwin(pause_win);
    
    // Forza il ridisegno dell'area sottostante
    touchwin(stdscr);
    refresh();
    
    nodelay(stdscr, TRUE);
}



void movRana(){
    Entity rana = {(COLS/2 - LUNGHEZZA_RANA/2), rana.xLeft+LUNGHEZZA_RANA-1, LINES - 5, rana.yUp+ALTEZZA_RANA-1, 0, getpid(), None, Rana}, temp;
    int c, dir = 0, speed = 0;
    int x, y;

    cbreak();
    noecho();
    keypad(stdscr, true);
    nodelay(stdscr, true);

    if(write(pipefd[1], &rana, sizeof(rana))== -1){
        perror("Errore scrittura pipe rana");
    }

    while(1) {
        if(rana.input != Pausa)
            rana.input = None;
        
        // Lettura eventuale aggiornamento posizione dal padre
        Entity nuovaRana;
        if (read(piperana[0], &nuovaRana, sizeof(nuovaRana)) > 0) {
            rana.xLeft = nuovaRana.xLeft;
            rana.xRight = rana.xLeft + LUNGHEZZA_RANA - 1;
            rana.yUp = nuovaRana.yUp;
            rana.yDown = rana.yUp + ALTEZZA_RANA - 1;
        }
        
        
        c = (int)getch();
        switch(c) {
            case KEY_UP:  if(rana.input!=Pausa && rana.yUp-ALTEZZA_RANA >= 0){rana.yUp -= ALTEZZA_RANA; rana.yDown -= ALTEZZA_RANA; rana.input = Movimento;} break;         //La rana salta in avanti e indietro di 2 caselle
            case KEY_DOWN: if(rana.input!=Pausa && rana.yDown+ALTEZZA_RANA < LINES - H_STATS_WD){rana.yUp += ALTEZZA_RANA; rana.yDown += ALTEZZA_RANA; rana.input = Movimento;} break;
            case KEY_LEFT:  if(rana.input!=Pausa && rana.xLeft-MOVIMENTO_LATERALE_RANA >= 0){rana.xLeft -= MOVIMENTO_LATERALE_RANA; rana.xRight -= MOVIMENTO_LATERALE_RANA; rana.input = Movimento;} break;       //Si sposta di lato di una sola casella
            case KEY_RIGHT:  if(rana.input!=Pausa && rana.xRight+MOVIMENTO_LATERALE_RANA < COLS){rana.xLeft += MOVIMENTO_LATERALE_RANA; rana.xRight += MOVIMENTO_LATERALE_RANA; rana.input = Movimento;} break;
            case SPARO: rana.input = Sparo; break; //Caso con la barra spaziatrice, per sparare le bombe
            case PAUSA:  // oppure 'P'
                // Chiamata alla funzione di pausa
                // pausa();
                // Dopo la pausa, puoi decidere se riprendere su Movimento oppure
                // gestire diversamente l'input della rana
                if(rana.input != Pausa)
                    rana.input = Pausa;
                else
                    rana.input = None; 
                break;
        }

        rana.corsia = (rana.yDown - H_STATS_WD - 1) / 2;
        
        if(write(pipefd[1], &rana, sizeof(rana))== -1){
            perror("Errore scrittura pipe rana");
        }
        
        usleep(1);
    }

}

void printRana(Entity rana, WINDOW *finestra, int distance){
    wattron(finestra, COLOR_PAIR(RanaColor));
    mvwprintw(finestra, rana.yUp - (distance), rana.xLeft, SPRITE_RANA_UPPER);
    mvwprintw(finestra, rana.yUp + 1 - (distance), rana.xLeft, SPRITE_RANA_LOWER);
    wattroff(finestra, COLOR_PAIR(RanaColor));
}