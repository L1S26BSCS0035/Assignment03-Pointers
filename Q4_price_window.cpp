/*
 * Name       : Hafiz Ahmad Farooq
 * Reg No     : L1S26BSCS0035
 * Assignment : 03 - Pointers
 * Question   : Q4 - Price Window
 */

#include <iostream>
#include <fstream>
using namespace std;

// moving pointer, no [ ]
int windowSum(const int* start, int len) {
    int total = 0;
    for (const int* p = start; p < start + len; p++) {
        total += *p;
    }
    return total;
}

// first..last inclusive, no [ ]
const int* highest(const int* first, const int* last) {
    const int* best = first;
    for (const int* p = first + 1; p <= last; p++) {
        if (*p > *best) {
            best = p;
        }
    }
    return best;
}

int main() {
    ifstream in("prices.txt");
    if (!in) {
        cout << "prices.txt not found!" << endl;
        return 0;
    }

    int w;
    if (!(in >> w) || w <= 0) {
        cout << "Invalid window size!" << endl;
        return 0;
    }

    int prices[60];
    int n = 0;
    while (n < 60 && in >> prices[n]) {
        n++;
    }
    in.close();

    if (n < w) {
        cout << "Not enough prices!" << endl;
        return 0;
    }

    ofstream out("windows.txt");

    int bestTotal = 0;
    int bestStart = 0;

    for (int k = 0; k <= n - w; k++) {
        int sum = windowSum(prices + k, w);
        out << "Days " << (k + 1) << "-" << (k + w) << ": " << sum << endl;

        if (k == 0 || sum > bestTotal) {
            bestTotal = sum;
            bestStart = k;
        }
    }
    out.close();

    const int* maxPtr = highest(prices, prices + n - 1);
    int maxDay = (maxPtr - prices) + 1;
    double avgBest = bestTotal * 1.0 / w;

    cout << "Days read: " << n << endl;
    cout << "Window size: " << w << endl;
    cout << "Best window: days " << (bestStart + 1) << "-" << (bestStart + w)
         << ", total " << bestTotal << endl;
    cout << "Average in best window: " << avgBest << endl;
    cout << "Highest price: " << *maxPtr << " on day " << maxDay << endl;

    return 0;
}