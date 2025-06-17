#include "proiettile.h"

void movProiettile(Entity spawn){
    Entity proiettile = {0, 0, 0, 0, 0, getpid(), None, Proiettile};
    int dir = 1;

    proiettile.yDown = proiettile.yUp = spawn.yUp - (H_SPONDA_SUPERIORE + H_TANE);  // Imposta la posizione verticale del proiettile in base alla posizione del coccodrillo

    proiettile.corsia = (proiettile.yDown - H_STATS_WD - 1) / 2;
    dir = spawn.corsia; // Ottiene la direzione della corsia dal coccodrillo che ha sparato il proiettile (che viene utilizzata per determinare la direzione del proiettile)

    // In base alla direzione della corsia, imposta la posizione orizzontale del proiettile
    if(dir == 1){
        proiettile.xLeft = proiettile.xRight = spawn.xRight;
    } else if(dir == -1){
        proiettile.xRight = proiettile.xLeft = spawn.xLeft;
    }

    if(write(pipefd[1], &proiettile, sizeof(proiettile)) == -1){
        perror("Errore scrittura pipe proiettile");
    }
    
    proiettile.input = Movimento;

    while(1){
        // Sposta il proiettile in base alla direzione della corsia
        proiettile.xLeft += dir;
        proiettile.xRight += dir;

        // Inserisco il proiettile nella pipe
        if(write(pipefd[1], &proiettile, sizeof(proiettile)) == -1){
            perror("Errore scrittura pipe proiettile");
        }
        usleep(75000);
    }
}

void printProiettile(Entity proiettile, WINDOW *finestra){
    wattron(finestra, COLOR_PAIR(ProiettileColor));
    mvwprintw(finestra, proiettile.yUp, proiettile.xLeft, SPRITE_PROIETTILE);
    wattroff(finestra, COLOR_PAIR(ProiettileColor));
}