#include <iostream>
#include <unistd.h>
#include <string.h>
using namespace std;

int main() {
    int fd[2];
    char buffer[100];

    pipe(fd);

    pid_t pid = fork();

    if (pid > 0) {
        close(fd[0]);  

        const char* msg = "Hello from Parent";
        write(fd[1], msg, strlen(msg) + 1);

        close(fd[1]);
    } 
    else {
        close(fd[1]);

        read(fd[0], buffer, sizeof(buffer));
        cout << "Child received: " << buffer << endl;

        close(fd[0]);
    }

    return 0;
}
