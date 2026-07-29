#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <vector>
#include <limits>
#include <cctype>
using namespace std;


// Each algorithm file is pulled in inside its own namespace so we can reuse
// its functions (and keep its own standalone main()/consts) without any
// name clashes between files.
namespace BinarySearchDemo {
    #include "BinarySearch.cpp"
}
namespace InterpolationDemo {
    #include "Interpolation.cpp"
}
namespace MergeSortDemo {
    #include "MergeSort.cpp"
}
namespace QuickSortDemo {
    #include "QuickSort.cpp"
}
namespace SelectionSortDemo {
    #include "SelectionSort.cpp"
}


const int RECORD_COUNT = 100;

vector<long long> records;
bool isSortedFlag = false;


void generateRecords(int n) {
    records.resize(n);
    // reuse QuickSort's data generator so we start with unsorted data
    QuickSortDemo::randomUniformData(records.data(), n);
    isSortedFlag = false;
}

void flushInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void displayAllRecords() {
    if (records.empty()) {
        cout << "\nNo records available.\n";
        return;
    }

    cout << "\n--- Displaying " << records.size() << " Records ---\n";

    for (size_t i = 0; i < records.size(); i++) {
        cout << records[i] << " ";
        if ((i + 1) % 10 == 0) cout << "\n";
    }

    cout << "\n--- End of Records ---\n";
}

void sortRecordsMenu() {
    if (records.empty()) {
        cout << "\nNo records to sort.\n";
        return;
    }

    cout << "\n--- Sort Records ---\n";
    cout << "  1. Merge Sort\n";
    cout << "  2. Quick Sort\n";
    cout << "  3. Selection Sort\n";
    cout << "Choice: ";

    int choice;
    if (!(cin >> choice)) {
        flushInput();
        cout << "Invalid input.\n";
        return;
    }

    long long comparisons = 0, swaps = 0;
    int n = (int)records.size();

    switch (choice) {
        case 1: {
            vector<long long> buffer(n);
            MergeSortDemo::mergeSort(records.data(), buffer.data(), 0, n - 1, comparisons);
            cout << "Sorted using Merge Sort in " << comparisons << " comparisons.\n";
            break;
        }
        case 2:
            QuickSortDemo::quickSort(records.data(), 0, n - 1, comparisons, swaps);
            cout << "Sorted using Quick Sort: " << comparisons << " comparisons, "
                 << swaps << " swaps.\n";
            break;
        case 3:
            SelectionSortDemo::selectionSort(records.data(), n, comparisons, swaps);
            cout << "Sorted using Selection Sort: " << comparisons << " comparisons, "
                 << swaps << " swaps.\n";
            break;
        default:
            cout << "Invalid choice.\n";
            return;
    }

    isSortedFlag = true;
    cout << "Records are now sorted.\n";
    displayAllRecords();
}

void searchMenu() {
    if (records.empty()) {
        cout << "\nNo records available.\n";
        return;
    }

    if (!isSortedFlag) {
        cout << "\nRecords must be sorted before searching.\n";
        cout << "Sort records now? (y/n): ";
        char resp;
        cin >> resp;
        if (tolower(resp) == 'y') {
            sortRecordsMenu();
            if (!isSortedFlag) return;
        } else {
            return;
        }
    }

    cout << "\n--- Search for Number ---\n";
    cout << "  1. Binary Search\n";
    cout << "  2. Interpolation Search\n";
    cout << "Choice: ";

    int choice;
    if (!(cin >> choice)) {
        flushInput();
        cout << "Invalid input.\n";
        return;
    }

    cout << "Enter number to search for: ";
    long long target;
    if (!(cin >> target)) {
        flushInput();
        cout << "Invalid input.\n";
        return;
    }

    long long probes = 0;
    int idx = -1;
    string algoName;
    int n = (int)records.size();

    switch (choice) {
        case 1:
            idx = BinarySearchDemo::binarySearch(records.data(), n, target, probes);
            algoName = "Binary Search";
            break;
        case 2:
            idx = InterpolationDemo::interpolationSearch(records.data(), n, target, probes);
            algoName = "Interpolation Search";
            break;
        default:
            cout << "Invalid choice.\n";
            return;
    }

    cout << algoName << ": ";
    if (idx != -1)
        cout << "Found " << target << " at index " << idx << " (in " << probes << " probes).\n";
    else
        cout << target << " not found (in " << probes << " probes).\n";
}

void printMenu() {
    cout << "\n========================================\n";
    cout << "  Algorithm Demo Runner - CLI\n";
    cout << "========================================\n";
    cout << "  A. Display All Records\n";
    cout << "  B. Sort Records\n";
    cout << "  C. Search for Number\n";
    cout << "  D. Exit Application\n";
    cout << "========================================\n";
    cout << "Choice: ";
}

int main() {
    srand((unsigned)time(0));

    generateRecords(RECORD_COUNT);
    cout << "Generated " << RECORD_COUNT << " dummy records.\n";

    string input;
    char choice = ' ';

    do {
        printMenu();
        if (!(cin >> input)) break;
        choice = (char)toupper(input[0]);

        switch (choice) {
            case 'A': displayAllRecords(); break;
            case 'B': sortRecordsMenu();   break;
            case 'C': searchMenu();        break;
            case 'D': cout << "Goodbye!\n"; break;
            default:  cout << "Invalid choice, try again.\n";
        }
    } while (choice != 'D');

    return 0;
}