#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define BUFFER_SIZE 10

typedef struct {
    int buffer[BUFFER_SIZE];
    int head;
    int tail;

    sem_t sem_vazio;     // Espaços vazios no buffer
    sem_t sem_cheio1;    // Itens para consumidor 1
    sem_t sem_cheio2;    // Itens para consumidor 2
    pthread_mutex_t mutex;
} SharedData;

void* produtor(void* arg) {
    SharedData *data = (SharedData*)arg;
    int dado = 1;
    int vez = 0;

    while (1) {
        sem_wait(&data->sem_vazio);

        pthread_mutex_lock(&data->mutex);
        data->buffer[data->tail] = dado++;
        printf("[Produtor] Inseriu %d\n", data->buffer[data->tail]);
        data->tail = (data->tail + 1) % BUFFER_SIZE;
        pthread_mutex_unlock(&data->mutex);

        // Alterna consumidores sem variável global
        if (vez == 0) {
            sem_post(&data->sem_cheio1);
            vez = 1;
        } else {
            sem_post(&data->sem_cheio2);
            vez = 0;
        }

        usleep(300000);
    }
    return NULL;
}

void* consumidor1(void* arg) {
    SharedData *data = (SharedData*)arg;

    while (1) {
        sem_wait(&data->sem_cheio1);

        pthread_mutex_lock(&data->mutex);
        int dado = data->buffer[data->head];
        data->head = (data->head + 1) % BUFFER_SIZE;
        printf("[Consumidor 1] Consumiu %d\n", dado);
        pthread_mutex_unlock(&data->mutex);

        sem_post(&data->sem_vazio);
        usleep(500000);
    }
    return NULL;
}

void* consumidor2(void* arg) {
    SharedData *data = (SharedData*)arg;

    while (1) {
        sem_wait(&data->sem_cheio2);

        pthread_mutex_lock(&data->mutex);
        int dado = data->buffer[data->head];
        data->head = (data->head + 1) % BUFFER_SIZE;
        printf("[Consumidor 2] Consumiu %d\n", dado);
        pthread_mutex_unlock(&data->mutex);

        sem_post(&data->sem_vazio);
        usleep(500000);
    }
    return NULL;
}

int main() {
    pthread_t tprod, tcons1, tcons2;
    SharedData data;

    data.head = 0;
    data.tail = 0;

    sem_init(&data.sem_vazio, 0, BUFFER_SIZE);
    sem_init(&data.sem_cheio1, 0, 0);
    sem_init(&data.sem_cheio2, 0, 0);
    pthread_mutex_init(&data.mutex, NULL);

    pthread_create(&tprod, NULL, produtor, &data);
    pthread_create(&tcons1, NULL, consumidor1, &data);
    pthread_create(&tcons2, NULL, consumidor2, &data);

    pthread_join(tprod, NULL);
    pthread_join(tcons1, NULL);
    pthread_join(tcons2, NULL);

    sem_destroy(&data.sem_vazio);
    sem_destroy(&data.sem_cheio1);
    sem_destroy(&data.sem_cheio2);
    pthread_mutex_destroy(&data.mutex);

    return 0;
}
