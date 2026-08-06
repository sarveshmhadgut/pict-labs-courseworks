#include <iostream>
using namespace std;

class Node
{
    int data;
    bool lBit, rBit;
    Node *left, *right;
    friend class ThreadedTree;

public:
    Node()
    {
        data = -1;
        lBit = rBit = true;
        left = right = NULL;
    }

    Node(int data)
    {
        this->data = data;
        lBit = rBit = true;
        left = right = NULL;
    }

    void displayBit()
    {
        cout << "\n\t    " << this->data << endl;
        cout << "\t /      \\" << endl;
        cout
            << "\t" << this->lBit << "\t " << this->rBit << endl;
    }
};

class ThreadedTree
{
    Node *root;

public:
    ThreadedTree()
    {
        root = new Node(-1);
        root->right = root->left = root;
    }

    void insert(int data)
    {
        if (this->empty())
        {
            Node *current = new Node(data);
            current->left = root->left;
            root->left = current;
            current->right = root;
            root->lBit = false;

            cout << "\nRoot was initialized with value : " << data << endl;
            return;
        }

        Node *current = new Node(data);
        Node *travel = root->left;
        while (true)
        {
            if (data < travel->data)
            {
                if (travel->lBit)
                {
                    current->left = travel->left;
                    current->right = travel;
                    travel->left = current;
                    travel->lBit = false;

                    cout << endl
                         << current->data << " was attached to the left of " << travel->data << endl;
                    return;
                }

                travel = travel->left;
            }

            else
            {
                if (travel->rBit)
                {
                    current->right = travel->right;
                    current->left = travel;
                    travel->right = current;
                    travel->rBit = false;

                    cout << endl
                         << current->data << " was attached to the right of " << travel->data << endl;

                    return;
                }

                travel = travel->right;
            }
        }
    }

    void inOrder(string &ordString)
    {
        if (!this->empty())
        {
            Node *travel = root->left;

            while (!travel->lBit)
            {
                travel = travel->left;
            }

            while (travel != root)
            {
                ordString += to_string(travel->data) + " ";
                travel = nextInOrder(travel);
            }
        }

        else
        {
            cout << "\nTree is empty!" << endl;
        }
    }

    void preOrder(string &ordString)
    {
        if (!this->empty())
        {
            Node *travel = root->left;
            while (travel != root)
            {
                ordString += to_string(travel->data) + " ";
                travel = nextPreOrder(travel);
            }
        }
    }

    Node *nextInOrder(Node *travel)
    {
        if (travel->rBit)
            return travel->right;

        travel = travel->right;
        while (!travel->lBit && travel != root)
        {
            travel = travel->left;
        }
        return travel;
    }

    Node *nextPreOrder(Node *travel)
    {
        if (!travel->lBit)
            return travel->left;

        if (!travel->rBit)
            return travel->right;

        while (travel != root && travel->rBit)
        {
            travel = travel->right;
        }
        return travel->right;
    }

    int minValue()
    {
        if (!empty())
        {
            Node *current = root->left;
            while (!current->lBit)
            {
                current = current->left;
            }
            return current->data;
        }

        else
        {
            cout << "\nTree is empty!" << endl;
            return -1;
        }
    }

    int max()
    {
        if (!empty())
        {
            Node *current = root->left;
            while (true)
            {
                while (!current->lBit)
                {
                    current = current->left;
                }

                while (current->right != root)
                {
                    current = nextInOrder(current);
                }
                return current->data;
            }
        }

        else
        {
            cout << "\nTree is empty!" << endl;
            return -1;
        }
    }

    bool empty()
    {
        return (root->left == root && root->right == root);
    }

    void displayBits()
    {
        if (!empty())
        {
            Node *travel = root->left;

            while (!travel->lBit)
            {
                travel = travel->left;
            }

            while (travel != root)
            {
                travel->displayBit();
                travel = nextInOrder(travel);
            }
        }
    }
};

int main()
{
    ThreadedTree obj;
    obj.insert(40);
    obj.insert(20);
    obj.insert(60);
    obj.insert(10);
    obj.insert(30);
    obj.insert(50);
    obj.insert(70);
    obj.insert(75);

    string a = "\nInOrder->";
    obj.inOrder(a);
    cout << a << endl;

    a = "\nPreOrder->";
    obj.preOrder(a);
    cout << a << endl;

    int b = obj.minValue();
    cout << "\nMin->" << b << endl;

    b = obj.max();
    cout << "\nMax->" << b << endl;

    obj.displayBits();
    return 0;
}