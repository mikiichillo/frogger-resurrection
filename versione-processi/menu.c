#include "menu.h"

int menu(){

    start_color();

    int scelta = Play, c;
    bool check = true;

    cbreak();
    noecho();
    keypad(stdscr, true);
    nodelay(stdscr, true);

    init_pair(26, COLOR_GREEN, COLOR_BLACK);



    while (check){
        werase(stdscr);
        box(stdscr, ACS_VLINE, ACS_HLINE);

        const char *ascii[] = {
            " ___                                               ",
            "(  _`\\                                              ",
            "| (_(__ __  _     __    __    __  _ __             ",
            "|  _)( '__/'_`\\ /'_ `\\/'_ `\\/'__`( '__)            ",
            "| |  | | ( (_) ( (_) ( (_) (  ___| |               ",
            "(_)  (_) `\\___/`\\__  `\\__  `\\____(_)               ",
            " ___            ( )_) ( )_) |                _     ",
            "|  _`\\           \\___/'\\___/'               ( )_ _ ",
            "| (_) )  __   ___ _   _ _ __ _ __  __    ___| ,_(_)  _    ___  ",
            "| ,  / /'__`/',__( ) ( ( '__( '__/'__`\\/'___| | | |/'_`\\/' _ `\\",
            "| |\\ \\(  ___\\__, | (_) | |  | | (  ___( (___| |_| ( (_) | ( ) |",
            "(_) (_`\\____(____`\\___/(_)  (_) `\\____`\\____`\\__(_`\\___/(_) (_)"
        };

        int righe = sizeof(ascii) / sizeof(ascii[0]);

        wattron(stdscr, COLOR_PAIR(26));
        for (int i = 0; i < righe; i++) {
            mvwprintw(stdscr, i + 2, 10, "%s", ascii[i]);  // Riga + colonna per padding
        }
        wattroff(stdscr, COLOR_PAIR(26));



        c = (int)getch();
        switch(c) {
            case KEY_UP:  if(scelta - 1 >= Play){scelta--;} break;         
            case KEY_DOWN: if(scelta + 1 <= Exit){scelta++;} break;
            case '\n': if(scelta >= Play && scelta <= Exit){check = false;} break;
            default: break;
        }

        //Stampa del titolo

        //Stampa del menu
        char *string;
        for (int i = 0; i <= Exit; i++)
        {
            switch(i){
                case Play:
                    string = "Gioca";
                    break;
                case Exit:
                    string = "Esci";
                    break;
            }
            if(scelta == i){
                mvwprintw(stdscr, LINES/2 + 5 + 2*i, 25, "> %s <", string);
            }else{
                mvwprintw(stdscr, LINES/2 + 5 + 2*i, 25, "%s", string);
            }
        }
        
        
        wrefresh(stdscr);
        // wbkgd(stdscr, );

        usleep(10000);
    }

    keypad(stdscr, false);
    
    return scelta;
}

int pausa(){
    const char *msg[N_RIGHE] = {"Gioco in pausa. Premi 'P' per continuare...\n",
        "Premi 'ESC' per uscire..."};
    int msg_len = strlen(msg[0]);

    // Crea una nuova finestra larga quanto il messaggio, posizionata al centro
    WINDOW *pause_win = newwin(2, msg_len, LINES / 2, 20);

    // Visualizza il messaggio in grassetto nella finestra
    wattron(pause_win, A_BOLD);
    for (int i = 0; i < N_RIGHE; i++)
    {
        mvwprintw(pause_win, i, 0, "%s", msg[i]);
    }
    wattroff(pause_win, A_BOLD);
    wrefresh(pause_win);

    int c;
    do{
        c = getch();
    } while(c != PAUSA && c != ESCAPE);

    delwin(pause_win);
    return c;
}