#include <iostream>
#include <vector>
#include <stack>
#define size 100
using namespace std;

class Queue
{
    string queueArray[size];
    int front;
    int rear;

public:
    Queue()
    {
        front = rear = -1;
    }

    void enqueue(string data)
    {
        if (!full())
        {
            if (empty())
            {
                front = 0;
                rear = 0;
            }

            queueArray[rear] = data;
            rear++;
        }

        else
        {
            cout << "Queue is full!" << endl;
        }
    }

    string dequeue()
    {
        if (!empty())
        {
            string retData = queueArray[front];
            front++;

            if (front - rear == 1 || front > rear)
            {
                front = rear = -1;
            }
            return retData;
        }

        else
        {
            cout << "Queue is empty!" << endl;
            return "NA";
        }
    }

    bool empty()
    {
        return (front == -1 && rear == -1);
    }

    bool full()
    {
        return (front - rear == size);
    }
};

class Node
{
    string data;
    Node *next;
    friend class Graph;

public:
    Node()
    {
        data = "NA";
        next = NULL;
    }

    Node(string data)
    {

        this->data = data;
        next = NULL;
    }
};

class Graph
{
    vector<Node *> connections;
    vector<string> places;
    int graphSize;

public:
    Graph()
    {
        graphSize = 5;
        // cout << "Enter no.of places->";
        // cin >> graphSize;

        // string place;
        // for (int i = 0; i < graphSize; i++)
        // {
        //     cout << i << endl;
        //     cout << "\nEnter the name of place at index [" << i << "]-> ";
        //     cin >> place;

        //     Node *newSource = new Node(place);
        //     places.push_back(place);
        //     connections.push_back(newSource);
        // }

        // char option;
        // for (int i = 0; i < graphSize; i++)
        // {
        //     int num;
        //     cout << "Enter no.of connection of " << places[i] << "-> ";
        //     cin >> num;
        //     for (int j = 0; j < num; j++)
        //     {
        //         string next;
        //         cout << "Enter connection of " << places[i] << "-> ";
        //         cin >> next;

        //         this->connect(places[i], next);
        //     }
        // }
    }

    int getIndex(string key)
    {
        for (int i = 0; i < graphSize; i++)
        {
            if (places[i] == key)
            {
                return i;
            }
        }
        return -1;
    }

    int degree(string source)
    {
        int count = 0;
        Node *travel = connections[getIndex(source)]->next;
        while (travel)
        {
            count++;
            travel = travel->next;
        }
        return count;
    }

    void connect(string source, string destination)
    {
        Node *travelSrc = connections[getIndex(source)];
        while (true)
        {
            if (!travelSrc->next)
            {
                travelSrc->next = new Node(destination);
                cout << endl
                     << destination << " was connected to " << source << endl;
                break;
            }

            else
                travelSrc = travelSrc->next;
        }
    }

    void display()
    {
        cout << "\tSource\t\tDestinations" << endl;
        Node *travel = NULL;
        for (int i = 0; i < graphSize; i++)
        {
            travel = connections[i]->next;
            cout << "\t   " << connections[i]->data << "\t-->\t";
            while (travel)
            {
                cout << travel->data << "  ";
                travel = travel->next;
            }
            cout << endl;
        }
    }

    void bfsTraversal(string startNode)
    {
        vector<bool> status(graphSize, false);
        Queue bfsQueue;

        int index = getIndex(startNode);
        if (index == -1)
        {
            cout << "Start node not found!" << endl;
            return;
        }

        bfsQueue.enqueue(startNode);
        status[index] = true;

        cout << "\n\tBFS->  ";
        while (!bfsQueue.empty())
        {
            string current = bfsQueue.dequeue();
            index = getIndex(current);
            cout << current << "  ";

            Node *travel = connections[index];
            while (travel)
            {
                int inx = getIndex(travel->data);
                if (inx != -1 && !status[inx])
                {
                    bfsQueue.enqueue(places[inx]);
                    status[inx] = true;
                }
                travel = travel->next;
            }
        }
        cout << endl;
    }

    void dfsTraversal(string startNode)
    {
        int index = getIndex(startNode);
        if (index == -1)
        {
            cout << "Start node not found!" << endl;
            return;
        }

        stack<string> dfsStack;
        vector<bool> visit(graphSize, false);

        dfsStack.push(startNode);
        visit[index] = true;
        cout << "\n\tDFS->  ";
        while (!dfsStack.empty())
        {
            string current = dfsStack.top();
            dfsStack.pop();

            cout << current << "  ";

            Node *travel = connections[getIndex(current)];
            while (travel)
            {

                int inx = getIndex(travel->data);
                if (inx != -1 && !visit[inx])
                {
                    dfsStack.push(travel->data);
                    visit[inx] = true;
                }
                travel = travel->next;
            }
        }
        cout << endl;
    }

    void recDFS(string current, vector<bool> &visit)
    {
        int index = getIndex(current);
        if (index == -1)
        {
            cout << "Start node not found!" << endl;
            return;
        }

        cout << current << "  ";
        visit[index] = true;

        Node *travel = connections[index];
        while (travel)
        {
            int inx = getIndex(travel->data);
            if (inx != -1 && !visit[inx])
            {
                recDFS(travel->data, visit);
            }
            travel = travel->next;
        }
    }

    void Coded()
    {
        places.push_back("a");
        places.push_back("b");
        places.push_back("c");
        places.push_back("d");
        places.push_back("e");

        Node *ptr1 = new Node("a");
        connections.push_back(ptr1);
        Node *ptr2 = new Node("b");
        connections.push_back(ptr2);
        Node *ptr3 = new Node("c");
        connections.push_back(ptr3);
        Node *ptr4 = new Node("d");
        connections.push_back(ptr4);
        Node *ptr5 = new Node("e");
        connections.push_back(ptr5);

        // connect("a", "b");
        // connect("a", "d");
        // connect("b", "c");
        // connect("c", "d");
        // connect("c", "e");
        // connect("d", "a");
        // connect("d", "c");
        // connect("d", "e");
        // connect("e", "c");
        // connect("e", "d");

        connect("a", "b");
        connect("a", "d");
        connect("b", "a");
        connect("b", "c");
        connect("c", "b");
        connect("d", "a");
        connect("d", "e");
        connect("e", "d");
    }
};

int main()
{
    Graph obj;
    obj.Coded();
    obj.display();
    obj.bfsTraversal("a");
    obj.dfsTraversal("a");

    vector<bool> v(5, false);
    cout << "\n\tDFS(R)->  ";
    obj.recDFS("a", v);
    cout << endl;

    cout << obj.degree("a") << endl;
    cout << obj.degree("b") << endl;
    cout << obj.degree("c") << endl;
    cout << obj.degree("d") << endl;
    cout << obj.degree("e") << endl;

    return 0;
}