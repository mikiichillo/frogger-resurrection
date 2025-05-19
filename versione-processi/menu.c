#include "menu.h"

int menu(){
    int scelta = Play, c;
    bool check = true;

    cbreak();
    noecho();
    keypad(stdscr, true);
    nodelay(stdscr, true);



    while (check){
        werase(stdscr);
        box(stdscr, ACS_VLINE, ACS_HLINE);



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
                mvwprintw(stdscr, LINES/2 + 2*i, 25, "> %s <", string);
            }else{
                mvwprintw(stdscr, LINES/2 + 2*i, 25, "%s", string);
            }
        }
        
        
        wrefresh(stdscr);
        // wbkgd(stdscr, );

        usleep(10000);
    }

    keypad(stdscr, false);
    
    return scelta;
}