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


void randomUniformData(long long arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = (rand() % (n * 10)) + 1;
    }
    sort(arr, arr + n);
}


int binarySearch(long long arr[], int n, long long x, long long &probes) {
    probes = 0;
    int low = 0, high = n - 1;

    while (low <= high) {
        probes++;
        int mid = low + (high - low) / 2;

        if (arr[mid] == x)
            return mid;
        else if (arr[mid] < x)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}


struct BenchResult {
    double totalMs;
    double avgNs;
    double avgProbes;
};

BenchResult benchmarkCase(long long arr[], int n, const vector<long long> &targets) {
    long long probes;
    long long totalProbes = 0;

    auto start = high_resolution_clock::now();
    for (long long t : targets) {
        binarySearch(arr, n, t, probes);
        totalProbes += probes;
    }
    auto end = high_resolution_clock::now();

    auto duration = duration_cast<nanoseconds>(end - start);
    double totalMs = duration.count() / 1000000.0;
    double avgNs = duration.count() / (double)targets.size();
    double avgProbes = (double)totalProbes / targets.size();

    return {totalMs, avgNs, avgProbes};
}

int main() {
    srand((unsigned)time(0));

    long long arr[TOTAL_RECORDS];
    randomUniformData(arr, TOTAL_RECORDS);

    const int NUM_TARGETS = 20000; // number of distinct targets averaged per case

    // Best case: always the middle element -> found on the very first probe.
    long long middleValue = arr[(TOTAL_RECORDS - 1) / 2];
    vector<long long> bestTargets(NUM_TARGETS, middleValue);

    // Average case: many different randomly chosen existing values.
    vector<long long> avgTargets;
    for (int i = 0; i < NUM_TARGETS; i++) {
        avgTargets.push_back(arr[rand() % TOTAL_RECORDS]);
    }

    // Worst case: a value guaranteed NOT to be in the array, forcing the
    // search to go all the way down to the maximum possible depth.
    long long missingValue = arr[TOTAL_RECORDS - 1] + 1;
    vector<long long> worstTargets(NUM_TARGETS, missingValue);

    BenchResult best = benchmarkCase(arr, TOTAL_RECORDS, bestTargets);
    BenchResult avg = benchmarkCase(arr, TOTAL_RECORDS, avgTargets);
    BenchResult worst = benchmarkCase(arr, TOTAL_RECORDS, worstTargets);

    cout << "\n" << string(100, '=') << endl;
    cout << "BINARY SEARCH - EXECUTION TIME TABLE (n = " << TOTAL_RECORDS
         << ", targets per case = " << NUM_TARGETS << ")" << endl;
    cout << string(100, '=') << endl;

    cout << left << setw(20) << "Case"
         << setw(18) << "Avg Probes"
         << setw(20) << "Total Time (ms)"
         << setw(20) << "Avg Time (ns)" << endl;
    cout << string(100, '-') << endl;

    cout << left << setw(20) << "Best Case"
         << setw(18) << fixed << setprecision(2) << best.avgProbes
         << setw(20) << fixed << setprecision(4) << best.totalMs
         << setw(20) << fixed << setprecision(3) << best.avgNs << endl;

    cout << left << setw(20) << "Average Case"
         << setw(18) << fixed << setprecision(2) << avg.avgProbes
         << setw(20) << fixed << setprecision(4) << avg.totalMs
         << setw(20) << fixed << setprecision(3) << avg.avgNs << endl;

    cout << left << setw(20) << "Worst Case"
         << setw(18) << fixed << setprecision(2) << worst.avgProbes
         << setw(20) << fixed << setprecision(4) << worst.totalMs
         << setw(20) << fixed << setprecision(3) << worst.avgNs << endl;

    cout << string(100, '=') << endl;

    return 0;
}
