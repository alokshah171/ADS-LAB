#include <iostream>

using namespace std;

class CircularQueue {
private:
    static const int CAPACITY = 5;
    int arr[CAPACITY];
    int front;
    int rear;
    int count;

public:
    CircularQueue() : front(0), rear(-1), count(0) {}

    bool isEmpty() const {
        return count == 0;
    }

    bool isFull() const {
        return count == CAPACITY;
    }

    int size() const {
        return count;
    }

    void enqueue(int value) {
        if (isFull()) {
            cout << "Queue Overflow: cannot insert " << value << ".\n";
            return;
        }
        rear = (rear + 1) % CAPACITY;
        arr[rear] = value;
        ++count;
        cout << "Enqueued: " << value << "\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue Underflow: queue is empty.\n";
            return;
        }
        int removed = arr[front];
        front = (front + 1) % CAPACITY;
        --count;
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
        cout << "Circular Queue (front -> rear): ";
        for (int i = 0; i < count; ++i) {
            cout << arr[(front + i) % CAPACITY] << " ";
        }
        cout << "\n";
    }
};

int main() {
    CircularQueue q;
    int choice, value;

    do {
        cout << "\n--- Circular Queue (Array, Capacity 5) ---\n"
             << "1. Enqueue\n"
             << "2. Dequeue\n"
             << "3. Peek Front\n"
             << "4. Size\n"
             << "5. Display\n"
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
                cout << "Current size: " << q.size() << "\n";
                break;
            case 5:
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
