#include <iostream>

using namespace std;

class LinearQueue {
private:
    static const int CAPACITY = 100;
    int arr[CAPACITY];
    int front;
    int rear;

public:
    LinearQueue() : front(-1), rear(-1) {}

    bool isEmpty() const {
        return front == -1 || front > rear;
    }

    bool isFull() const {
        return rear == CAPACITY - 1;
    }

    void enqueue(int value) {
        if (isFull()) {
            cout << "Queue Overflow: cannot insert " << value << ".\n";
            return;
        }
        if (front == -1) {
            front = 0;
        }
        arr[++rear] = value;
        cout << "Enqueued: " << value << "\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue Underflow: queue is empty.\n";
            return;
        }
        int removed = arr[front];
        if (front == rear) {
            front = rear = -1;
        } else {
            ++front;
        }
        cout << "Dequeued: " << removed << "\n";
    }

    void peek() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Front element: " << arr[front] << "\n";
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Queue elements (front -> rear): ";
        for (int i = front; i <= rear; ++i) {
            cout << arr[i] << " ";
        }
        cout << "\n";
    }
};

int main() {
    LinearQueue q;
    int choice, value;

    do {
        cout << "\n--- Linear Queue (Array) ---\n"
             << "1. Enqueue\n"
             << "2. Dequeue\n"
             << "3. Peek Front\n"
             << "4. Display\n"
             << "0. Exit\n"
             << "Enter choice: ";
        if (!(cin >> choice)) {
            break;
        }

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                if (cin >> value) {
                    q.enqueue(value);
                }
                break;
            case 2:
                q.dequeue();
                break;
            case 3:
                q.peek();
                break;
            case 4:
                q.display();
                break;
            case 0:
                cout << "Exiting.\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
