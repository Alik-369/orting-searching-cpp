#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <vector>
using namespace std;
using namespace std::chrono;


const int TOTAL_RECORDS = 50000;


void ascendingData(long long arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = i * 10 + 5;
    }
}

void randomShuffledData(long long arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = (rand() % (n * 10)) + 1;
    }
}

// Builds the array position order that forces merge sort into the maximum
// possible number of comparisons: at every level of the recursive split,
// the values destined for the left half and right half are interleaved
// (rank 1 -> left, rank 2 -> right, rank 3 -> left, ...), so merging can
// never exhaust one side early and must compare almost every element.
vector<long long> worstCaseRanks(int n) {
    if (n <= 1) return vector<long long>(n, 1);
    int leftSize = (n + 1) / 2;
    int rightSize = n - leftSize;
    vector<long long> leftLocal = worstCaseRanks(leftSize);
    vector<long long> rightLocal = worstCaseRanks(rightSize);

    vector<int> leftMap(leftSize + 1), rightMap(rightSize + 1);
    int gi = 1, li = 1, ri = 1;
    while (li <= leftSize && ri <= rightSize) {
        leftMap[li++] = gi++;
        rightMap[ri++] = gi++;
    }
    while (li <= leftSize) leftMap[li++] = gi++;
    while (ri <= rightSize) rightMap[ri++] = gi++;

    vector<long long> result(n);
    for (int i = 0; i < leftSize; i++) result[i] = leftMap[(int)leftLocal[i]];
    for (int i = 0; i < rightSize; i++) result[leftSize + i] = rightMap[(int)rightLocal[i]];
    return result;
}

void worstCaseData(long long arr[], int n) {
    vector<long long> ranks = worstCaseRanks(n);
    for (int i = 0; i < n; i++) {
        arr[i] = ranks[i] * 10 + 5;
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


struct BenchResult {
    double totalMs;
    double avgNs;
    double avgComparisons;
};

BenchResult benchmarkCase(const long long original[], int n, int trials) {
    long long totalComparisons = 0;
    long long totalNs = 0;

    vector<long long> working(n);
    vector<long long> buffer(n); // reused scratch space across all trials

    for (int t = 0; t < trials; t++) {
        copy(original, original + n, working.begin());

        long long comparisons = 0;
        auto start = high_resolution_clock::now();
        mergeSort(working.data(), buffer.data(), 0, n - 1, comparisons);
        auto end = high_resolution_clock::now();

        totalComparisons += comparisons;
        totalNs += duration_cast<nanoseconds>(end - start).count();
    }

    double totalMs = totalNs / 1000000.0;
    double avgNs = totalNs / (double)trials;
    double avgComparisons = (double)totalComparisons / trials;

    return {totalMs, avgNs, avgComparisons};
}

int main() {
    srand((unsigned)time(0));

    long long arrBest[TOTAL_RECORDS];
    long long arrAvg[TOTAL_RECORDS];
    long long arrWorst[TOTAL_RECORDS];

    ascendingData(arrBest, TOTAL_RECORDS);
    randomShuffledData(arrAvg, TOTAL_RECORDS);
    worstCaseData(arrWorst, TOTAL_RECORDS);

    const int TRIALS = 20; // number of repeated sorts averaged per case

    BenchResult best = benchmarkCase(arrBest, TOTAL_RECORDS, TRIALS);
    BenchResult avg = benchmarkCase(arrAvg, TOTAL_RECORDS, TRIALS);
    BenchResult worst = benchmarkCase(arrWorst, TOTAL_RECORDS, TRIALS);

    cout << "\n" << string(100, '=') << endl;
    cout << "MERGE SORT - EXECUTION TIME TABLE (n = " << TOTAL_RECORDS
         << ", trials per case = " << TRIALS << ")" << endl;
    cout << string(100, '=') << endl;

    cout << left << setw(20) << "Case"
         << setw(20) << "Avg Comparisons"
         << setw(20) << "Total Time (ms)"
         << setw(20) << "Avg Time (ns)" << endl;
    cout << string(100, '-') << endl;

    cout << left << setw(20) << "Best Case"
         << setw(20) << fixed << setprecision(2) << best.avgComparisons
         << setw(20) << fixed << setprecision(4) << best.totalMs
         << setw(20) << fixed << setprecision(3) << best.avgNs << endl;

    cout << left << setw(20) << "Average Case"
         << setw(20) << fixed << setprecision(2) << avg.avgComparisons
         << setw(20) << fixed << setprecision(4) << avg.totalMs
         << setw(20) << fixed << setprecision(3) << avg.avgNs << endl;

    cout << left << setw(20) << "Worst Case"
         << setw(20) << fixed << setprecision(2) << worst.avgComparisons
         << setw(20) << fixed << setprecision(4) << worst.totalMs
         << setw(20) << fixed << setprecision(3) << worst.avgNs << endl;

    cout << string(100, '=') << endl;

    return 0;
}
