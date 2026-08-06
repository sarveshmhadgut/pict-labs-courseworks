#include <omp.h>
#include <stack>
#include <queue>
#include <vector>
#include <iostream>
#include <cmath>
using namespace std;

class Graph
{
    int vertices;
    vector<vector<int>> adj;

public:
    Graph(int v)
    {
        vertices = v;
        adj.resize(vertices);
    }

    void addEdge(int u, int v)
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void compute()
    {
        volatile double x = 0;

        for (int i = 1; i <= 200; i++)
        {
            x += sqrt(i * 1.0);
        }
    }

    void dfsSequential(int start)
    {
        vector<int> visited(vertices, 0);
        stack<int> st;
        double t1 = omp_get_wtime();

        st.push(start);
        visited[start] = 1;

        while (!st.empty())
        {
            int curr = st.top();
            st.pop();

            for (int neighbor : adj[curr])
            {
                compute();
                if (!visited[neighbor])
                {
                    st.push(neighbor);
                    visited[neighbor] = 1;
                }
            }
        }

        double t2 = omp_get_wtime();
        cout << "Sequential DFS Time: " << (t2 - t1) * 1000 << " ms\n";
    }

    void dfsParallel(int start)
    {
        stack<int> st;
        vector<int> visited(vertices, 0);
        double t1 = omp_get_wtime();

        st.push(start);
        visited[start] = 1;

        while (!st.empty())
        {
            int curr = st.top();
            st.pop();

#pragma omp parallel for
            for (int i = 0; i < adj[curr].size(); i++)
            {
                int neighbor = adj[curr][i];
                compute();

#pragma omp critical
                {
                    if (!visited[neighbor])
                    {
                        visited[neighbor] = 1;
                        st.push(neighbor);
                    }
                }
            }
        }

        double t2 = omp_get_wtime();
        cout << "Parallel DFS Time : " << (t2 - t1) * 1000 << " ms\n";
    }

    void bfsSequential(int start)
    {
        vector<int> visited(vertices, 0);
        queue<int> q;
        double t1 = omp_get_wtime();

        q.push(start);
        visited[start] = 1;

        while (!q.empty())
        {
            int curr = q.front();
            q.pop();

            for (int neighbor : adj[curr])
            {
                compute();
                if (!visited[neighbor])
                {
                    q.push(neighbor);
                    visited[neighbor] = 1;
                }
            }
        }

        double t2 = omp_get_wtime();
        cout << "Sequential BFS Time : " << (t2 - t1) * 1000 << " ms\n";
    }

    void bfsParallel(int start)
    {
        vector<int> visited(vertices, 0);
        queue<int> q;
        double t1 = omp_get_wtime();

        q.push(start);
        visited[start] = 1;

        while (!q.empty())
        {
            int curr = q.front();
            q.pop();

#pragma omp parallel for
            for (int i = 0; i < adj[curr].size(); i++)
            {
                int neighbor = adj[curr][i];
                compute();

#pragma omp critical
                {
                    if (!visited[neighbor])
                    {
                        visited[neighbor] = 1;
                        q.push(neighbor);
                    }
                }
            }
        }
        double t2 = omp_get_wtime();
        cout << "Parallel BFS Time : " << (t2 - t1) * 1000 << " ms\n";
    }
};

int main()
{
    int vertices = 50000;
    Graph g(vertices);

    for (int i = 0; i < vertices; i++)
    {
        for (int j = 0; j < 15; j++)
        {
            int neighbor = rand() % vertices;

            if (neighbor != i)
            {
                g.addEdge(i, neighbor);
            }
        }
    }

    g.bfsSequential(0);
    g.dfsSequential(0);

    cout << endl;

    g.bfsParallel(0);
    g.dfsParallel(0);

    return 0;
}
