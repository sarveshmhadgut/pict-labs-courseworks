#include <iostream>
#include <vector>
#include <cstdlib>
#include <omp.h>
using namespace std;

// Utility
void generateArray(vector<int> &arr, int size)
{
    arr.resize(size);
    for (int i = 0; i < size; i++)
        arr[i] = rand() % 10000;
}

// Sequential Bubble Sort
void bubbleSortSequential(vector<int> &arr)
{
    int n = arr.size();
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// Parallel Bubble Sort (Odd-Even)
void bubbleSortParallel(vector<int> &arr)
{
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
#pragma omp parallel for
        for (int j = (i % 2); j < n - 1; j += 2)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// Merge
void merge(vector<int> &arr, int left, int mid, int right)
{
    vector<int> temp(right - left + 1);

    int i = left, j = mid + 1, k = 0;

    while (i <= mid && j <= right)
    {
        if (arr[i] < arr[j])
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }

    while (i <= mid)
        temp[k++] = arr[i++];
    while (j <= right)
        temp[k++] = arr[j++];

    for (int t = 0; t < k; t++)
        arr[left + t] = temp[t];
}

// Sequential Merge Sort
void mergeSortSequential(vector<int> &arr, int left, int right)
{
    if (left >= right)
        return;

    int mid = (left + right) / 2;
    mergeSortSequential(arr, left, mid);
    mergeSortSequential(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

// Parallel Merge Sort (Task-based)
void mergeSortParallel(vector<int> &arr, int left, int right, int depth = 0)
{
    if (left >= right)
        return;

    int mid = (left + right) / 2;

    if (depth < 4)
    {
#pragma omp task shared(arr)
        mergeSortParallel(arr, left, mid, depth + 1);

#pragma omp task shared(arr)
        mergeSortParallel(arr, mid + 1, right, depth + 1);

#pragma omp taskwait
    }
    else
    {
        mergeSortSequential(arr, left, mid);
        mergeSortSequential(arr, mid + 1, right);
    }

    merge(arr, left, mid, right);
}

// Wrapper for parallel merge sort
void runParallelMergeSort(vector<int> &arr)
{
#pragma omp parallel
    {
#pragma omp single
        mergeSortParallel(arr, 0, arr.size() - 1);
    }
}

// main
int main()
{
    const int SIZE = 5000;
    vector<int> original;

    generateArray(original, SIZE);

    vector<int> a1 = original, a2 = original;
    vector<int> a3 = original, a4 = original;

    double t1, t2;

    // Sequential Bubble
    t1 = omp_get_wtime();
    bubbleSortSequential(a1);
    t2 = omp_get_wtime();
    cout << "Sequential Bubble Sort Time: " << (t2 - t1) * 1000 << " ms\n";

    // Parallel Bubble
    t1 = omp_get_wtime();
    bubbleSortParallel(a2);
    t2 = omp_get_wtime();
    cout << "Parallel Bubble Sort Time: " << (t2 - t1) * 1000 << " ms\n";

    // Sequential Merge
    t1 = omp_get_wtime();
    mergeSortSequential(a3, 0, SIZE - 1);
    t2 = omp_get_wtime();
    cout << "Sequential Merge Sort Time: " << (t2 - t1) * 1000 << " ms\n";

    // Parallel Merge
    t1 = omp_get_wtime();
    runParallelMergeSort(a4);
    t2 = omp_get_wtime();
    cout << "Parallel Merge Sort Time: " << (t2 - t1) * 1000 << " ms\n";

    return 0;
}

// OMP_PREFIX=$(brew --prefix libomp) && \
// clang++ -Xpreprocessor -fopenmp \
// -I"$OMP_PREFIX/include" sorting.cpp \
// -L"$OMP_PREFIX/lib" -Wl,-rpath,"$OMP_PREFIX/lib" \
// -lomp -o run_sorting
