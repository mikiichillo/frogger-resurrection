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