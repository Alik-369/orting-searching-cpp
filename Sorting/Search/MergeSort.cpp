#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <vector>
using namespace std;

const int TOTAL_RECORDS = 100;


void randomShuffledData(long long arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = (rand() % (n * 10)) + 1;
    }
}


// Merges arr[left..mid] and arr[mid+1..right] using a shared scratch buffer
// (no per-call allocation) and copies the merged result back into arr.
void merge(long long arr[], long long buffer[], int left, int mid, int right, long long &comparisons) {
    int i = left, j = mid + 1, k = left;

    while (i <= mid && j <= right) {
        comparisons++;
        if (arr[i] <= arr[j])
            buffer[k++] = arr[i++];
        else
            buffer[k++] = arr[j++];
    }
    while (i <= mid) buffer[k++] = arr[i++];
    while (j <= right) buffer[k++] = arr[j++];

    for (int x = left; x <= right; x++) arr[x] = buffer[x];
}

void mergeSort(long long arr[], long long buffer[], int left, int right, long long &comparisons) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(arr, buffer, left, mid, comparisons);
    mergeSort(arr, buffer, mid + 1, right, comparisons);
    merge(arr, buffer, left, mid, right, comparisons);
}


int main() {
    srand((unsigned)time(0));

    long long arr[TOTAL_RECORDS];
    randomShuffledData(arr, TOTAL_RECORDS);

    vector<long long> buffer(TOTAL_RECORDS);
    long long comparisons = 0;
    mergeSort(arr, buffer.data(), 0, TOTAL_RECORDS - 1, comparisons);

    bool sorted = is_sorted(arr, arr + TOTAL_RECORDS);

    cout << "Generated " << TOTAL_RECORDS << " dummy records." << endl;
    cout << "Sorted using merge sort in " << comparisons << " comparisons." << endl;
    cout << "Sort verified: " << (sorted ? "correct" : "FAILED") << endl;
    cout << "First element: " << arr[0] << ", Last element: " << arr[TOTAL_RECORDS - 1] << endl;

    return 0;
}
