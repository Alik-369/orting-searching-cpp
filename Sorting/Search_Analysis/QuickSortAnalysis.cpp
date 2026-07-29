#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <chrono>
#include <iomanip>
using namespace std;
using namespace std::chrono;


const int TOTAL_RECORDS = 50000; // kept modest since worst case is O(n^2) and recurses n levels deep


// Recursively builds an array for which Lomuto partition (pivot = last element)
// always splits the current range into two (nearly) equal halves -> best case, O(n log n).
// vlo..vhi is the set of distinct rank values that must fill positions lo..hi.
//
// Subtlety: after a partition, Lomuto swaps the pivot from position hi down to its
// final resting spot p, which shifts the "greater than pivot" sub-range by one slot
// once recursion reaches it. A left child is never touched by that swap, but a right
// child is, so its pivot has to be pre-placed at the FRONT of its construction range
// (rotated = true) instead of the back, so it lands correctly at the real hi once the
// parent's swap runs.
void buildBalanced(long long arr[], int lo, int hi, long long vlo, long long vhi, bool rotated) {
    if (lo > hi) return;
    if (lo == hi) { arr[lo] = vlo; return; }

    int size = hi - lo + 1;
    int leftSize = size / 2;
    long long pivotVal = vlo + leftSize;

    if (!rotated) {
        arr[hi] = pivotVal;
        buildBalanced(arr, lo, lo + leftSize - 1, vlo, pivotVal - 1, false);   // left child
        buildBalanced(arr, lo + leftSize, hi - 1, pivotVal + 1, vhi, true);   // right child
    } else {
        arr[lo] = pivotVal;
        buildBalanced(arr, lo + 1, lo + leftSize, vlo, pivotVal - 1, false);       // left child
        buildBalanced(arr, lo + leftSize + 1, hi, pivotVal + 1, vhi, true);         // right child
    }
}

void bestCaseData(long long arr[], int n) {
    buildBalanced(arr, 0, n - 1, 0, n - 1, false);
}

void randomData(long long arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = (rand() % (n * 10)) + 1; // average case
    }
}

void sortedData(long long arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = i; // already ascending -> worst case for a last-element pivot (max imbalance every split)
    }
}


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

void quickSort(long long arr[], int lo, int hi, long long &comparisons, long long &swaps,
               int depth, int &maxDepth) {
    if (depth > maxDepth) maxDepth = depth;

    if (lo < hi) {
        int p = partition(arr, lo, hi, comparisons, swaps);
        quickSort(arr, lo, p - 1, comparisons, swaps, depth + 1, maxDepth);
        quickSort(arr, p + 1, hi, comparisons, swaps, depth + 1, maxDepth);
    }
}


struct BenchResult {
    double totalMs;
    long long comparisons;
    long long swaps;
    int maxDepth;
};

BenchResult benchmarkCase(long long arr[], int n) {
    long long comparisons = 0, swaps = 0;
    int maxDepth = 0;

    auto start = high_resolution_clock::now();
    quickSort(arr, 0, n - 1, comparisons, swaps, 0, maxDepth);
    auto end = high_resolution_clock::now();

    auto duration = duration_cast<microseconds>(end - start);
    double totalMs = duration.count() / 1000.0;

    return {totalMs, comparisons, swaps, maxDepth};
}

int main() {
    srand((unsigned)time(0));

    long long arrBest[TOTAL_RECORDS];
    long long arrAvg[TOTAL_RECORDS];
    long long arrWorst[TOTAL_RECORDS];

    bestCaseData(arrBest, TOTAL_RECORDS);
    randomData(arrAvg, TOTAL_RECORDS);
    sortedData(arrWorst, TOTAL_RECORDS);

    BenchResult best = benchmarkCase(arrBest, TOTAL_RECORDS);
    BenchResult avg = benchmarkCase(arrAvg, TOTAL_RECORDS);
    BenchResult worst = benchmarkCase(arrWorst, TOTAL_RECORDS);

    cout << "\n" << string(100, '=') << endl;
    cout << "QUICK SORT - EXECUTION TIME TABLE (n = " << TOTAL_RECORDS << ")" << endl;
    cout << string(100, '=') << endl;

    cout << left << setw(20) << "Case"
         << setw(18) << "Comparisons"
         << setw(12) << "Swaps"
         << setw(15) << "Max Depth"
         << setw(20) << "Total Time (ms)" << endl;
    cout << string(100, '-') << endl;

    cout << left << setw(20) << "Best Case"
         << setw(18) << best.comparisons
         << setw(12) << best.swaps
         << setw(15) << best.maxDepth
         << setw(20) << fixed << setprecision(4) << best.totalMs << endl;

    cout << left << setw(20) << "Average Case"
         << setw(18) << avg.comparisons
         << setw(12) << avg.swaps
         << setw(15) << avg.maxDepth
         << setw(20) << fixed << setprecision(4) << avg.totalMs << endl;

    cout << left << setw(20) << "Worst Case"
         << setw(18) << worst.comparisons
         << setw(12) << worst.swaps
         << setw(15) << worst.maxDepth
         << setw(20) << fixed << setprecision(4) << worst.totalMs << endl;

    cout << string(100, '=') << endl;
    cout << "\nNote: Best Case uses a specially constructed array whose pivot (always the\n"
         << "last element of the current range) splits every partition into two equal\n"
         << "halves, giving O(n log n) comparisons and a recursion depth of ~log2(n).\n"
         << "Worst Case is an already-sorted array, so the last element is always the\n"
         << "maximum: every partition is maximally unbalanced (0 vs n-1), giving O(n^2)\n"
         << "comparisons and a recursion depth of ~n." << endl;

    return 0;
}
