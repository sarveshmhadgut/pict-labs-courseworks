#include <iostream>
#include <queue>
#include <stack>
#include <omp.h>
#include <cmath>
#include <vector>
#include <ctime>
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

    void heavyComputation()
    {
        volatile double x = 0;

        for (int i = 1; i <= 200; i++)
        {
            x += sqrt(i * 1.0);
        }
    }

    // SEQUENTIAL DFS
    void dfsSequential(int start)
    {
        vector<int> visited(vertices, 0);
        stack<int> st;

        double t1 = omp_get_wtime();

        st.push(start);
        visited[start] = 1;

        while (!st.empty())
        {
            int node = st.top();
            st.pop();

            for (int nbr : adj[node])
            {
                heavyComputation();

                if (!visited[nbr])
                {
                    visited[nbr] = 1;
                    st.push(nbr);
                }
            }
        }

        double t2 = omp_get_wtime();
        cout << "Sequential DFS Time: " << (t2 - t1) * 1e3 << " ms" << endl;
    }

    // PARALLEL DFS

    void dfsParallel(int start)
    {
        vector<int> visited(vertices, 0);
        stack<int> st;

        double t1 = omp_get_wtime();

        st.push(start);
        visited[start] = 1;

        while (!st.empty())
        {
            int node = st.top();
            st.pop();

#pragma omp parallel for
            for (int i = 0; i < adj[node].size(); i++)
            {
                int nbr = adj[node][i];
                heavyComputation();
                bool shouldPush = false;

#pragma omp critical
                {
                    if (!visited[nbr])
                    {
                        visited[nbr] = 1;
                        shouldPush = true;
                    }
                }

                if (shouldPush)
                {
#pragma omp critical
                    {
                        st.push(nbr);
                    }
                }
            }
        }

        double t2 = omp_get_wtime();
        cout << "Parallel DFS Time: " << (t2 - t1) * 1e3 << " ms" << endl;
    }

    // SEQUENTIAL BFS
    void bfsSequential(int start)
    {
        vector<int> visited(vertices, 0);
        queue<int> q;

        double t1 = omp_get_wtime();

        q.push(start);
        visited[start] = 1;

        while (!q.empty())
        {
            int node = q.front();
            q.pop();

            for (int nbr : adj[node])
            {
                heavyComputation();

                if (!visited[nbr])
                {
                    visited[nbr] = 1;
                    q.push(nbr);
                }
            }
        }

        double t2 = omp_get_wtime();
        cout << "Sequential BFS Time: " << (t2 - t1) * 1e3 << " ms" << endl;
    }

    // PARALLEL BFS
    void bfsParallel(int start)
    {
        vector<int> visited(vertices, 0);

        vector<int> currentLevel;
        currentLevel.push_back(start);

        visited[start] = 1;

        double t1 = omp_get_wtime();

        while (!currentLevel.empty())
        {
            vector<int> nextLevel;

#pragma omp parallel
            {
                vector<int> localNext;

#pragma omp for nowait
                for (int i = 0; i < currentLevel.size(); i++)
                {
                    int node = currentLevel[i];

                    for (int nbr : adj[node])
                    {
                        heavyComputation();

                        bool shouldAdd = false;

#pragma omp critical
                        {
                            if (!visited[nbr])
                            {
                                visited[nbr] = 1;
                                shouldAdd = true;
                            }
                        }

                        if (shouldAdd)
                        {
                            localNext.push_back(nbr);
                        }
                    }
                }

#pragma omp critical
                {
                    nextLevel.insert(
                        nextLevel.end(),
                        localNext.begin(),
                        localNext.end());
                }
            }

            currentLevel = nextLevel;
        }

        double t2 = omp_get_wtime();

        cout << "Parallel BFS Time: "
             << (t2 - t1) * 1e3
             << " ms" << endl;
    }
};

int main()
{
    srand(time(0));
    int vertices = 70000;
    Graph g(vertices);
    srand(42);

    for (int i = 0; i < vertices; i++)
    {
        for (int j = 0; j < 15; j++)
        {
            int nbr = rand() % vertices;

            if (nbr != i)
            {
                g.addEdge(i, nbr);
            }
        }
    }

    g.dfsSequential(0);
    g.bfsSequential(0);

    cout << endl;

    g.dfsParallel(0);
    g.bfsParallel(0);

    return 0;
}
