#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
using namespace std;

#define BUFFER_SIZE 5

int buffer[BUFFER_SIZE];
int in = 0, out = 0;

sem_t emptySlots;
sem_t fullSlots;
sem_t mutexVar;

void* producer(void* arg) {
    int item = 1;
    while (true) {
        sem_wait(&emptySlots);
        sem_wait(&mutexVar);

        buffer[in] = item;
        cout << "Producer produced: " << item << endl;
        in = (in + 1) % BUFFER_SIZE;
        item++;
        sleep(1);

        sem_post(&mutexVar);
        sem_post(&fullSlots);
        sleep(1);
    }
    return NULL;
}

void* consumer(void* arg) {
    while (true) {
        sem_wait(&fullSlots);
        sem_wait(&mutexVar);

        int item = buffer[out];
        cout << "Consumer consumed: " << item << endl;
        out = (out + 1) % BUFFER_SIZE;
        sleep(1);

        sem_post(&mutexVar);
        sem_post(&emptySlots);
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t prodThread, consThread;

    sem_init(&emptySlots, 0, BUFFER_SIZE);
    sem_init(&fullSlots, 0, 0);
    sem_init(&mutexVar, 0, 1);

    pthread_create(&prodThread, NULL, producer, NULL);
    pthread_create(&consThread, NULL, consumer, NULL);

    pthread_join(prodThread, NULL);
    pthread_join(consThread, NULL);

    sem_destroy(&emptySlots);
    sem_destroy(&fullSlots);
    sem_destroy(&mutexVar);

    return 0;
}
