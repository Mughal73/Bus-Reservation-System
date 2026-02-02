#include <iostream>
using namespace std;

/* ============== PASSENGER NODE ============== */
class Passenger {
public:
    int id;
    string name;
    int seatNo;
    Passenger* next;

    Passenger(int i, string n, int s) {
        id = i;
        name = n;
        seatNo = s;
        next = nullptr;
    }
};

/* ============== WAITING QUEUE NODE ============== */
class QueueNode {
public:
    int id;
    string name;
    QueueNode* next;

    QueueNode(int i, string n) {
        id = i;
        name = n;
        next = nullptr;
    }
};

/* ============== CIRCULAR QUEUE FOR SEATS ============== */
class SeatQueue {
    int* seats;
    int front, rear, size, count;

public:
    SeatQueue(int s) {
        size = s;
        seats = new int[size];
        front = rear = 0;
        count = size;

        for (int i = 0; i < size; i++)
            seats[i] = i + 1;
    }

    int getSeat() {
        if (count == 0) return -1;
        int seat = seats[front];
        front = (front + 1) % size;
        count--;
        return seat;
    }

    void freeSeat(int seat) {
        seats[rear] = seat;
        rear = (rear + 1) % size;
        count++;
    }
};

/* ============== BUBBLE SORT BY SEAT NUMBER ============== */
void bubbleSort(Passenger* head) {
    if (!head) return;

    bool swapped;
    Passenger* ptr;
    Passenger* last = nullptr;

    do {
        swapped = false;
        ptr = head;

        while (ptr->next != last) {
            if (ptr->seatNo > ptr->next->seatNo) {
                swap(ptr->id, ptr->next->id);
                swap(ptr->name, ptr->next->name);
                swap(ptr->seatNo, ptr->next->seatNo);
                swapped = true;
            }
            ptr = ptr->next;
        }
        last = ptr;
    } while (swapped);
}

/* ============== LINEAR SEARCH BY SEAT ============== */
void linearSearch(Passenger* head, int seat) {
    Passenger* temp = head;
    while (temp) {
        if (temp->seatNo == seat) {
            cout << "Passenger Found\n";
            cout << "ID: " << temp->id
                 << " Name: " << temp->name
                 << " Seat: " << temp->seatNo << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "No passenger found for this seat.\n";
}

/* ============== MAIN (MENU) ============== */
int main() {

    SeatQueue seatQueue(5);
    Passenger* head = nullptr;
    QueueNode* wFront = nullptr;
    QueueNode* wRear = nullptr;

    int choice;

    do {
        cout << "\n--- BUS RESERVATION SYSTEM ---\n";
        cout << "1. Book Seat\n";
        cout << "2. Cancel Booking\n";
        cout << "3. Display Passengers (Sorted)\n";
        cout << "4. Search by Seat Number\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        /* ===== BOOK SEAT ===== */
        if (choice == 1) {
            int id;
            string name;
            cout << "Enter ID: ";
            cin >> id;
            cout << "Enter Name: ";
            cin >> name;

            int seat = seatQueue.getSeat();

            if (seat != -1) {
                Passenger* p = new Passenger(id, name, seat);
                if (!head) head = p;
                else {
                    Passenger* t = head;
                    while (t->next) t = t->next;
                    t->next = p;
                }
                cout << "Seat booked: " << seat << endl;
            } else {
                QueueNode* q = new QueueNode(id, name);
                if (!wRear) wFront = wRear = q;
                else {
                    wRear->next = q;
                    wRear = q;
                }
                cout << "Bus full. Added to waiting list.\n";
            }
        }

        /* ===== CANCEL BOOKING ===== */
        else if (choice == 2) {
            int id;
            cout << "Enter ID to cancel: ";
            cin >> id;

            Passenger* curr = head;
            Passenger* prev = nullptr;

            while (curr && curr->id != id) {
                prev = curr;
                curr = curr->next;
            }

            if (!curr) {
                cout << "Passenger not found.\n";
            } else {
                if (prev) prev->next = curr->next;
                else head = curr->next;

                seatQueue.freeSeat(curr->seatNo);
                cout << "Booking cancelled.\n";

                if (wFront) {
                    QueueNode* q = wFront;
                    wFront = wFront->next;
                    if (!wFront) wRear = nullptr;

                    int newSeat = seatQueue.getSeat();
                    Passenger* p = new Passenger(q->id, q->name, newSeat);

                    Passenger* t = head;
                    if (!head) head = p;
                    else {
                        while (t->next) t = t->next;
                        t->next = p;
                    }
                    delete q;
                    cout << "Waiting passenger assigned seat " << newSeat << endl;
                }
                delete curr;
            }
        }

        /* ===== DISPLAY SORTED ===== */
        else if (choice == 3) {
            if (!head) {
                cout << "No passengers.\n";
            } else {
                bubbleSort(head);
                Passenger* t = head;
                while (t) {
                    cout << "ID: " << t->id
                         << " Name: " << t->name
                         << " Seat: " << t->seatNo << endl;
                    t = t->next;
                }
            }
        }

        /* ===== SEARCH ===== */
        else if (choice == 4) {
            int seat;
            cout << "Enter seat number: ";
            cin >> seat;
            linearSearch(head, seat);
        }

    } while (choice != 0);

    return 0;
}
