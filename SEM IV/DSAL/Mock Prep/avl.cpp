#include <iostream>
#include <queue>
using namespace std;

class Node
{
    int key;
    Node *left, *right;
    friend class AVL;

public:
    Node()
    {
        key = -1;

        left = right = NULL;
    }

    Node(int key)
    {
        this->key = key;
        left = right = NULL;
    }
};

class AVL
{
    Node *root;

public:
    AVL()
    {
        root = NULL;
    }

    Node *insert(Node *parent, Node *newNode)
    {
        if (!root)
        {
            root = newNode;
            cout << "\nRoot was initialized with value " << root->key << endl;
            return root;
        }

        if (parent == NULL)
        {
            parent = newNode;
            cout << parent->key << " was added to the tree" << endl;
            return parent;
        }

        else if (newNode->key < parent->key)
            parent->left = insert(parent->left, newNode);

        else if (newNode->key > parent->key)
            parent->right = insert(parent->right, newNode);

        else
        {
            cout << endl
                 << "Node already existent!" << endl;
            return parent;
        }

        int balFactor = balanceFactor(parent);

        if (balFactor > 1 && newNode->key < parent->left->key)
            return leftRotation(parent);

        else if (balFactor > 1 && newNode->key > parent->left->key)
        {
            parent->left = rightRotation(parent->left);
            return leftRotation(parent);
        }

        else if (balFactor < -1 && newNode->key > parent->right->key)
            return rightRotation(parent);

        else if (balFactor < -1 && newNode->key < parent->right->key)
        {
            parent->right = leftRotation(parent->right);
            return rightRotation(parent);
        }
        return parent;
    }

    Node *leftRotation(Node *parent)
    {
        Node *temp = parent->left;
        Node *temp2 = temp->right;

        temp->right = parent;
        parent->left = temp2;

        return temp;
    }

    Node *rightRotation(Node *parent)
    {
        Node *temp = parent->right;
        Node *temp2 = temp->left;

        temp->left = parent;
        parent->right = temp2;

        return temp;
    }

    int balanceFactor(Node *parent)
    {
        if (!parent)
            return 0;

        return (height(parent->left) - height(parent->right));
    }

    int height(Node *parent)
    {
        if (!parent)
            return 0;

        int left = height(parent->left);
        int right = height(parent->right);

        if (left > right)
            return left + 1;

        else
            return right + 1;
    }

    void inOrder(Node *parent, string &ord)
    {
        if (!parent)
            return;

        inOrder(parent->left, ord);
        ord += to_string(parent->key) + " ";
        inOrder(parent->right, ord);
    }

    void display()
    {
        queue<Node *> dispQueue;
        dispQueue.push(root);

        while (!dispQueue.empty())
        {
            int size = dispQueue.size();
            for (int i = 0; i < size; i++)
            {
                Node *current = dispQueue.front();
                dispQueue.pop();

                cout << current->key << " ";

                if (current->left)
                    dispQueue.push(current->left);

                if (current->right)
                    dispQueue.push(current->right);
            }
            cout << endl;
        }
    }

    Node *retRoot()
    {
        return this->root;
    }

    int retKey()
    {
        if (root == NULL)
        {
            return -1;
        }

        return this->root->key;
    }

    void insertAssist(Node *newNode)
    {
        this->root = insert(root, newNode);
    }
};

int main()
{
    AVL obj;
    Node *ptr1 = new Node(35);
    Node *ptr2 = new Node(50);
    Node *ptr3 = new Node(40);
    Node *ptr4 = new Node(25);
    Node *ptr5 = new Node(30);
    Node *ptr6 = new Node(60);
    Node *ptr7 = new Node(78);
    Node *ptr8 = new Node(20);
    Node *ptr9 = new Node(28);

    obj.insertAssist(ptr1);
    obj.insertAssist(ptr2);
    obj.insertAssist(ptr3);
    obj.insertAssist(ptr4);
    obj.insertAssist(ptr5);
    obj.insertAssist(ptr6);
    obj.insertAssist(ptr7);
    obj.insertAssist(ptr8);
    obj.insertAssist(ptr9);

    string a = "Inorder->";
    obj.inOrder(obj.retRoot(), a);
    cout << a << endl;

    obj.display();
    return 0;
}