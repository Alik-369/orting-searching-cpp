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


// Lomuto partition scheme: pivot is always the last element of the range.
int partition(long long arr[], int lo, int hi, long long &comparisons, long long &swaps) {
    long long pivot = arr[hi];
    int i = lo - 1;

    for (int j = lo; j < hi; j++) {
        comparisons++;
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
            swaps++;
        }
    }

    swap(arr[i + 1], arr[hi]);
    swaps++;
    return i + 1;
}


void quickSort(long long arr[], int lo, int hi, long long &comparisons, long long &swaps) {
    if (lo < hi) {
        int p = partition(arr, lo, hi, comparisons, swaps);
        quickSort(arr, lo, p - 1, comparisons, swaps);
        quickSort(arr, p + 1, hi, comparisons, swaps);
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

    long long comparisons = 0, swaps = 0;
    quickSort(arr, 0, TOTAL_RECORDS - 1, comparisons, swaps);

    cout << "Generated " << TOTAL_RECORDS << " dummy records." << endl;
    cout << "Sorted successfully: " << (isSorted(arr, TOTAL_RECORDS) ? "Yes" : "No") << endl;
    cout << "Total comparisons: " << comparisons << endl;
    cout << "Total swaps: " << swaps << endl;

    return 0;
}
