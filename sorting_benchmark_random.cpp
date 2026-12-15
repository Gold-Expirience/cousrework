#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

using namespace std;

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

void stdSort(vector<int>& arr) {
    sort(arr.begin(), arr.end());
}

vector<int> makeRandomArray(int n, mt19937& rng) {
    uniform_int_distribution<int> dist(0, n * 10);
    vector<int> a(n);
    for (int i = 0; i < n; ++i) a[i] = dist(rng);
    return a;
}

double measureTime(void (*sortFunc)(vector<int>&), int n, int runs) {
    mt19937 rng(42);
    double totalUs = 0.0;

    for (int k = 0; k < runs; ++k) {
        vector<int> arr = makeRandomArray(n, rng);

        auto start = chrono::high_resolution_clock::now();
        sortFunc(arr);
        auto end = chrono::high_resolution_clock::now();

        totalUs += chrono::duration<double, micro>(end - start).count();
    }
    return totalUs / runs;
}

int main() {
    const int RUNS = 10000;
    vector<int> sizes = {10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000};

    ofstream file("results_rand.csv");
    file << "size;insertion sort;heap sort;sort\n";
    file << fixed << setprecision(3);

    for (int n : sizes) {
        int runs = (n <= 1000) ? 10000 : (n <= 2000 ? 1000 : 100);
        
        double insTime  = measureTime(insertionSort, n, RUNS);
        double heapTime = measureTime(heapSort, n, RUNS);
        double stdTime  = measureTime(stdSort, n, RUNS);

        file << n << ";"
             << insTime << ";" << heapTime << ";" << stdTime << "\n";
        file.flush();

        cout << "Test for size " << n << " complete" << endl;
    }

    cout << "File results_rand.csv was created without errors!\n";
    return 0;
}