/*
 * Name       : Hafiz ahmad Farooq
 * Reg No     : L1S26BSCS0035
 * Assignment : 03 - Pointers
 * Question   : Q5 - Seat Booking
 */

#include <iostream>
#include <fstream>
using namespace std;

const int SEATS = 20;

// row[i]
void loadSeats(int* row, int n) {
    for (int i = 0; i < n; i++) {
        row[i] = 0;
    }

    ifstream in("seats.txt");
    if (!in) {
        return;
    }

    for (int i = 0; i < n; i++) {
        int val;
        if (!(in >> val) || (val != 0 && val != 1)) {
            for (int j = 0; j < n; j++) {
                row[j] = 0;
            }
            break;
        }
        row[i] = val;
    }
    in.close();
}

// moving pointer, no [ ]
void saveSeats(const int* row, int n) {
    ofstream out("seats.txt");
    for (const int* p = row; p < row + n; p++) {
        out << *p << " ";
    }
    out << endl;
    out.close();
}

// *(first + i), no [ ]
bool allSame(const int* first, int count, int value) {
    for (int i = 0; i < count; i++) {
        if (*(first + i) != value) {
            return false;
        }
    }
    return true;
}

// moving pointer, no [ ]
void markSeats(int* first, int count, int value) {
    for (int* p = first; p < first + count; p++) {
        *p = value;
    }
}

// *(row + i), no [ ]
int countFree(const int* row, int n) {
    int freeCount = 0;
    for (int i = 0; i < n; i++) {
        if (*(row + i) == 0) {
            freeCount++;
        }
    }
    return freeCount;
}

void showMenu() {
    cout << "===== Seat Booking =====" << endl;
    cout << "1. Show seats" << endl;
    cout << "2. Book seats" << endl;
    cout << "3. Cancel seats" << endl;
    cout << "4. Count free seats" << endl;
    cout << "5. Exit" << endl;
    cout << "Enter your choice: ";
}

int main() {
    int row[SEATS];
    loadSeats(row, SEATS);

    int choice = 0;
    do {
        showMenu();
        cin >> choice;

        if (choice == 1) {
            cout << "Seats: ";
            for (const int* p = row; p < row + SEATS; p++) {
                if (*p == 1) {
                    cout << 'X';
                } else {
                    cout << '.';
                }
            }
            cout << endl;
        } else if (choice == 2) {
            int start, count;
            cout << "Enter first seat and how many: ";
            cin >> start >> count;

            if (count < 1 || start < 1 || start + count - 1 > SEATS) {
                cout << "Invalid seats!" << endl;
            } else if (!allSame(row + start - 1, count, 0)) {
                cout << "Seats not available!" << endl;
            } else {
                markSeats(row + start - 1, count, 1);
                saveSeats(row, SEATS);
                cout << "Booked seats " << start << " to " << (start + count - 1) << "." << endl;
            }
        } else if (choice == 3) {
            int start, count;
            cout << "Enter first seat and how many: ";
            cin >> start >> count;

            if (count < 1 || start < 1 || start + count - 1 > SEATS) {
                cout << "Invalid seats!" << endl;
            } else if (!allSame(row + start - 1, count, 1)) {
                cout << "Those seats are not all booked!" << endl;
            } else {
                markSeats(row + start - 1, count, 0);
                saveSeats(row, SEATS);
                cout << "Cancelled seats " << start << " to " << (start + count - 1) << "." << endl;
            }
        } else if (choice == 4) {
            cout << "Free seats: " << countFree(row, SEATS) << endl;
        } else if (choice == 5) {
            cout << "Goodbye!" << endl;
        } else {
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 5);

    return 0;
}