#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

const int TOTAL_RECORDS = 100;


void randomUniformData(long long arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = (rand() % (n * 10)) + 1;
    }
    sort(arr, arr + n);
}


int interpolationSearch(long long arr[], int n, long long x, long long &probes) {
    probes = 0;
    if (n <= 0) return -1;

    int low = 0, high = n - 1;

    while (low <= high && x >= arr[low] && x <= arr[high]) {
        probes++;

        if (low == high) {
            return (arr[low] == x) ? low : -1;
        }

        int pos = low + (int)(((double)(high - low) / (double)(arr[high] - arr[low])) * (double)(x - arr[low]));
        pos = (pos < low) ? low : (pos > high) ? high : pos;

        if (arr[pos] == x)
            return pos;
        else if (arr[pos] < x)
            low = pos + 1;
        else
            high = pos - 1;
    }

    return -1;
}


int main() {
    srand((unsigned)time(0));

    long long arr[TOTAL_RECORDS];
    randomUniformData(arr, TOTAL_RECORDS);

    // pick a random element that actually exists in the array
    int randomIndex = rand() % TOTAL_RECORDS;
    long long target = arr[randomIndex];

    long long probes;
    int foundIndex = interpolationSearch(arr, TOTAL_RECORDS, target, probes);

    cout << "Generated " << TOTAL_RECORDS << " dummy records." << endl;
    cout << "Searching for random element: " << target << endl;

    if (foundIndex != -1)
        cout << "Found at index: " << foundIndex << " (in " << probes << " probes)" << endl;
    else
        cout << "Element not found." << endl;

    return 0;
}
