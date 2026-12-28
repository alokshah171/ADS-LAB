#include <iostream>

using namespace std;

class DoublyLinkedDeque {
private:
    struct Node {
        int data;
        Node* prev;
        Node* next;
        explicit Node(int val) : data(val), prev(nullptr), next(nullptr) {}
    };

    Node* front;
    Node* rear;
    int count;

public:
    DoublyLinkedDeque() : front(nullptr), rear(nullptr), count(0) {}

    DoublyLinkedDeque(const DoublyLinkedDeque&) = delete;
    DoublyLinkedDeque& operator=(const DoublyLinkedDeque&) = delete;

    ~DoublyLinkedDeque() {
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

    void insertFront(int value) {
        Node* node = new Node(value);
        if (isEmpty()) {
            front = rear = node;
        } else {
            node->next = front;
            front->prev = node;
            front = node;
        }
        ++count;
        cout << "Inserted at front: " << value << "\n";
    }

    void insertRear(int value) {
        Node* node = new Node(value);
        if (isEmpty()) {
            front = rear = node;
        } else {
            node->prev = rear;
            rear->next = node;
            rear = node;
        }
        ++count;
        cout << "Inserted at rear: " << value << "\n";
    }

    void deleteFront() {
        if (isEmpty()) {
            cout << "Deque Underflow: deque is empty.\n";
            return;
        }
        Node* temp = front;
        int removed = temp->data;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        } else {
            front->prev = nullptr;
        }
        delete temp;
        --count;
        cout << "Deleted from front: " << removed << "\n";
    }

    void deleteRear() {
        if (isEmpty()) {
            cout << "Deque Underflow: deque is empty.\n";
            return;
        }
        Node* temp = rear;
        int removed = temp->data;
        rear = rear->prev;
        if (rear == nullptr) {
            front = nullptr;
        } else {
            rear->next = nullptr;
        }
        delete temp;
        --count;
        cout << "Deleted from rear: " << removed << "\n";
    }

    void getFront() const {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }
        cout << "Front element: " << front->data << "\n";
    }

    void getRear() const {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }
        cout << "Rear element: " << rear->data << "\n";
    }

    void displayForward() const {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }
        cout << "Deque (front -> rear): ";
        for (Node* curr = front; curr != nullptr; curr = curr->next) {
            cout << curr->data << " ";
        }
        cout << "\n";
    }

    void displayBackward() const {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }
        cout << "Deque (rear -> front): ";
        for (Node* curr = rear; curr != nullptr; curr = curr->prev) {
            cout << curr->data << " ";
        }
        cout << "\n";
    }
};

int main() {
    DoublyLinkedDeque dq;
    int choice, value;

    do {
        cout << "\n--- Double-Ended Queue (Doubly Linked List) ---\n"
             << "1. Insert Front\n"
             << "2. Insert Rear\n"
             << "3. Delete Front\n"
             << "4. Delete Rear\n"
             << "5. Get Front\n"
             << "6. Get Rear\n"
             << "7. Size\n"
             << "8. Display Forward\n"
             << "9. Display Backward\n"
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
                cout << "Current size: " << dq.size() << "\n";
                break;
            case 8:
                dq.displayForward();
                break;
            case 9:
                dq.displayBackward();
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
