#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int TOTAL_RECORDS = 100;


void randomUniformData(long long arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = (rand() % (n * 10)) + 1;
    }
}


void selectionSort(long long arr[], int n, long long &comparisons, long long &swaps) {
    comparisons = 0;
    swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;

        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }

        if (minIdx != i) {
            swap(arr[i], arr[minIdx]);
            swaps++;
        }
    }
}


bool isSorted(long long arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i]) return false;
    }
    return true;
}


int main() {
    srand((unsigned)time(0));

    long long arr[TOTAL_RECORDS];
    randomUniformData(arr, TOTAL_RECORDS);

    long long comparisons, swaps;
    selectionSort(arr, TOTAL_RECORDS, comparisons, swaps);

    cout << "Generated " << TOTAL_RECORDS << " dummy records." << endl;
    cout << "Sorted successfully: " << (isSorted(arr, TOTAL_RECORDS) ? "Yes" : "No") << endl;
    cout << "Total comparisons: " << comparisons << endl;
    cout << "Total swaps: " << swaps << endl;

    return 0;
}
