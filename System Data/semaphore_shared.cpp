#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
using namespace std;

int sharedVar = 0;
sem_t mutexVar;

void* thread1_func(void* arg) {
    for (int i = 0; i < 5; i++) {
        sem_wait(&mutexVar);
        sharedVar++;
        cout << "Thread 1 updated value: " << sharedVar << endl;
        sleep(1);
        sem_post(&mutexVar);
        sleep(1);
    }
    return NULL;
}

void* thread2_func(void* arg) {
    for (int i = 0; i < 5; i++) {
        sem_wait(&mutexVar);
        sharedVar++;
        cout << "Thread 2 updated value: " << sharedVar << endl;
        sleep(1);
        sem_post(&mutexVar);
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;

    sem_init(&mutexVar, 0, 1);

    pthread_create(&t1, NULL, thread1_func, NULL);
    pthread_create(&t2, NULL, thread2_func, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    sem_destroy(&mutexVar);

    cout << "Final value: " << sharedVar << endl;

    return 0;
}
