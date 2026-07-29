#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <vector>
using namespace std;
using namespace std::chrono;


const int TOTAL_RECORDS = 1000;


void uniformData(long long arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = i * 10 + 5;
    }
}

void randomUniformData(long long arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = (rand() % (n * 10)) + 1;
    }
    sort(arr, arr + n);
}


void skewedWorstCaseData(long long arr[], int n) {
    int clusterSize = (int)(n * 0.9);
    for (int i = 0; i < clusterSize; i++) {
        arr[i] = i;                     // dense cluster near the start
    }
    for (int i = clusterSize; i < n; i++) {
        long long tailIndex = i - clusterSize + 1;
        arr[i] = clusterSize + tailIndex * ((long long)n * 1000); // sparse, far-flung tail
    }
   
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
        interpolationSearch(arr, n, t, probes);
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

    long long arrBest[TOTAL_RECORDS];
    long long arrAvg[TOTAL_RECORDS];
    long long arrWorst[TOTAL_RECORDS];

    uniformData(arrBest, TOTAL_RECORDS);
    randomUniformData(arrAvg, TOTAL_RECORDS);
    skewedWorstCaseData(arrWorst, TOTAL_RECORDS);

    const int NUM_TARGETS = 20000; // number of distinct targets averaged per case

    // Best case: always search for the minimum -> pos estimate always exact.
    vector<long long> bestTargets(NUM_TARGETS, arrBest[0]);

    // Average case: many different randomly chosen existing values.
    vector<long long> avgTargets;
    for (int i = 0; i < NUM_TARGETS; i++) {
        avgTargets.push_back(arrAvg[rand() % TOTAL_RECORDS]);
    }

    // Worst case: many different randomly chosen values from the skewed array.
    vector<long long> worstTargets;
    for (int i = 0; i < NUM_TARGETS; i++) {
        worstTargets.push_back(arrWorst[rand() % TOTAL_RECORDS]);
    }

    BenchResult best = benchmarkCase(arrBest, TOTAL_RECORDS, bestTargets);
    BenchResult avg = benchmarkCase(arrAvg, TOTAL_RECORDS, avgTargets);
    BenchResult worst = benchmarkCase(arrWorst, TOTAL_RECORDS, worstTargets);

    cout << "\n" << string(100, '=') << endl;
    cout << "INTERPOLATION SEARCH - EXECUTION TIME TABLE (n = " << TOTAL_RECORDS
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
