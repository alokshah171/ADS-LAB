#include <iostream>

using namespace std;

// Higher numeric priority value is served first.
class PriorityQueue {
private:
    struct Item {
        int value;
        int priority;
    };

    static const int CAPACITY = 100;
    Item arr[CAPACITY];
    int count;

public:
    PriorityQueue() : count(0) {}

    bool isEmpty() const {
        return count == 0;
    }

    bool isFull() const {
        return count == CAPACITY;
    }

    void enqueue(int value, int priority) {
        if (isFull()) {
            cout << "Priority Queue Overflow.\n";
            return;
        }
        int i = count - 1;
        while (i >= 0 && arr[i].priority < priority) {
            arr[i + 1] = arr[i];
            --i;
        }
        arr[i + 1] = {value, priority};
        ++count;
        cout << "Enqueued value " << value << " with priority " << priority << ".\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Priority Queue Underflow: queue is empty.\n";
            return;
        }
        Item removed = arr[0];
        for (int i = 1; i < count; ++i) {
            arr[i - 1] = arr[i];
        }
        --count;
        cout << "Dequeued value " << removed.value
             << " (priority " << removed.priority << ").\n";
    }

    void peek() const {
        if (isEmpty()) {
            cout << "Priority Queue is empty.\n";
            return;
        }
        cout << "Highest-priority item: value=" << arr[0].value
             << ", priority=" << arr[0].priority << "\n";
    }

    void display() const {
        if (isEmpty()) {
            cout << "Priority Queue is empty.\n";
            return;
        }
        cout << "Priority Queue (value:priority): ";
        for (int i = 0; i < count; ++i) {
            cout << arr[i].value << ":" << arr[i].priority << " ";
        }
        cout << "\n";
    }
};

int main() {
    PriorityQueue pq;
    int choice, value, priority;

    do {
        cout << "\n--- Priority Queue (Array, Higher Priority First) ---\n"
             << "1. Enqueue\n"
             << "2. Dequeue\n"
             << "3. Peek Highest Priority\n"
             << "4. Display\n"
             << "0. Exit\n"
             << "Enter choice: ";
        if (!(cin >> choice)) {
            break;
        }

        switch (choice) {
            case 1:
                cout << "Enter value and priority: ";
                if (cin >> value >> priority) {
                    pq.enqueue(value, priority);
                }
                break;
            case 2:
                pq.dequeue();
                break;
            case 3:
                pq.peek();
                break;
            case 4:
                pq.display();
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
