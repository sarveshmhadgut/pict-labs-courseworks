#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
#define size 100

void message(const string &);
template <class T>
class Stack
{
    T arr[size];
    int top;

public:
    Stack()
    {
        top = -1;
    }
    bool isFull()
    {
        return (top > size - 1);
    }
    bool isEmpty()
    {
        return (top == -1);
    }
    void push(T data)
    {
        if (isFull())
        {
            message("Stack is Full!");
            return;
        }
        arr[++top] = data;
    }

    T pop()
    {
        if (isEmpty())
        {
            message("Stack is Empty!");
            return T(-1);
        }
        return arr[top--];
    }
};

template <class T>
class Queue
{
    T arr[size];
    int front;
    int rear;

public:
    Queue()
    {
        front = -1;
        rear = -1;
    }
    bool isEmpty()
    {
        return front == -1 || front >= rear;
    }
    bool isFull() { return front > rear; }
    void enqueue(T data)
    {
        if (isFull())
        {
            message("Queue is Full!");
            return;
        }
        if (front == -1)
        {
            front = 0;
            arr[front] = data;
            rear = 1;
            return;
        }

        arr[rear] = data;
        rear = rear + 1;
    }

    T dequeue()
    {
        if (isEmpty())
        {
            message("Stack is Empty!");
            return T(-1);
        }

        T temp = arr[front];
        front += 1;
        return temp;
    }
};

class Node
{
    int dest;
    Node *next;

public:
    Node()
    {
        dest = 0;
        next = NULL;
    }
    Node(int dest)
    {
        this->dest = dest;
        next = NULL;
    }
    friend class Graph;
};

class Graph
{
    string *places;
    Node **adjList;
    int nv;

public:
    Graph()
    {
        places = NULL;
        adjList = NULL;
        nv = 0;
    }
    Graph(int n)
    {
        nv = n;
        adjList = new Node *[n];

        for (int i = 0; i < nv; i++)
        {
            adjList[i] = nullptr;
        }
        places = new string[nv];
    }

    int getIndex(string place)
    {
        for (int i = 0; i < nv; i++)
        {
            if (places[i] == place)
            {
                return i;
            }
        }
        return -1;
    }

    void addEdge(int s, int d)
    {
        Node *new_node = new Node(d);
        new_node->next = adjList[s];
        adjList[s] = new_node;

        // uncomment below if undirected graph
        //  new_node = new Node(s);
        //  new_node->next = adjList[d];
        //  adjList[d] = new_node;
    }

    void initGraph()
    {
        for (int i = 0; i < nv; i++)
        {
            cout << endl
                 << setw(115) << "Enter Place at index-" << i << " -> ";
            cin >> places[i];
        }
        string des;

        for (int i = 0; i < nv; i++)
        {
            for (int j = 0; j < nv - 1; j++)
            {

                cout << endl
                     << setw(115) << "Add Places connected to '" << places[i] << "' -> ";
                cin >> des;
                int srcId = getIndex(places[i]);
                int desId = getIndex(des);

                if (srcId == -1 || desId == -1)
                {
                    break;
                }

                addEdge(srcId, desId);
            }
        }
    }

    void displayGraph()
    {
        cout << endl
             << setw(125) << "--Display Graph--";
        for (int i = 0; i < nv; i++)
        {
            Node *temp = adjList[i];
            cout << endl
                 << setw(115) << places[i] << " -> ";
            while (temp)
            {
                cout << places[temp->dest] << "  ";
                temp = temp->next;
            }
            cout << " \n";
        }
    }

    void bfs(int src)
    {
        bool visited[nv];

        for (int i = 0; i < nv; i++)
        {
            visited[i] = false;
        }

        Queue<int> bfsQueue;
        bfsQueue.enqueue(src);

        visited[src] = true;
        cout << endl
             << setw(125) << "--Breadth First Sequence--";
        while (!bfsQueue.isEmpty())
        {
            int curr = bfsQueue.dequeue();
            cout << places[curr] << " ";

            Node *temp = adjList[curr];

            while (temp)
            {
                int neighbour = temp->dest;
                if (!visited[neighbour])
                {
                    visited[neighbour] = true;
                    bfsQueue.enqueue(neighbour);
                }
                temp = temp->next;
            }
        }
        cout << endl;
    }
    void dfs(int src)
    {
        bool visited[nv];

        for (int i = 0; i < nv; i++)
        {
            visited[i] = false;
        }

        Stack<int> dfsStack;

        dfsStack.push(src);

        visited[src] = true;

        cout << endl
             << setw(125) << "--Depth First Sequence--";
        while (!dfsStack.isEmpty())
        {
            int curr = dfsStack.pop();
            cout << places[curr] << " ";

            Node *temp = adjList[curr];
            while (temp)
            {
                int neighbour = temp->dest;
                if (!visited[neighbour])
                {
                    visited[neighbour] = true;
                    dfsStack.push(neighbour);
                }
                temp = temp->next;
            }
        }
        cout << endl;
    }
};

void message(const string &msg)
{
    cout << setw(80) << "_" << setw(msg.length() + 10) << setfill('_') << " " << setfill(' ') << endl
         << setw(80) << "|" << setw(msg.length() + 9) << setfill(' ') << "|" << endl
         << setw(84) << "|    " << msg << "    |" << endl
         << setw(80) << "|" << setw(msg.length() + 9) << setfill('_') << "|" << setfill(' ') << endl
         << endl;
}
void menu()
{
    cout << endl
         << setw(80) << "_" << setfill('_') << setw(57) << "_" << setfill(' ') << endl
         << setw(103) << "|\t Operation\t\t\tSymbol\t\t|" << endl
         << setw(80) << "|" << setfill('_') << setw(57) << "|" << setfill(' ') << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Display  \t\t\t  p \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Set Nodes\t\t\t  s \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t BFS      \t\t\t  b \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t DFS      \t\t\t  d \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Traversal\t\t\t  t \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Exit     \t\t\t  x \t\t|" << endl
         << setw(80) << "|" << setfill('_') << setw(57) << "|" << setfill(' ') << endl
         << endl;
}

int main()
{
    int nv;
    cout << endl
         << setw(115) << "Enter count of place -> ";
    cin >> nv;

    Graph *userGraph = new Graph(nv);

    bool flag = true;

    while (flag)
    {

        menu();
        char option;
        cout << setw(115) << "Enter the operation symbol-> ";
        cin >> option;

        switch (option)
        {
        case 'p':
        {
            userGraph->displayGraph();
            break;
        }

        case 's':
        {
            userGraph->initGraph();
            break;
        }

        case 'b':
        {
            string src;
            int srcId;

            cout << endl
                 << setw(115) << "Enter source of BFS traversal-> " << endl;
            cin >> src;

            srcId = userGraph->getIndex(src);
            userGraph->bfs(srcId);
            break;
        }

        case 'd':
        {
            string src;
            int srcId;

            cout << endl
                 << setw(115) << "Enter source of DFS traversal-> " << endl;
            cin >> src;

            srcId = userGraph->getIndex(src);
            userGraph->dfs(srcId);
            break;
        }

        case 'x':
        {
            flag = false;
            message("Exit operation executed successfully");
            break;
        }

        default:
            message("Invalid operation!");
            break;
        }
    }

    return 0;
}