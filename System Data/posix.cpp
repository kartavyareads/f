#include <iostream>
#include <fcntl.h>
#include <sys/mman.h>
#include <semaphore.h>
#include <unistd.h>
#include <string.h>

using namespace std;

struct Buffer {
    int value;
};

int main() {
    const char* shm_name = "/shm_buffer";

    int shm_fd = shm_open(shm_name, O_CREAT | O_RDWR, 0666);
    ftruncate(shm_fd, sizeof(Buffer));

    Buffer* buf = (Buffer*) mmap(0, sizeof(Buffer), PROT_READ | PROT_WRITE, MAP_SHARED,shm_fd, 0);

    sem_t* mutex = sem_open("/mutex", O_CREAT, 0666, 1);
    sem_t* full  = sem_open("/full",  O_CREAT, 0666, 0);
    sem_t* empty = sem_open("/empty", O_CREAT, 0666, 1);

    pid_t pid = fork();

    if (pid > 0) {
        for (int i = 1; i <= 5; i++) {
            sem_wait(empty);
            sem_wait(mutex);

            buf->value = i;
            cout << "Producer produced: " << i << endl;

            sem_post(mutex);
            sem_post(full);
            sleep(1);
        }
    } 
    else {
        for (int i = 1; i <= 5; i++) {
            sem_wait(full);
            sem_wait(mutex);

            cout << "Consumer consumed: " << buf->value << endl;

            sem_post(mutex);
            sem_post(empty);
            sleep(1);
        }
    }

    if (pid > 0) {
        shm_unlink(shm_name);

        sem_unlink("/mutex");
        sem_unlink("/full");
        sem_unlink("/empty");
    }

    return 0;
}
