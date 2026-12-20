#include <iostream>
#include <string>
#include <ctime>
using namespace std;

const int N = 10;

struct Record {
    string id;
    string name;
    string details;
    int priority;
    int arrival;
};

Record records[N] = {
    {"3701", "Areesha Shafique", "Paracetamol", 1, 1},
    {"3702", "Ali Ahmed", "Cough Syrup", 1, 2},
    {"3703", "Sara Khan", "Vitamin Tablets", 1, 3},
    {"3704", "Ahmed Raza", "Antibiotics", 1, 4},
    {"3705", "Ayesha Noor", "Pain Relief", 1, 5},
    {"3706", "Hassan Ali", "Eye Drops", 1, 6},
    {"3707", "Fatima Zahra", "Skin Cream", 1, 7},
    {"3708", "Usman Khan", "Allergy Medicine", 1, 8},
    {"3709", "Zainab Ali", "Calcium Tablets", 1, 9},
    {"3710", "Bilal Ahmed", "Cold Medicine", 1, 10}
};

Record VIP = {"3799", "VIP Customer", "Emergency Medicine", 1, 99};

void banner() {
    time_t now = time(0);

    cout << "\n========================================\n";
    cout << "     DATA STRUCTURES AND ALGORITHMS\n";
    cout << "             ASSIGNMENT 3\n";
    cout << "========================================\n";
    cout << "Student Name : Areesha Shafique\n";
    cout << "Roll Number  : 0937\n";
    cout << "Date & Time  : " << ctime(&now);
    cout << "========================================\n";
}

void showRecord(Record r) {
    cout << "ID: " << r.id
         << " | Name: " << r.name
         << " | Details: " << r.details
         << " | Priority: " << r.priority << endl;
}

// ==========================================
// TASK 1: QUEUE USING LINKED LIST
// ==========================================

struct QNode {
    Record data;
    QNode* next;
};

class Queue {
    QNode* front;
    QNode* rear;
    int size;

public:
    Queue() {
        front = rear = NULL;
        size = 0;
    }

    bool isEmpty() {
        return front == NULL;
    }

    void enqueue(Record r) {
        QNode* newNode = new QNode;
        newNode->data = r;
        newNode->next = NULL;

        if (isEmpty()) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }

        size++;
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty! Cannot dequeue.\n";
            return;
        }

        QNode* temp = front;
        cout << "Served Customer: ";
        showRecord(front->data);

        front = front->next;
        delete temp;
        size--;

        if (front == NULL)
            rear = NULL;
    }

    void showFront() {
        if (isEmpty())
            cout << "Queue is empty.\n";
        else {
            cout << "Front Record: ";
            showRecord(front->data);
        }
    }

    void showRear() {
        if (isEmpty())
            cout << "Queue is empty.\n";
        else {
            cout << "Rear Record: ";
            showRecord(rear->data);
        }
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        QNode* temp = front;

        while (temp != NULL) {
            showRecord(temp->data);
            temp = temp->next;
        }
    }

    int getSize() {
        return size;
    }
};

void task1() {
    cout << "\n========== TASK 1: QUEUE ==========\n";

    Queue q;

    cout << "\nInserting 10 Customers:\n";

    for (int i = 0; i < N; i++)
        q.enqueue(records[i]);

    cout << "\nComplete Queue:\n";
    q.display();

    cout << "\nDequeue First Three Customers:\n";

    for (int i = 0; i < 3; i++) {
        q.dequeue();
        q.showFront();
        q.showRear();
        cout << "Current Queue Size: " << q.getSize() << endl;
        cout << "----------------------\n";
    }

    cout << "\nRemaining Queue:\n";
    q.display();

    cout << "\nEmpty Queue Demonstration:\n";

    Queue emptyQ;
    emptyQ.dequeue();
}

// ==========================================
// TASK 2: PRIORITY QUEUE USING SORTED LINKED LIST
// ==========================================

struct PNode {
    Record data;
    PNode* next;
};

class PriorityQueue {
    PNode* head;

public:
    PriorityQueue() {
        head = NULL;
    }

    void insert(Record r) {
        PNode* newNode = new PNode;
        newNode->data = r;
        newNode->next = NULL;

        if (head == NULL || r.priority < head->data.priority) {
            newNode->next = head;
            head = newNode;
        } else {
            PNode* temp = head;

            while (temp->next != NULL &&
                   temp->next->data.priority <= r.priority) {
                temp = temp->next;
            }

            newNode->next = temp->next;
            temp->next = newNode;
        }
    }

    void display() {
        PNode* temp = head;

        while (temp != NULL) {
            showRecord(temp->data);
            temp = temp->next;
        }
    }

    void serve() {
        if (head == NULL) {
            cout << "Priority Queue is empty.\n";
            return;
        }

        PNode* temp = head;

        cout << "Serving Customer: ";
        showRecord(head->data);

        head = head->next;
        delete temp;
    }

    bool isEmpty() {
        return head == NULL;
    }
};

void task2() {
    cout << "\n========== TASK 2: PRIORITY QUEUE ==========\n";

    PriorityQueue pq;

    for (int i = 0; i < N; i++) {
        cout << "\nInserting Record " << records[i].id << endl;
        pq.insert(records[i]);

        cout << "Priority Queue After Insertion:\n";
        pq.display();
    }

    cout << "\nServing All Customers:\n";

    while (!pq.isEmpty()) {
        pq.serve();
    }
}

// ==========================================
// TASK 3: DEQUE USING DOUBLY LINKED LIST
// ==========================================

struct DNode {
    Record data;
    DNode* next;
    DNode* prev;
};

class Deque {
    DNode* front;
    DNode* rear;

public:
    Deque() {
        front = rear = NULL;
    }

    bool isEmpty() {
        return front == NULL;
    }

    void insertFront(Record r) {
        DNode* newNode = new DNode;
        newNode->data = r;
        newNode->prev = NULL;
        newNode->next = front;

        if (isEmpty()) {
            front = rear = newNode;
        } else {
            front->prev = newNode;
            front = newNode;
        }
    }

    void insertRear(Record r) {
        DNode* newNode = new DNode;
        newNode->data = r;
        newNode->next = NULL;
        newNode->prev = rear;

        if (isEmpty()) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    void deleteFront() {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }

        DNode* temp = front;
        cout << "Deleted from Front: ";
        showRecord(temp->data);

        front = front->next;

        if (front == NULL)
            rear = NULL;
        else
            front->prev = NULL;

        delete temp;
    }

    void deleteRear() {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }

        DNode* temp = rear;
        cout << "Deleted from Rear: ";
        showRecord(temp->data);

        rear = rear->prev;

        if (rear == NULL)
            front = NULL;
        else
            rear->next = NULL;

        delete temp;
    }

    void display() {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }

        DNode* temp = front;

        while (temp != NULL) {
            showRecord(temp->data);
            temp = temp->next;
        }
    }
};

void task3() {
    cout << "\n========== TASK 3: DEQUE ==========\n";

    Deque dq;

    cout << "\nInserting Original Records at Rear:\n";

    for (int i = 0; i < N; i++) {
        dq.insertRear(records[i]);
        cout << "\nAfter Inserting " << records[i].id << ":\n";
        dq.display();
    }

    cout << "\nInserting VIP at Front:\n";
    dq.insertFront(VIP);
    dq.display();

    cout << "\nRemoving Most Recently Arrived Original Record:\n";
    dq.deleteRear();
    dq.display();

    cout << "\nDemonstrating Deletion from Front:\n";
    dq.deleteFront();
    dq.display();

    cout << "\nDemonstrating Deletion from Rear:\n";
    dq.deleteRear();
    dq.display();

    cout << "\nDemonstrating Insertion at Both Ends:\n";
    dq.insertFront(VIP);
    dq.insertRear(records[0]);
    dq.display();
}

// ==========================================
// TASK 4: LINEAR AND BINARY SEARCH
// ==========================================

void linearSearch(string target) {
    int comparisons = 0;
    bool found = false;

    cout << "\nLinear Search for ID: " << target << endl;

    for (int i = 0; i < N; i++) {
        comparisons++;

        if (records[i].id == target) {
            cout << "Record Found:\n";
            showRecord(records[i]);
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Record Not Found.\n";

    cout << "Comparisons: " << comparisons << endl;
}

void sortRecords(Record arr[]) {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - i - 1; j++) {
            if (arr[j].id > arr[j + 1].id) {
                Record temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void binarySearch(Record arr[], string target) {
    int low = 0;
    int high = N - 1;
    int comparisons = 0;
    bool found = false;

    cout << "\nBinary Search for ID: " << target << endl;

    while (low <= high) {
        int mid = (low + high) / 2;

        cout << "Low = " << low
             << " Mid = " << mid
             << " High = " << high << endl;

        comparisons++;

        if (arr[mid].id == target) {
            cout << "Record Found:\n";
            showRecord(arr[mid]);
            found = true;
            break;
        }

        comparisons++;

        if (arr[mid].id < target)
            low = mid + 1;
        else
            high = mid - 1;
    }

    if (!found)
        cout << "Record Not Found.\n";

    cout << "Comparisons: " << comparisons << endl;
}

void task4() {
    cout << "\n========== TASK 4: SEARCHING ==========\n";

    cout << "\nA. LINEAR SEARCH\n";

    linearSearch("3708");
    linearSearch("3700");

    Record sortedRecords[N];

    for (int i = 0; i < N; i++)
        sortedRecords[i] = records[i];

    sortRecords(sortedRecords);

    cout << "\nSorted Records:\n";

    for (int i = 0; i < N; i++)
        showRecord(sortedRecords[i]);

    cout << "\nB. BINARY SEARCH\n";

    binarySearch(sortedRecords, "3708");
    binarySearch(sortedRecords, "3700");
}

// ==========================================
// MAIN MENU
// ==========================================

int main() {
    int choice;

    do {
        banner();

        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Queue Using Linked List\n";
        cout << "2. Priority Queue\n";
        cout << "3. Deque\n";
        cout << "4. Linear Search and Binary Search\n";
        cout << "0. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                task1();
                break;

            case 2:
                task2();
                break;

            case 3:
                task3();
                break;

            case 4:
                task4();
                break;

            case 0:
                cout << "\nProgram Terminated Successfully.\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

        if (choice != 0) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }

    } while (choice != 0);

    return 0;
}
