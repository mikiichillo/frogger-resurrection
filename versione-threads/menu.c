#include "menu.h"

int menu(){

    start_color();

    int scelta = Play, c;
    bool check = true;

    cbreak();
    noecho();
    keypad(stdscr, true);
    nodelay(stdscr, true);

    init_pair(TitleColor, COLOR_GREEN, COLOR_BLACK);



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

        //Stampa del titolo
        wattron(stdscr, COLOR_PAIR(TitleColor));
        for (int i = 0; i < righe; i++) {
            mvwprintw(stdscr, i + 2, 10, "%s", ascii[i]);  // Riga + colonna per padding
        }
        wattroff(stdscr, COLOR_PAIR(TitleColor));


        c = (int)getch();
        switch(c) {
            case KEY_UP:  if(scelta - 1 >= Play){scelta--;} else {scelta = Exit;} break;         
            case KEY_DOWN: if(scelta + 1 <= Exit){scelta++;} else {scelta = Play;} break;
            case '\n': if(scelta >= Play && scelta <= Exit){check = false;} break;
            default: break;
        }


        //Stampa del menu
        char *string;
        for (int i = 0; i <= Exit; i++)
        {
            switch(i){
                case Play:
                    string = "Gioca";
                    break;
                case Comandi:
                    string = "Comandi";
                    break;
                case Crediti:
                    string = "Crediti";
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

void comandi(){
    start_color();

    werase(stdscr);
    wrefresh(stdscr);

    box(stdscr, ACS_VLINE, ACS_HLINE);

        const char *ascii[] = {
            "Comandi:",
            "- Movimento: Frecce direzionali",
            "- Sparo granate: Barra spaziatrice",
            "- Pausa: Tasto P",
            "- Fine partita: Tasto ESC",
            "",
            "Regole del gioco:",
            "",
            "L'obiettivo del gioco consiste nel condurre la rana",
            "all'interno delle cinque tane.",
            "Per farlo, la rana deve attraversare un fiume pieno",
            "di insidie, evitando di far scadere il tempo.",
            "La rana dovrà utilizzare i coccodrilli che si spostano",
            "nel fiume come \"zattere\", stando attenta a non",
            "annegare in acqua.",
            "I coccodrilli, di tanto in tanto, spareranno dalla loro",
            "bocca dei proiettili, che possono uccidere la rana.",
            "Tuttavia, la rana può difendersi utilizzando delle granate",
            "che, scontrandosi con i proiettili, li distruggeranno."
        };

        int righe = sizeof(ascii) / sizeof(ascii[0]);

        //Stampa del titolo
        for (int i = 0; i < righe; i++) {
            mvwprintw(stdscr, i + 4, 11, "%s", ascii[i]);  // Riga + colonna per padding
        }

        mvwprintw(stdscr, LINES - 5, COLS/2 - 13, "> Premi ENTER per uscire <");


    wrefresh(stdscr);
    int c;
    do
    {
        c = (int)getch();
    } while (c != '\n');
    
}

void crediti(){
    start_color();

    werase(stdscr);
    wrefresh(stdscr);

    box(stdscr, ACS_VLINE, ACS_HLINE);

        const char *ascii[] = {
            "Sviluppato da:",
            "",
            "- Chillotti Michele (60/61/66441)",
            "- Serra Diego (60/61/66505)",
            "",
            "Il progetto è stato realizzato per il corso di Sistemi Operativi",
            "per l'Università degli Studi di Cagliari",
            "",
            "",
            "",
            "Frogger Resurrection - v.1.0.0"
        };

        int righe = sizeof(ascii) / sizeof(ascii[0]);

        // Stampa del titolo
        for (int i = 0; i < righe; i++) {
            mvwprintw(stdscr, i + 4, 11, "%s", ascii[i]);  // Riga + colonna per padding
        }

        mvwprintw(stdscr, LINES - 5, COLS/2 - 13, "> Premi ENTER per uscire <");


    wrefresh(stdscr);
    int c;
    do
    {
        c = (int)getch();
    } while (c != '\n');
}


int pausa(){
    start_color();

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

    // wbkgd(pause_win, COLOR_PAIR(EndBkgd)); // Imposta lo sfondo della finestra di pausa
    wrefresh(pause_win);

    int c;
    do{
        c = getch();
    } while(c != PAUSA && c != ESCAPE);

    delwin(pause_win);
    return c;
}