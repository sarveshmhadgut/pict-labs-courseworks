#include <iostream>
#include <cstdlib>
#include <chrono>
#include <cuda_runtime.h>
#include <omp.h>

using namespace std;
using namespace std::chrono;

#define TILE 16

// CUDA NAIVE
__global__ void matrixMulNaive(const int *a, const int *b, int *c, int N)
{
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    int col = blockIdx.x * blockDim.x + threadIdx.x;

    if (row < N && col < N)
    {
        int sum = 0;
        for (int k = 0; k < N; k++)
            sum += a[row * N + k] * b[k * N + col];
        c[row * N + col] = sum;
    }
}

// CUDA TILED
__global__ void matrixMulTiled(const int *a, const int *b, int *c, int N)
{
    __shared__ int tileA[TILE][TILE];
    __shared__ int tileB[TILE][TILE];

    int row = blockIdx.y * TILE + threadIdx.y;
    int col = blockIdx.x * TILE + threadIdx.x;

    int sum = 0;

    for (int t = 0; t < (N + TILE - 1) / TILE; t++)
    {
        if (row < N && t * TILE + threadIdx.x < N)
            tileA[threadIdx.y][threadIdx.x] = a[row * N + t * TILE + threadIdx.x];
        else
            tileA[threadIdx.y][threadIdx.x] = 0;

        if (col < N && t * TILE + threadIdx.y < N)
            tileB[threadIdx.y][threadIdx.x] = b[(t * TILE + threadIdx.y) * N + col];
        else
            tileB[threadIdx.y][threadIdx.x] = 0;

        __syncthreads();

        for (int k = 0; k < TILE; k++)
            sum += tileA[threadIdx.y][k] * tileB[k][threadIdx.x];

        __syncthreads();
    }

    if (row < N && col < N)
        c[row * N + col] = sum;
}

// CPU
void matrixMulCPU(const int *a, const int *b, int *c, int N)
{
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
        {
            int sum = 0;
            for (int k = 0; k < N; k++)
                sum += a[i * N + k] * b[k * N + j];
            c[i * N + j] = sum;
        }
}

// OPENMP
void matrixMulOMP(const int *a, const int *b, int *c, int N)
{
#pragma omp parallel for collapse(2)
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
        {
            int sum = 0;
            for (int k = 0; k < N; k++)
                sum += a[i * N + k] * b[k * N + j];
            c[i * N + j] = sum;
        }
}

// main
int main()
{
    int sizes[] = {128, 256, 512, 768, 1024};
    int numSizes = sizeof(sizes) / sizeof(sizes[0]);
    const int runs = 10;

    cout << "Size,CPU_ms,OpenMP_ms,NaiveGPU_ms,TiledGPU_ms\n";

    for (int s = 0; s < numSizes; s++)
    {
        int N = sizes[s];
        int size = N * N;

        int *A = new int[size];
        int *B = new int[size];
        int *C = new int[size];

        for (int i = 0; i < size; i++)
        {
            A[i] = rand() % 10;
            B[i] = rand() % 10;
        }

        // ---- CPU ----
        auto t0 = high_resolution_clock::now();
        matrixMulCPU(A, B, C, N);
        auto t1 = high_resolution_clock::now();
        double cpu_ms = duration_cast<microseconds>(t1 - t0).count() / 1000.0;

        // ---- OpenMP ----
        t0 = high_resolution_clock::now();
        matrixMulOMP(A, B, C, N);
        t1 = high_resolution_clock::now();
        double omp_ms = duration_cast<microseconds>(t1 - t0).count() / 1000.0;

        // ---- CUDA setup ----
        int *d_A, *d_B, *d_C;
        cudaMalloc(&d_A, size * sizeof(int));
        cudaMalloc(&d_B, size * sizeof(int));
        cudaMalloc(&d_C, size * sizeof(int));

        cudaMemcpy(d_A, A, size * sizeof(int), cudaMemcpyHostToDevice);
        cudaMemcpy(d_B, B, size * sizeof(int), cudaMemcpyHostToDevice);

        dim3 threads(TILE, TILE);
        dim3 blocks((N + TILE - 1) / TILE, (N + TILE - 1) / TILE);

        cudaEvent_t sE, eE;
        cudaEventCreate(&sE);
        cudaEventCreate(&eE);

        float naive_total = 0, tiled_total = 0;

        // Naive CUDA
        for (int i = 0; i < runs; i++)
        {
            cudaEventRecord(sE);
            matrixMulNaive<<<blocks, threads>>>(d_A, d_B, d_C, N);
            cudaEventRecord(eE);
            cudaEventSynchronize(eE);

            float ms;
            cudaEventElapsedTime(&ms, sE, eE);
            naive_total += ms;
        }

        // Tiled CUDA
        for (int i = 0; i < runs; i++)
        {
            cudaEventRecord(sE);
            matrixMulTiled<<<blocks, threads>>>(d_A, d_B, d_C, N);
            cudaEventRecord(eE);
            cudaEventSynchronize(eE);

            float ms;
            cudaEventElapsedTime(&ms, sE, eE);
            tiled_total += ms;
        }

        cout << N << ","
             << cpu_ms << ","
             << omp_ms << ","
             << (naive_total / runs) << ","
             << (tiled_total / runs)
             << "\n";

        delete[] A;
        delete[] B;
        delete[] C;

        cudaFree(d_A);
        cudaFree(d_B);
        cudaFree(d_C);
    }

    return 0;
}
