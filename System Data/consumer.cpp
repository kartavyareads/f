#include <iostream>
using namespace std;

int mutexVar = 1;
int full = 0;
int empty = 10;
int x = 0;

void producer() {
    --mutexVar;
    ++full;
    --empty;
    x++;
    cout << "\nProducer produces item " << x;
    ++mutexVar;
}

void consumer() {
    --mutexVar;
    --full;
    ++empty;
    cout << "\nConsumer consumes item " << x;
    x--;
    ++mutexVar;
}

int main() {
    int choice;

    cout << "\n1. Producer";
    cout << "\n2. Consumer";
    cout << "\n3. Exit";

    while (true) {
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                if (mutexVar == 1 && empty != 0)
                    producer();
                else
                    cout << "Buffer is full!";
                break;

            case 2:
                if (mutexVar == 1 && full != 0)
                    consumer();
                else
                    cout << "Buffer is empty!";
                break;

            case 3:
                return 0;

            default:
                cout << "Invalid choice!";
        }
    }

    return 0;
}
