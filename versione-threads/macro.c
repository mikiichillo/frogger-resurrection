#include "macro.h"

sem_t semLiberi, semOccupati;

Entity buffer[N_THREADS];
int in = 0, out = 0;
pthread_mutex_t mutex;

void bufferIn(Entity aux) {
    sem_wait(&semLiberi);        // Aspetta che ci sia spazio nel buffer
    pthread_mutex_lock(&mutex);  // Accesso esclusivo al buffer

    buffer[in] = aux;           // Inserisci l'elemento nel buffer
    in = (in + 1) % N_THREADS;  // Incrementa l'indice circolare

    pthread_mutex_unlock(&mutex); // Rilascia il mutex
    sem_post(&semOccupati);      // Incrementa il contatore di elementi occupati
}
Entity bufferOut() {
    sem_wait(&semOccupati);      // Aspetta che ci sia almeno un elemento nel buffer
    pthread_mutex_lock(&mutex);  // Accesso esclusivo al buffer

    Entity item = buffer[out]; // Rimuovi l'elemento dal buffer
    out = (out + 1) % N_THREADS; // Incrementa l'indice circolare

    pthread_mutex_unlock(&mutex); // Rilascia il mutex
    sem_post(&semLiberi);        // Incrementa il contatore di slot liberi
    return item;
}