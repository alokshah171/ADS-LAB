#include <iostream>

using namespace std;

class ArrayDeque {
private:
    static const int CAPACITY = 10;
    int arr[CAPACITY];
    int front;
    int rear;
    int count;

public:
    ArrayDeque() : front(0), rear(-1), count(0) {}

    bool isEmpty() const {
        return count == 0;
    }

    bool isFull() const {
        return count == CAPACITY;
    }

    void insertFront(int value) {
        if (isFull()) {
            cout << "Deque Overflow: cannot insert " << value << " at front.\n";
            return;
        }
        if (isEmpty()) {
            front = rear = 0;
        } else {
            front = (front - 1 + CAPACITY) % CAPACITY;
        }
        arr[front] = value;
        ++count;
        cout << "Inserted at front: " << value << "\n";
    }

    void insertRear(int value) {
        if (isFull()) {
            cout << "Deque Overflow: cannot insert " << value << " at rear.\n";
            return;
        }
        if (isEmpty()) {
            front = rear = 0;
        } else {
            rear = (rear + 1) % CAPACITY;
        }
        arr[rear] = value;
        ++count;
        cout << "Inserted at rear: " << value << "\n";
    }

    void deleteFront() {
        if (isEmpty()) {
            cout << "Deque Underflow: deque is empty.\n";
            return;
        }
        int removed = arr[front];
        if (count == 1) {
            front = 0;
            rear = -1;
        } else {
            front = (front + 1) % CAPACITY;
        }
        --count;
        cout << "Deleted from front: " << removed << "\n";
    }

    void deleteRear() {
        if (isEmpty()) {
            cout << "Deque Underflow: deque is empty.\n";
            return;
        }
        int removed = arr[rear];
        if (count == 1) {
            front = 0;
            rear = -1;
        } else {
            rear = (rear - 1 + CAPACITY) % CAPACITY;
        }
        --count;
        cout << "Deleted from rear: " << removed << "\n";
    }

    void getFront() const {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }
        cout << "Front element: " << arr[front] << "\n";
    }

    void getRear() const {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }
        cout << "Rear element: " << arr[rear] << "\n";
    }

    void display() const {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }
        cout << "Deque (front -> rear): ";
        for (int i = 0; i < count; ++i) {
            cout << arr[(front + i) % CAPACITY] << " ";
        }
        cout << "\n";
    }
};

int main() {
    ArrayDeque dq;
    int choice, value;

    do {
        cout << "\n--- Double-Ended Queue (Array, Capacity 10) ---\n"
             << "1. Insert Front\n"
             << "2. Insert Rear\n"
             << "3. Delete Front\n"
             << "4. Delete Rear\n"
             << "5. Get Front\n"
             << "6. Get Rear\n"
             << "7. Display\n"
             << "0. Exit\n"
             << "Enter choice: ";
        if (!(cin >> choice)) {
            break;
        }

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                if (cin >> value) {
                    dq.insertFront(value);
                }
                break;
            case 2:
                cout << "Enter value: ";
                if (cin >> value) {
                    dq.insertRear(value);
                }
                break;
            case 3:
                dq.deleteFront();
                break;
            case 4:
                dq.deleteRear();
                break;
            case 5:
                dq.getFront();
                break;
            case 6:
                dq.getRear();
                break;
            case 7:
                dq.display();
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
