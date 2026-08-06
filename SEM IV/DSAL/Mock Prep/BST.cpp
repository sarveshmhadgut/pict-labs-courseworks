#include <iostream>
#include <stack>
#include <queue>
using namespace std;

class Node
{
    int data;
    Node *left, *right;
    friend class BST;

public:
    Node()
    {
        data = 0;
        left = right = NULL;
    }

    Node(int data)
    {
        this->data = data;
        left = right = NULL;
    }
};

class BST
{
    Node *root;

public:
    BST()
    {
        root = NULL;
    }

    void insertNode()
    {
        int nodeValue = 0;
        cout << "\nEnter the value of node->";
        cin >> nodeValue;

        if (!root)
        {
            root = new Node(nodeValue);
            cout << "Root initialized!" << endl;
            return;
        }

        Node *travel = root;
        Node *prevParent = NULL;
        char option = 'L';

        while (true)
        {
            if (!travel)
            {
                travel = new Node(nodeValue);
                return;
            }

            if (nodeValue < travel->data)
            {
                if (!travel->left)
                {
                    travel->left = new Node(nodeValue);
                    cout << "inserted left" << endl;
                    return;
                }

                prevParent = travel;
                travel = travel->left;
                option = 'L';
            }

            else if (nodeValue > travel->data)
            {
                if (!travel->right)
                {
                    travel->right = new Node(nodeValue);
                    cout << "inserted right" << endl;
                    return;
                }
                prevParent = travel;
                travel = travel->right;
                option = 'R';
            }

            else
            {
                Node *addNew = new Node(nodeValue);
                addNew->left = travel->left;
                travel->left = NULL;
                addNew->right = travel;

                if (option == 'L')
                {
                    prevParent->left = addNew;
                }

                else
                    prevParent->right = addNew;

                return;
            }
        }
    }

    void inOrderItr(string &ordString)
    {
        Node *travel = root;
        stack<Node *> nodeStack;

        while (true)
        {
            while (travel)
            {
                nodeStack.push(travel);
                travel = travel->left;
            }

            if (nodeStack.empty())
                return;

            travel = nodeStack.top();
            nodeStack.pop();
            ordString += to_string(travel->data) + " ";
            travel = travel->right;
        }
    }

    int search(int key)
    {
        if (!root)
        {
            cout << "\nTree is empty!" << endl;
            return -1;
        }

        Node *travel = root;
        int comparisons = 0;
        while (true)
        {
            if (!travel)
            {
                cout << "\nSearch key was not found in BST." << endl;
                return comparisons;
            }

            comparisons++;
            if (travel->data == key)
            {
                cout << "\nSearch key was found in BST." << endl;
                return comparisons;
            }

            else if (key < travel->data)
            {
                travel = travel->left;
            }

            else
            {
                travel = travel->right;
            }
        }
    }

    void revInOrder(string &ordString)
    {
        if (!root)
        {
            cout << "\nTree is empty!" << endl;
            return;
        }

        Node *travel = root;
        stack<Node *> nodeStack;

        while (true)
        {
            while (travel)
            {
                nodeStack.push(travel);
                travel = travel->right;
            }

            if (nodeStack.empty())
                return;

            travel = nodeStack.top();
            nodeStack.pop();
            ordString += to_string(travel->data) + " ";
            travel = travel->left;
        }
    }

    int minNode()
    {
        if (!root)
        {
            cout << "\nTree is empty!" << endl;
            return -1;
        }

        Node *travel = root;
        while (travel->left)
        {
            travel = travel->left;
        }
        return travel->data;
    }

    int maxNode()
    {
        if (!root)
        {
            cout << "\nTree is empty!" << endl;
            return -1;
        }

        Node *travel = root;
        while (travel->right)
        {
            travel = travel->right;
        }
        return travel->data;
    }

    int longestPath(Node *travel)
    {
        if (!root)
        {
            cout << "\nTree is empty!" << endl;
            return -1;
        }

        if (!travel)
            return 0;

        int leftPath = longestPath(travel->left);
        int rightPath = longestPath(travel->right);

        if (leftPath > rightPath)
            return leftPath + 1;

        else
            return rightPath + 1;
    }

    int longestAssist()
    {
        return longestPath(root);
    }

    void swapChildren(Node *parent)
    {
        if (!root)
        {
            cout << "\nTree is empty!" << endl;
            return;
        }

        if (!parent)
            return;

        else
        {
            swap(parent->left, parent->right);
        }
    }

    void swapAssist()
    {
        swapChildren(root);
    }

    void displayTree()
    {
        if (root == NULL)
        {
            cout << "\nTree is empty!" << endl;
            return;
        }

        queue<Node *> nodeQueue;
        nodeQueue.push(root);

        while (!nodeQueue.empty())
        {
            int qSize = nodeQueue.size();
            for (int i = 0; i < qSize; i++)
            {
                Node *current = nodeQueue.front();
                nodeQueue.pop();

                cout << current->data << " ";

                if (current->left)
                    nodeQueue.push(current->left);

                if (current->right)
                    nodeQueue.push(current->right);
            }
            cout << endl;
        }
    }

    Node *removeNode(Node *parent, int key)
    {
        if (!root)
        {
            cout << "\nTree is empty!" << endl;
            return NULL;
        }

        if (!parent)
            return parent;

        if (key < parent->data)
            parent->left = removeNode(parent->left, key);

        else if (key > parent->data)
            parent->right = removeNode(parent->right, key);

        else
        {
            if (!parent->left)
            {
                Node *temp = parent->right;
                delete parent;
                return temp;
            }

            else if (!parent->right)
            {
                Node *temp = parent->left;
                delete parent;
                return temp;
            }

            Node *temp = subMinNode(parent->right);

            parent->data = temp->data;
            parent->right = removeNode(parent->right, temp->data);
        }
        return parent;
    }

    Node *subMinNode(Node *parent)
    {
        Node *current = parent;

        while (current && current->left)
            current = current->left;

        return current;
    }

    void removeAssist(int key)
    {
        root = removeNode(root, key);
    }
};
int main()
{
    BST obj;
    obj.insertNode();
    obj.insertNode();
    obj.insertNode();
    obj.insertNode();
    obj.insertNode();

    string a = "Inorder-> ";
    obj.inOrderItr(a);
    cout << a << endl;

    a = "Descending->";
    obj.revInOrder(a);
    cout << a << endl;

    int b = obj.maxNode();
    cout << "\nMax-> " << b << endl;

    b = obj.minNode();
    cout << "\nMin-> " << b << endl;

    b = obj.search(30);
    cout << "Comparisons(30)-> " << b << endl;

    b = obj.search(40);
    cout << "Comparisons(40)-> " << b << endl;

    b = obj.search(80);
    cout << "Comparisons(80)-> " << b << endl;

    b = obj.longestAssist();
    cout << "\nLongest Path-> " << b << endl;

    cout << "\nLevel Wise Tree " << endl;
    obj.displayTree();

    obj.removeAssist(10);
    a = "Inorder-> ";
    obj.inOrderItr(a);
    cout << a << endl;

    return 0;
}