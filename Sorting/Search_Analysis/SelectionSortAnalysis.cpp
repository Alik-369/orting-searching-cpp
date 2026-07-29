#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <vector>
using namespace std;
using namespace std::chrono;


const int TOTAL_RECORDS = 50000; // kept smaller than interpolation demo since selection sort is O(n^2)


void sortedData(long long arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = i * 10 + 5; // already ascending -> best case (fewest swaps)
    }
}

void randomData(long long arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = (rand() % (n * 10)) + 1; // average case
    }
}

// Reverse-sorted data is NOT the true worst case for selection sort's swap
// count: each swap during a descending pass tends to place the displaced
// large value directly into its correct final slot, so no-swap iterations
// alternate with swap iterations, capping the total at roughly n/2 swaps.
//
// The genuine worst case is a cyclic shift, e.g. [2, 3, 4, ..., n, 1]: the
// current minimum is never already sitting at index i, so a swap is forced
// on nearly every iteration, driving the count up to the true maximum of
// n - 1 swaps.
void cyclicShiftData(long long arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        arr[i] = (i + 2) * 10;
    }
    arr[n - 1] = 10; // wrap the smallest value to the end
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


struct BenchResult {
    double totalMs;
    long long comparisons;
    long long swaps;
};

// Runs `trials` sorts on fresh copies of `original` and averages the timing.
// One extra untimed warm-up run is done first so whichever case happens to
// be benchmarked first doesn't unfairly pay a CPU/cache "cold start" cost
// that has nothing to do with the data itself.
BenchResult benchmarkCase(const long long original[], int n, int trials) {
    vector<long long> work(n);
    long long comparisons, swaps;

    // warm-up (not timed)
    copy(original, original + n, work.begin());
    selectionSort(work.data(), n, comparisons, swaps);

    long long totalUs = 0;
    for (int t = 0; t < trials; t++) {
        copy(original, original + n, work.begin());
        auto start = high_resolution_clock::now();
        selectionSort(work.data(), n, comparisons, swaps);
        auto end = high_resolution_clock::now();
        totalUs += duration_cast<microseconds>(end - start).count();
    }

    double totalMs = totalUs / 1000.0;
    return {totalMs / trials, comparisons, swaps};
}

int main() {
    srand((unsigned)time(0));

    long long arrBest[TOTAL_RECORDS];
    long long arrAvg[TOTAL_RECORDS];
    long long arrWorst[TOTAL_RECORDS];

    sortedData(arrBest, TOTAL_RECORDS);
    randomData(arrAvg, TOTAL_RECORDS);
    cyclicShiftData(arrWorst, TOTAL_RECORDS);

    const int TRIALS = 5; // number of repeated sorts averaged per case

    BenchResult best = benchmarkCase(arrBest, TOTAL_RECORDS, TRIALS);
    BenchResult avg = benchmarkCase(arrAvg, TOTAL_RECORDS, TRIALS);
    BenchResult worst = benchmarkCase(arrWorst, TOTAL_RECORDS, TRIALS);

    cout << "\n" << string(100, '=') << endl;
    cout << "SELECTION SORT - EXECUTION TIME TABLE (n = " << TOTAL_RECORDS
         << ", trials per case = " << TRIALS << ")" << endl;
    cout << string(100, '=') << endl;

    cout << left << setw(20) << "Case"
         << setw(20) << "Comparisons"
         << setw(15) << "Swaps"
         << setw(20) << "Avg Time (ms)" << endl;
    cout << string(100, '-') << endl;

    cout << left << setw(20) << "Best Case"
         << setw(20) << best.comparisons
         << setw(15) << best.swaps
         << setw(20) << fixed << setprecision(4) << best.totalMs << endl;

    cout << left << setw(20) << "Average Case"
         << setw(20) << avg.comparisons
         << setw(15) << avg.swaps
         << setw(20) << fixed << setprecision(4) << avg.totalMs << endl;

    cout << left << setw(20) << "Worst Case"
         << setw(20) << worst.comparisons
         << setw(15) << worst.swaps
         << setw(20) << fixed << setprecision(4) << worst.totalMs << endl;

    cout << string(100, '=') << endl;
    

    return 0;
}