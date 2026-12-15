#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

using namespace std;

// Insertion Sort
void insertionSort(vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

// Heap Sort
void heapify(vector<int>& arr, int n, int i) {
    int largest = i, l = 2 * i + 1, r = 2 * i + 2;
    if (l < n && arr[l] > arr[largest]) largest = l;
    if (r < n && arr[r] > arr[largest]) largest = r;
    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    for (int i = n / 2 - 1; i >= 0; --i) heapify(arr, n, i);
    for (int i = n - 1; i > 0; --i) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

// Generation 0 - rand, 1 - sort, 2 - rev
vector<int> makeArray(int n, int type, mt19937& rng) {
    uniform_int_distribution<int> dist(0, n * 10);
    vector<int> a(n);
    for (int i = 0; i < n; ++i) a[i] = dist(rng);

    if (type == 1) {
        sort(a.begin(), a.end());
    } else if (type == 2) {
        sort(a.begin(), a.end(), greater<int>());
    }
    return a;
}


double measureTime(void (*sortFunc)(vector<int>&), int n, int type, int runs) {
    mt19937 rng(42);
    double totalUs = 0.0;

    for (int k = 0; k < runs; ++k) {
        vector<int> arr = makeArray(n, type, rng);

        auto start = chrono::high_resolution_clock::now();
        sortFunc(arr);
        auto end = chrono::high_resolution_clock::now();

        totalUs += chrono::duration<double, micro>(end - start).count();
    }
    return totalUs / runs;
}

int main() {
    ofstream file("results_ins_and_heap.csv");
    file << "size;insertion rand;insertion sort;insertion rev;heap rand;heap sort;heap rev\n";
    file << fixed << setprecision(3);

    vector<int> sizes = {10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000};

    for (int n : sizes) {
        int runs = (n <= 1000) ? 1000 : 100;

        double insRand  = measureTime(insertionSort, n, 0, runs);
        double insSort  = measureTime(insertionSort, n, 1, runs);
        double insRev   = measureTime(insertionSort, n, 2, runs);

        double heapRand = measureTime(heapSort, n, 0, runs);
        double heapSortTime = measureTime(heapSort, n, 1, runs);
        double heapRev  = measureTime(heapSort, n, 2, runs);

        file << n << ";"
             << insRand << ";" << insSort << ";" << insRev << ";"
             << heapRand << ";" << heapSortTime << ";" << heapRev << "\n";
        
        cout << "Test for size " << n << " complete" << endl;
    }

    cout << "File results_ins_and_heap.csv was create without errors!\n";
    return 0;
}