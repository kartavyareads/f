#include <iostream>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <cstring>
using namespace std;

struct msg_buffer {
    long msg_type;
    char msg_text[100];
};

int main() {
    key_t key = ftok("msgfile", 65);
    int msgid = msgget(key, 0666 | IPC_CREAT);

    pid_t pid = fork();

    if (pid > 0) {
        msg_buffer message;
        message.msg_type = 1;
        strcpy(message.msg_text, "from Parent!");

        msgsnd(msgid, &message, sizeof(message.msg_text), 0);
        cout << "Parent sent: " << message.msg_text << endl;

        msgctl(msgid, IPC_RMID, NULL);
    } 
    else {
        msg_buffer message;
        msgrcv(msgid, &message, sizeof(message.msg_text), 1, 0);

        cout << "Child received: " << message.msg_text << endl;
    }

    return 0;
}
