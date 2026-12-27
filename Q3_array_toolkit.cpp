/*
 * Name       : Hafiz Ahmad Farooq
 * Reg No     : L1S26BSCS0035
 * Assignment : 03 - Pointers
 * Question   : Q3 - Array Toolkit
 */

#include <iostream>
using namespace std;

// arr[i]
void readArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
}

// moving pointer, no [ ]
void printArray(const int* arr, int n) {
    for (const int* p = arr; p < arr + n; p++) {
        cout << *p << " ";
    }
}

// swap if low > high
void orderRange(int* low, int* high) {
    if (*low > *high) {
        int t = *low;
        *low = *high;
        *high = t;
    }
}

// *(arr + i), no [ ]
int countInRange(const int* arr, int n, int low, int high) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (*(arr + i) >= low && *(arr + i) <= high) {
            count++;
        }
    }
    return count;
}

// *(arr + i), no [ ]
const int* findLast(const int* arr, int n, int value) {
    for (int i = n - 1; i >= 0; i--) {
        if (*(arr + i) == value) {
            return arr + i;
        }
    }
    return nullptr;
}

// moving pointer, no [ ]
void rotateLeft(int* arr, int n) {
    if (n <= 1) return;

    int first = *arr;
    for (int* p = arr; p < arr + n - 1; p++) {
        *p = *(p + 1);
    }
    *(arr + n - 1) = first;
}

int main() {
    int n;
    cout << "Enter size: ";
    cin >> n;

    if (n < 1 || n > 20) {
        cout << "Invalid size!" << endl;
        return 0;
    }

    int arr[20];
    int low = 0, high = 0, value = 0;

    cout << "Enter the numbers: ";
    readArray(arr, n);

    cout << "Enter range: ";
    cin >> low >> high;

    cout << "Enter value to find: ";
    cin >> value;

    orderRange(&low, &high);

    cout << "Array: ";
    printArray(arr, n);
    cout << endl;

    int count = countInRange(arr, n, low, high);
    cout << "In range " << low << " to " << high << ": " << count << endl;

    const int* p = findLast(arr, n, value);
    if (p != nullptr) {
        cout << "Last " << value << " at position " << (p - arr) + 1 << endl;
    } else {
        cout << value << " not found" << endl;
    }

    rotateLeft(arr, n);
    cout << "Rotated: ";
    printArray(arr, n);
    cout << endl;

    return 0;
}