#include <iostream>
#include <pthread.h>
using namespace std;

void* task1(void* arg) {
    cout << "Task 1 is running!" << endl;
    pthread_exit(NULL);
}

void* task2(void* arg) {
    cout << "Task 2 is running!" << endl;
    pthread_exit(NULL);
}

int main() {
    pthread_t t1, t2;
    if (pthread_create(&t1, NULL, task1, NULL) != 0) {
        cerr << "Error creating thread 1" << endl;
        return 1;
    }

    if (pthread_create(&t2, NULL, task2, NULL) != 0) {
        cerr << "Error creating thread 2" << endl;
        return 1;
    }

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    cout << "Both threads finished execution." << endl;

    return 0;
}
