// %%writefile reduction.cpp
#include <iostream>
#include <vector>
#include <omp.h>
#include <chrono>

using namespace std;
using namespace std::chrono;

int min_sequential(const vector<int>& arr) {
    int minval = arr[0];

    for (int val : arr) {
        if (val < minval) {
            minval = val;
        }
    }

    return minval;
}

int max_sequential(const vector<int>& arr) {
    int maxval = arr[0];

    for (int val : arr) {
        if (val > maxval) {
            maxval = val;
        }
    }

    return maxval;
}

long long sum_sequential(const vector<int>& arr) {
    long long sum = 0;

    for (int val : arr) {
        sum += val;
    }

    return sum;
}

double avg_sequential(const vector<int>& arr) {
    return (double)sum_sequential(arr) / arr.size();
}

int min_parallel(const vector<int>& arr) {
    int minval = arr[0];

    #pragma omp parallel for reduction(min:minval)
    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] < minval) {
            minval = arr[i];
        }
    }

    return minval;
}

int max_parallel(const vector<int>& arr) {
    int maxval = arr[0];

    #pragma omp parallel for reduction(max:maxval)
    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] > maxval) {
            maxval = arr[i];
        }
    }

    return maxval;
}

long long sum_parallel(const vector<int>& arr) {
    long long sum = 0;

    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < arr.size(); i++) {
        sum += arr[i];
    }

    return sum;
}

double avg_parallel(const vector<int>& arr) {
    return (double)sum_parallel(arr) / arr.size();
}

int main() {
    int n = 10000000;

    vector<int> arr(n);

    for (int i = 0; i < n; i++) {
        arr[i] = i + 1;
    }

    auto start = high_resolution_clock::now();
    int min_seq = min_sequential(arr);
    auto stop = high_resolution_clock::now();

    cout << "Sequential Min: " << min_seq << endl;
    cout << "Sequential Min Time: "
         << duration_cast<milliseconds>(
                stop - start
            ).count()
         << " ms\n\n";

    start = high_resolution_clock::now();
    int min_par = min_parallel(arr);
    stop = high_resolution_clock::now();

    cout << "Parallel Min: " << min_par << endl;
    cout << "Parallel Min Time: "
         << duration_cast<milliseconds>(
                stop - start
            ).count()
         << " ms\n\n";

    start = high_resolution_clock::now();
    int max_seq = max_sequential(arr);
    stop = high_resolution_clock::now();

    cout << "Sequential Max: " << max_seq << endl;
    cout << "Sequential Max Time: "
         << duration_cast<milliseconds>(
                stop - start
            ).count()
         << " ms\n\n";

    start = high_resolution_clock::now();
    int max_par = max_parallel(arr);
    stop = high_resolution_clock::now();

    cout << "Parallel Max: " << max_par << endl;
    cout << "Parallel Max Time: "
         << duration_cast<milliseconds>(
                stop - start
            ).count()
         << " ms\n\n";

    start = high_resolution_clock::now();
    double avg_seq = avg_sequential(arr);
    stop = high_resolution_clock::now();

    cout << "Sequential Avg: " << avg_seq << endl;
    cout << "Sequential Avg Time: "
         << duration_cast<milliseconds>(
                stop - start
            ).count()
         << " ms\n\n";

    start = high_resolution_clock::now();
    double avg_par = avg_parallel(arr);
    stop = high_resolution_clock::now();

    cout << "Parallel Avg: " << avg_par << endl;
    cout << "Parallel Avg Time: "
         << duration_cast<milliseconds>(
                stop - start
            ).count()
         << " ms\n\n";
}
