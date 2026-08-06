#include <cuda_runtime.h>
#include <device_launch_parameters.h>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>
#include <string>
#include <chrono>
#include <random>

using namespace std;
using namespace std::chrono;

#define ASCII_SIZE 256

// GPU kernels
__global__ void countFrequencyKernel(const char* input, int n, int* freq) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    if (idx < n) atomicAdd(&freq[(unsigned char)input[idx]], 1);
}

__global__ void computeLengths(const char* input, int n,
                               const unsigned char* code_len,
                               int* out_len_bits) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < n) out_len_bits[i] = code_len[(unsigned char)input[i]];
}

__global__ void writeBits(const char* input, int n,
                         const unsigned int* code_bits,
                         const unsigned char* code_len,
                         const int* offsets,
                         unsigned char* out_bytes) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= n) return;

    unsigned char c = (unsigned char)input[i];
    unsigned int bits = code_bits[c];
    int len = code_len[c];
    int off = offsets[i];

    for (int b = 0; b < len; b++) {
        int bit = (bits >> b) & 1u;
        int pos = off + b;
        int byte_idx = pos >> 3;
        int bit_idx  = pos & 7;

        if (bit)
            out_bytes[byte_idx] |= (1u << bit_idx);
        else
            out_bytes[byte_idx] &= ~(1u << bit_idx);
    }
}

// Huffman
struct Node {
    char ch; int freq;
    Node *left, *right;
    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
    Node(Node* l, Node* r) : ch('\0'), freq(l->freq + r->freq), left(l), right(r) {}
};

struct Compare {
    bool operator()(Node* a, Node* b) { return a->freq > b->freq; }
};

Node* buildTree(int freq[]) {
    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (int i = 0; i < ASCII_SIZE; i++)
        if (freq[i] > 0) pq.push(new Node((char)i, freq[i]));

    if (pq.size() == 1) {
        Node* only = pq.top(); pq.pop();
        return new Node(only, new Node('\0', 0));
    }

    while (pq.size() > 1) {
        Node* l = pq.top(); pq.pop();
        Node* r = pq.top(); pq.pop();
        pq.push(new Node(l, r));
    }
    return pq.top();
}

void gen(Node* root, string s, unordered_map<char,string>& mp) {
    if (!root) return;
    if (!root->left && !root->right)
        mp[root->ch] = s.empty() ? "0" : s;
    gen(root->left, s + "0", mp);
    gen(root->right, s + "1", mp);
}

void buildTables(const unordered_map<char,string>& mp,
                 unsigned int code_bits[ASCII_SIZE],
                 unsigned char code_len[ASCII_SIZE]) {
    for (int i = 0; i < ASCII_SIZE; i++) {
        code_bits[i] = 0; code_len[i] = 0;
    }
    for (auto &p : mp) {
        unsigned char c = (unsigned char)p.first;
        const string& s = p.second;
        unsigned int bits = 0;
        for (int i = 0; i < (int)s.size(); i++)
            if (s[i] == '1') bits |= (1u << i);
        code_bits[c] = bits;
        code_len[c]  = (unsigned char)s.size();
    }
}

void exclusivePrefixSum(const vector<int>& in, vector<int>& out) {
    out.resize(in.size());
    int sum = 0;
    for (size_t i = 0; i < in.size(); i++) {
        out[i] = sum;
        sum += in[i];
    }
}

string encodeCPU(const string& text,
                 const unordered_map<char,string>& mp) {
    string out;
    out.reserve(text.size() * 2);
    for (char c : text) out += mp.at(c);
    return out;
}

// Random text generator
string generateText(int n) {
    static const string alphabet =
        "abcdefghijklmnopqrstuvwxyz     "; // spaces increase compression
    static std::mt19937 rng(123);
    std::uniform_int_distribution<int> dist(0, (int)alphabet.size()-1);

    string s(n, 'a');
    for (int i = 0; i < n; i++) s[i] = alphabet[dist(rng)];
    return s;
}

// main
int main() {
    vector<int> sizes = {1<<10, 1<<12, 1<<14, 1<<16, 1<<18}; // 1K → 256K

    cout << "Size,CPU_ms,GPU_kernel_ms,GPU_e2e_ms,Speedup_kernel,Speedup_e2e\n";

    for (int n : sizes) {
        string text = generateText(n);

        // GPU freq
        char* d_in;
        int* d_freq;
        cudaMalloc(&d_in, n);
        cudaMalloc(&d_freq, ASCII_SIZE * sizeof(int));
        cudaMemcpy(d_in, text.data(), n, cudaMemcpyHostToDevice);
        cudaMemset(d_freq, 0, ASCII_SIZE * sizeof(int));

        int BS = 256, GS = (n + BS - 1) / BS;
        countFrequencyKernel<<<GS, BS>>>(d_in, n, d_freq);
        cudaDeviceSynchronize();

        int freq[ASCII_SIZE];
        cudaMemcpy(freq, d_freq, ASCII_SIZE * sizeof(int), cudaMemcpyDeviceToHost);

        // build codes
        Node* root = buildTree(freq);
        unordered_map<char,string> mp;
        gen(root, "", mp);

        unsigned int h_bits[ASCII_SIZE];
        unsigned char h_len[ASCII_SIZE];
        buildTables(mp, h_bits, h_len);

        unsigned int* d_bits;
        unsigned char* d_len;
        cudaMalloc(&d_bits, ASCII_SIZE * sizeof(unsigned int));
        cudaMalloc(&d_len, ASCII_SIZE * sizeof(unsigned char));
        cudaMemcpy(d_bits, h_bits, ASCII_SIZE * sizeof(unsigned int), cudaMemcpyHostToDevice);
        cudaMemcpy(d_len,  h_len,  ASCII_SIZE * sizeof(unsigned char), cudaMemcpyHostToDevice);

        // lengths
        int* d_len_per_sym;
        cudaMalloc(&d_len_per_sym, n * sizeof(int));
        computeLengths<<<GS, BS>>>(d_in, n, d_len, d_len_per_sym);
        cudaDeviceSynchronize();

        vector<int> h_len_per_sym(n);
        cudaMemcpy(h_len_per_sym.data(), d_len_per_sym, n * sizeof(int), cudaMemcpyDeviceToHost);

        vector<int> offsets;
        exclusivePrefixSum(h_len_per_sym, offsets);
        int total_bits = offsets.back() + h_len_per_sym.back();
        int total_bytes = (total_bits + 7) / 8;

        int* d_offsets;
        unsigned char* d_out;
        cudaMalloc(&d_offsets, n * sizeof(int));
        cudaMalloc(&d_out, total_bytes);

        cudaMemcpy(d_offsets, offsets.data(), n * sizeof(int), cudaMemcpyHostToDevice);
        cudaMemset(d_out, 0, total_bytes);

        // GPU kernel timing
        cudaEvent_t sE, eE;
        cudaEventCreate(&sE); cudaEventCreate(&eE);

        cudaEventRecord(sE);
        writeBits<<<GS, BS>>>(d_in, n, d_bits, d_len, d_offsets, d_out);
        cudaEventRecord(eE);
        cudaEventSynchronize(eE);

        float gpu_kernel_ms = 0;
        cudaEventElapsedTime(&gpu_kernel_ms, sE, eE);

        // GPU e2e timing
        auto g0 = high_resolution_clock::now();
        cudaMemcpy(d_in, text.data(), n, cudaMemcpyHostToDevice);
        writeBits<<<GS, BS>>>(d_in, n, d_bits, d_len, d_offsets, d_out);
        cudaDeviceSynchronize();
        vector<unsigned char> out_bytes(total_bytes);
        cudaMemcpy(out_bytes.data(), d_out, total_bytes, cudaMemcpyDeviceToHost);
        auto g1 = high_resolution_clock::now();

        double gpu_e2e_ms =
            duration_cast<microseconds>(g1 - g0).count() / 1000.0;

        // CPU timing
        auto t0 = high_resolution_clock::now();
        string cpu_bits = encodeCPU(text, mp);
        auto t1 = high_resolution_clock::now();
        double cpu_ms =
            duration_cast<microseconds>(t1 - t0).count() / 1000.0;

        double speedup_kernel = cpu_ms / gpu_kernel_ms;
        double speedup_e2e    = cpu_ms / gpu_e2e_ms;

        cout << n << ","
             << cpu_ms << ","
             << gpu_kernel_ms << ","
             << gpu_e2e_ms << ","
             << speedup_kernel << ","
             << speedup_e2e << "\n";

        cudaFree(d_in); cudaFree(d_freq);
        cudaFree(d_bits); cudaFree(d_len);
        cudaFree(d_len_per_sym); cudaFree(d_offsets); cudaFree(d_out);
    }

    return 0;
}
