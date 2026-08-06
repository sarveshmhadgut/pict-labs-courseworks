#include <iostream>
#include <vector>
#include <omp.h>
#include <chrono>
using namespace std;
using namespace std::chrono;

// -------- Sequential --------
int minval_sequential(const vector<int>& arr) {
    int minval = arr[0];
    for (int val : arr)
        if (val < minval)
            minval = val;
    return minval;
}

int maxval_sequential(const vector<int>& arr) {
    int maxval = arr[0];
    for (int val : arr)
        if (val > maxval)
            maxval = val;
    return maxval;
}

int sum_sequential(const vector<int>& arr) {
    int sum = 0;
    for (int val : arr)
        sum += val;
    return sum;
}

double average_sequential(const vector<int>& arr) {
    return (double)sum_sequential(arr) / arr.size();
}

// -------- Parallel --------
int minval_parallel(const vector<int>& arr) {
    int minval = arr[0];

    #pragma omp parallel for reduction(min:minval)
    for (int i = 0; i < arr.size(); i++) {
        if (arr[i] < minval)
            minval = arr[i];
    }
    return minval;
}

int maxval_parallel(const vector<int>& arr) {
    int maxval = arr[0];

    #pragma omp parallel for reduction(max:maxval)
    for (int i = 0; i < arr.size(); i++) {
        if (arr[i] > maxval)
            maxval = arr[i];
    }
    return maxval;
}

int sum_parallel(const vector<int>& arr) {
    int sum = 0;

    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < arr.size(); i++) {
        sum += arr[i];
    }
    return sum;
}

double average_parallel(const vector<int>& arr) {
    return (double)sum_parallel(arr) / arr.size();
}

// -------- MAIN --------
int main() {
    int n = 100000;
    vector<int> arr(n);

    for (int i = 0; i < n; i++)
        arr[i]  = i + 1;

    auto start = high_resolution_clock::now();
    cout << "Min (seq): " << minval_sequential(arr) << endl;
    auto stop = high_resolution_clock::now();
    cout << "Time seq min: "
         << duration_cast<microseconds>(stop - start).count() << " us\n\n";

    start = high_resolution_clock::now();
    cout << "Max (seq): " << maxval_sequential(arr) << endl;
    stop = high_resolution_clock::now();
    cout << "Time seq max: "
         << duration_cast<microseconds>(stop - start).count() << " us\n\n";

    start = high_resolution_clock::now();
    cout << "Sum (seq): " << sum_sequential(arr) << endl;
    stop = high_resolution_clock::now();
    cout << "Time seq sum: "
         << duration_cast<microseconds>(stop - start).count() << " us\n\n";

    start = high_resolution_clock::now();
    cout << "Avg (seq): " << average_sequential(arr) << endl;
    stop = high_resolution_clock::now();
    cout << "Time seq avg: "
         << duration_cast<microseconds>(stop - start).count() << " us\n\n";

    // -------- Parallel --------

    start = high_resolution_clock::now();
    cout << "Min (par): " << minval_parallel(arr) << endl;
    stop = high_resolution_clock::now();
    cout << "Time par min: "
         << duration_cast<microseconds>(stop - start).count() << " us\n\n";

    start = high_resolution_clock::now();
    cout << "Max (par): " << maxval_parallel(arr) << endl;
    stop = high_resolution_clock::now();
    cout << "Time par max: "
         << duration_cast<microseconds>(stop - start).count() << " us\n\n";

    start = high_resolution_clock::now();
    cout << "Sum (par): " << sum_parallel(arr) << endl;
    stop = high_resolution_clock::now();
    cout << "Time par sum: "
         << duration_cast<microseconds>(stop - start).count() << " us\n\n";

    start = high_resolution_clock::now();
    cout << "Avg (par): " << average_parallel(arr) << endl;
    stop = high_resolution_clock::now();
    cout << "Time par avg: "
         << duration_cast<microseconds>(stop - start).count() << " us\n\n";

    return 0;
}

// OMP_PREFIX=$(brew --prefix libomp) && \
// clang++ -Xpreprocessor -fopenmp \
// -I"$OMP_PREFIX/include" reduction.cpp \
// -L"$OMP_PREFIX/lib" -Wl,-rpath,"$OMP_PREFIX/lib" \
// -lomp -o run_reduction
