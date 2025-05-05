#include "tane.h"

void printTane(int numTane, Tana *tane, WINDOW *finestra){
    
    for (int i = 0; i < numTane; i++)
    {
        if(tane[i].chiusa){
            //Aggiungere colore per indicare la tana chiusa (presumibilmente grigio)
            wattron(finestra, COLOR_PAIR(TaneClosed));
        } else {
            wattron(finestra, COLOR_PAIR(Tane));    //Colore da cambiare, pensavo a un marrone
        }
        for (int j = 0; j < LUNGHEZZA_RANA; j++){
            mvwprintw(finestra, tane[i].yUp, tane[i].xLeft + j, " ");
            mvwprintw(finestra, tane[i].yUp + 1, tane[i].xLeft + j, " ");
        }
        wattroff(finestra, COLOR_PAIR(Tane));
        wattroff(finestra, COLOR_PAIR(TaneClosed));
    }
    
}