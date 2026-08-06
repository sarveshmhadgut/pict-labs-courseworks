#include <iostream>
#include <stack>
#include <vector>
#include <iomanip>
#include <queue>
using namespace std;

class Node
{
    int data;
    Node *left, *right;
    friend class BinaryTree;

public:
    Node()
    {
        data = 999;
        left = right = NULL;
    }

    Node(int data)
    {
        this->data = data;
        left = right = NULL;
    }
};

class BinaryTree
{
    Node *root;

public:
    void kickOff()
    {
        int rootValue;
        cout << "\nEnter your root data->";
        cin >> rootValue;

        this->root = new Node(rootValue);
    }

    void insertNode(Node *parent, int parentData, int ChildData, char option)
    {
        Node *travel = root;
        if (root == NULL)
        {
            int rootValue;
            cout << "\nEnter your root data->";
            cin >> rootValue;

            this->root = new Node(rootValue);
            return;
        }

        if (parent == NULL)
            return;

        else if (parent->data == parentData)
        {
            switch (toupper(option))
            {
            case 'L':
            {

                parent->left = new Node(ChildData);
                break;
            }

            case 'R':
            {
                parent->right = new Node(ChildData);
                break;
            }

            default:
            {
                cout << "\nInvalid direction of insertion!" << endl;
                break;
            }
            }
        }

        else
        {
            insertNode(parent->left, parentData, ChildData, option);
            insertNode(parent->right, parentData, ChildData, option);
        }
    }

    void create()
    {
        kickOff();

        while (true)
        {
            int *parentData = new int(0);
            int *childData = new int(0);
            char *option = new char('L');
            char *addMore = new char('Y');

            cout << "\nEnter parent's data->";
            cin >> *parentData;

            cout << "\nEnter child's data->";
            cin >> *childData;

            cout << "\nEnter direction(L/R)->";
            cin >> *option;

            insertNode(root, *parentData, *childData, *option);

            cout << "\nDo you want to add more nodes? ('Y' if yes)";
            cin >> *addMore;

            if (toupper(*addMore) != 'Y')
            {
                break;
            }
        }
    }

    void preOrderRec(Node *parent, string &ordString)
    {
        if (parent == NULL)
            return;

        ordString = ordString + to_string(parent->data) + " ";
        preOrderRec(parent->left, ordString);
        preOrderRec(parent->right, ordString);
    }
    void inOrderRec(Node *parent, string &ordString)
    {
        if (parent == NULL)
            return;

        inOrderRec(parent->left, ordString);
        ordString += to_string(parent->data) + " ";
        inOrderRec(parent->right, ordString);
    }

    void postOrderRec(Node *parent, string &ordString)
    {
        if (parent == NULL)
            return;

        postOrderRec(parent->left, ordString);
        postOrderRec(parent->right, ordString);
        ordString += to_string(parent->data) + " ";
    }

    void preOrderItr(Node *parent, string &ordString)
    {
        if (parent == NULL)
            return;

        stack<Node *> nodeStack;
        nodeStack.push(parent);
        while (!nodeStack.empty())
        {
            Node *parent = nodeStack.top();
            nodeStack.pop();
            ordString += to_string(parent->data) + " ";

            if (parent->right)
            {
                nodeStack.push(parent->right);
            }

            if (parent->left)
            {
                nodeStack.push(parent->left);
            }
        }
    }

    void inOrderItr(Node *parent, string &ordString)
    {
        if (parent == NULL)
            return;

        stack<Node *> nodeStack;
        while (true)
        {
            while (parent != NULL)
            {
                nodeStack.push(parent);
                parent = parent->left;
            }

            if (nodeStack.empty())
                return;

            parent = nodeStack.top();
            nodeStack.pop();
            ordString += to_string(parent->data) + " ";
            parent = parent->right;
        }
    }

    void postOrderItr(Node *parent, string &ordString)
    {
        if (parent == NULL)
            return;

        stack<Node *> s1, s2;
        s1.push(parent);

        while (!s1.empty())
        {
            Node *current = s1.top();
            s1.pop();
            s2.push(current);

            if (current->left)
                s1.push(current->left);

            if (current->right)
                s1.push(current->right);
        }

        while (!s2.empty())
        {
            ordString += to_string(s2.top()->data) + " ";
            s2.pop();
        }
    }

    void leaves(Node *parent, int &leavesCount)
    {
        if (parent == NULL)
            return;

        if ((!parent->left && !parent->right) && parent != root)
            leavesCount++;

        leaves(parent->left, leavesCount);
        leaves(parent->right, leavesCount);
    }

    void internalNodes(Node *parent, int &intNodesCount)
    {
        if (parent == NULL)
            return;

        if ((parent->left || parent->right) && parent != root)
            intNodesCount++;

        internalNodes(parent->left, intNodesCount);
        internalNodes(parent->right, intNodesCount);
    }

    void mirrorTree(Node *parent)
    {
        if (parent == NULL)
            return;

        mirrorTree(parent->left);
        mirrorTree(parent->right);

        swap(parent->left, parent->right);
    }

    void printLevels(Node *parent, vector<int> lvl)
    {
        if (parent == NULL)
            return;

        lvl.push_back(parent->data);

        printLevels(parent->left, lvl);
        printLevels(parent->right, lvl);
    }

    Node *retRoot()
    {
        return this->root;
    }

    int height(Node *parent) const
    {
        if (parent == NULL)
            return 0;

        int heightLeft = height(parent->left);
        int heightRight = height(parent->right);

        if (heightLeft > heightRight)
            return heightLeft + 1;

        else
            return heightRight + 1;
    }

    void displayLevelWise()
    {
        if (root == NULL)
        {
            cout << "Tree is empty." << endl;
            return;
        }

        queue<Node *> levelQueue;
        levelQueue.push(root);

        while (!levelQueue.empty())
        {
            int levelSize = levelQueue.size();

            for (int i = 0; i < levelSize; i++)
            {
                Node *current = levelQueue.front();
                levelQueue.pop();

                cout << current->data << " ";

                if (current->left)
                    levelQueue.push(current->left);

                if (current->right)
                    levelQueue.push(current->right);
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

            Node *temp = minNode(parent->right);

            parent->data = temp->data;
            parent->right = removeNode(parent->right, temp->data);
        }
        return parent;
    }

    Node *minNode(Node *node)
    {
        Node *current = node;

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
    BinaryTree obj;
    obj.kickOff();
    obj.insertNode(obj.retRoot(), 40, 20, 'L');
    obj.insertNode(obj.retRoot(), 40, 60, 'R');
    obj.insertNode(obj.retRoot(), 20, 10, 'L');
    obj.insertNode(obj.retRoot(), 20, 30, 'R');
    obj.insertNode(obj.retRoot(), 10, 5, 'L');
    obj.insertNode(obj.retRoot(), 10, 15, 'R');
    obj.insertNode(obj.retRoot(), 30, 25, 'L');
    obj.insertNode(obj.retRoot(), 30, 35, 'R');
    obj.insertNode(obj.retRoot(), 60, 50, 'L');
    obj.insertNode(obj.retRoot(), 60, 70, 'R');
    obj.insertNode(obj.retRoot(), 50, 45, 'L');
    obj.insertNode(obj.retRoot(), 50, 55, 'R');
    obj.insertNode(obj.retRoot(), 70, 65, 'L');
    obj.insertNode(obj.retRoot(), 70, 75, 'R');

    obj.displayLevelWise();

    string res = "Pre Rec-> ";
    obj.preOrderRec(obj.retRoot(), res);
    cout << endl
         << res << endl;

    res = "Pre Itr ->";
    obj.preOrderItr(obj.retRoot(), res);
    cout << endl
         << res << endl;

    res = "In Rec ->";
    obj.inOrderRec(obj.retRoot(), res);
    cout << endl
         << res << endl;

    res = "In Itr ->";
    obj.inOrderItr(obj.retRoot(), res);
    cout << endl
         << res << endl;

    res = "Post Rec ->";
    obj.postOrderRec(obj.retRoot(), res);
    cout << endl
         << res << endl;

    res = "Post Itr ->";
    obj.postOrderItr(obj.retRoot(), res);
    cout << endl
         << res << endl;

    int count = 0;
    obj.leaves(obj.retRoot(), count);
    cout << endl
         << "Leaves-> " << count << endl;

    count = 0;
    obj.internalNodes(obj.retRoot(), count);
    cout << endl
         << "Internal Nodes-> " << count << endl;

    int height = obj.height(obj.retRoot());
    cout << endl
         << "Height-> " << height << endl;

    res = "In Rec ->";
    obj.inOrderRec(obj.retRoot(), res);
    cout << endl
         << res << endl;

    obj.mirrorTree(obj.retRoot());

    res = "In Rec(Mirror) ->";
    obj.inOrderRec(obj.retRoot(), res);
    cout << endl
         << res << endl;

    obj.mirrorTree(obj.retRoot());

    obj.removeAssist(75);
    obj.displayLevelWise();

    return 0;
}