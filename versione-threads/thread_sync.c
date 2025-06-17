#include "thread_sync.h"

sem_t semLiberi, semOccupati, semRanaLibero, semRanaOccupato;
pthread_mutex_t mutex, mutexRana;
pthread_cond_t cond;

Entity buffer[N_THREADS], ranaOnCroc;
int in, out;
bool ranaOnCrocBool = false, startManche = false, pausaOn = false, killRana = false, ranaIsDead = false;

void initializeSync(){
    // Inizializzazione mutex
    pthread_mutex_init(&mutex, NULL);
    pthread_mutex_init(&mutexRana, NULL);
    
    // Inizializzazione semafori
    sem_init(&semLiberi, 0, N_THREADS);
    sem_init(&semOccupati, 0, 0);
    sem_init(&semRanaLibero, 0, 1);
    sem_init(&semRanaOccupato, 0, 0);

    // Inizializzazione condizione
    pthread_cond_init(&cond, NULL);

    // Inizializzazione indici del buffer
    in = 0;
    out = 0;
}

void destroySync() {
    // Distruzione dei mutex
    pthread_mutex_destroy(&mutex);
    pthread_mutex_destroy(&mutexRana);
    
    // Distruzione dei semafori
    sem_destroy(&semLiberi);
    sem_destroy(&semOccupati);
    sem_destroy(&semRanaLibero);
    sem_destroy(&semRanaOccupato);

    // Distruzione della condizione
    pthread_cond_destroy(&cond);
}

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

void ranaIn(Entity rana) {
    sem_wait(&semRanaLibero);        // Aspetta che ci sia spazio nel buffer
    pthread_mutex_lock(&mutexRana);  // Accesso esclusivo al buffer
    
    ranaOnCroc = rana;
    
    pthread_mutex_unlock(&mutexRana); // Rilascia il mutex
    sem_post(&semRanaOccupato);      // Incrementa il contatore di elementi occupati
}
Entity ranaOut() {
    sem_wait(&semRanaOccupato);      // Aspetta che ci sia almeno un elemento nel buffer
    pthread_mutex_lock(&mutexRana);  // Accesso esclusivo al buffer

    Entity item = ranaOnCroc;

    pthread_mutex_unlock(&mutexRana); // Rilascia il mutex
    sem_post(&semRanaLibero);        // Incrementa il contatore di slot liberi

    return item;
}

void entityPause(){
    pthread_mutex_lock(&mutex); // Accesso esclusivo al mutex
    while(pausaOn){
        // Attende che venga segnalata la ripresa
        pthread_cond_wait(&cond, &mutex);
    }
    pthread_mutex_unlock(&mutex);   // Rilascia il mutex
}