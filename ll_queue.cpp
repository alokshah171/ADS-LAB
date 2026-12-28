#include <iostream>

using namespace std;

class LinkedListQueue {
private:
    struct Node {
        int data;
        Node* next;
        explicit Node(int val) : data(val), next(nullptr) {}
    };

    Node* front;
    Node* rear;
    int count;

public:
    LinkedListQueue() : front(nullptr), rear(nullptr), count(0) {}

    LinkedListQueue(const LinkedListQueue&) = delete;
    LinkedListQueue& operator=(const LinkedListQueue&) = delete;

    ~LinkedListQueue() {
        while (front != nullptr) {
            Node* temp = front;
            front = front->next;
            delete temp;
        }
    }

    bool isEmpty() const {
        return front == nullptr;
    }

    int size() const {
        return count;
    }

    void enqueue(int value) {
        Node* node = new Node(value);
        if (isEmpty()) {
            front = rear = node;
        } else {
            rear->next = node;
            rear = node;
        }
        ++count;
        cout << "Enqueued: " << value << "\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue Underflow: queue is empty.\n";
            return;
        }
        Node* temp = front;
        int removed = temp->data;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }
        delete temp;
        --count;
        cout << "Dequeued: " << removed << "\n";
    }

    void peek() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Front element: " << front->data << "\n";
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Queue (front -> rear): ";
        for (Node* curr = front; curr != nullptr; curr = curr->next) {
            cout << curr->data << " ";
        }
        cout << "\n";
    }
};

int main() {
    LinkedListQueue q;
    int choice, value;

    do {
        cout << "\n--- Queue (Linked List) ---\n"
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
