#include <iostream>
#include <iomanip>
using namespace std;

void message(const string &);
class Node
{
private:
    int data;
    bool lBit, rBit;
    Node *left, *right;

    friend class TBSTree;

public:
    Node()
    {
        left = right = nullptr;
        lBit = rBit = true;
    }

    Node(int data)
    {
        this->data = data;
        left = right = nullptr;
        lBit = rBit = true;
    }
};

class TBSTree
{
private:
    Node *root;

public:
    TBSTree()
    {
        root = new Node(-1);
        root->left = root->right = root;
        root->lBit = true;
        root->rBit = true;
    }

    void create()
    {
        int count;
        cout << endl
             << setw(115) << "Enter count of node to be added-> ";
        cin >> count;
        for (int i = 0; i < count; i++)
        {
            insert();
        }
    }

    void insert()
    {
        int val;
        cout << endl
             << setw(115) << "Enter data of node-> ";
        cin >> val;
        Node *current = new Node(val);

        if (isEmpty())
        {
            current->left = root->left;
            current->right = root;
            root->left = current;
            root->lBit = false;
            message("Threaded Binary Search Tree was initialized with Node '" + to_string(current->data) + "'.");
            return;
        }

        Node *travel = root->left;
        while (true)
        {
            if (current->data < travel->data)
            {
                if (travel->lBit)
                {
                    current->left = travel->left;
                    current->right = travel;

                    travel->lBit = false;
                    travel->left = current;

                    message("Node '" + to_string(current->data) + "' was inserted to the left of Node '" + to_string(travel->data) + "'.");
                    return;
                }

                else
                    travel = travel->left;
            }

            else
            {
                if (travel->rBit)
                {
                    current->right = travel->right;
                    current->left = travel;

                    travel->rBit = false;
                    travel->right = current;
                    message("Node '" + to_string(current->data) + "' was inserted to the right of Node '" + to_string(travel->data) + "'.");
                    return;
                }

                else
                    travel = travel->right;
            }
        }
    }

    void inOrder(string &orderStr)
    {
        if (isEmpty())
        {
            message("Threaded Binary Search Tree is empty!");
            return;
        }

        Node *travel = root->left;
        while (!travel->lBit)
        {
            travel = travel->left;
        }

        while (travel != root)
        {
            orderStr = orderStr + to_string(travel->data) + " ";
            travel = nextInOrder(travel);
        }
    }

    Node *nextInOrder(Node *travel)
    {
        if (travel->rBit)
        {
            return travel->right;
        }
        travel = travel->right;

        while (!travel->lBit && travel != root)
        {
            travel = travel->left;
        }
        return travel;
    }

    void preOrder(string &orderStr)
    {
        if (isEmpty())
        {
            message("Threaded Binary Search Tree is empty!");
            return;
        }

        Node *travel = root->left;
        while (travel != root)
        {
            orderStr = orderStr + to_string(travel->data) + " ";
            travel = nextPreOrder(travel);
        }
    }

    Node *nextPreOrder(Node *travel)
    {
        if (!travel->lBit)
            return travel->left;

        if (!travel->rBit)
            return travel->right;

        while (travel != root)
        {
            if (travel == root)
                return travel;

            travel = travel->right;
        }
        return travel->right;
    }

    void search()
    {
        int key;
        cout << endl
             << setw(105) << "Enter your search key-> ";
        cin >> key;

        if (isEmpty())
        {
            message("Threaded Binary Search Tree is empty!");
            return;
        }

        Node *travel = root->left;
        while (!travel->lBit)
        {
            travel = travel->left;
        }

        while (travel != root)
        {
            if (travel->data == key)
            {
                message("Search key was found in Threaded Binary Search Tree");
                return;
            }

            travel = nextInOrder(travel);
        }

        message("Search key was not found in Threaded Binary Search Tree");
    }

    Node *prevInOrder(Node *travel)
    {
        if (travel->lBit)
        {
            return travel->left;
        }
        travel = travel->left;
        while (!travel->rBit && travel != root)
        {
            travel = travel->right;
        }
        return travel;
    }

    void remove(int key)
    {
        if (isEmpty())
        {
            message("Threaded Binary Search Tree is empty!");
            return;
        }

        Node *parent = root;
        Node *current = root->left;
        Node *foundNode = nullptr;

        while (current != root && foundNode == nullptr) // Search for the node to be deleted
        {
            if (current->data == key)
                foundNode = current;

            else
            {
                parent = current;
                if (key < current->data)
                {
                    if (!current->lBit)
                        current = current->left;

                    else
                        break;
                }
                else
                {
                    if (!current->rBit)
                        current = current->right;

                    else
                        break;
                }
            }
        }

        if (foundNode == nullptr)
        {
            message("Node with the given key not found in the tree.");
            return;
        }

        if (foundNode->lBit && foundNode->rBit)
        {
            if (parent->left == foundNode)
            {
                parent->left = foundNode->left;
                parent->lBit = true;
            }
            else
            {
                parent->right = foundNode->right;
                parent->rBit = true;
            }
            delete foundNode;
        }

        else if (!foundNode->lBit && !foundNode->rBit) // Case 2: Node to be deleted has two children
        {
            Node *successor = nextInOrder(foundNode);
            Node *succParent = root;
            while (succParent->right != successor)
            {
                succParent = succParent->right;
            }

            foundNode->data = successor->data;

            if (succParent->right == successor)
            {
                succParent->rBit = true;
                succParent->right = successor->right;
            }
            else
            {
                succParent->left = successor->left;
                succParent->lBit = true;
            }
            delete successor;
        }

        else // Case 3: Node to be deleted has one child
        {
            Node *child = (foundNode->lBit) ? foundNode->left : foundNode->right;
            if (parent->left == foundNode)
                parent->left = child;

            else
                parent->right = child;

            // Update the thread of the predecessor or successor
            Node *predOrSucc = (foundNode->lBit) ? prevInOrder(foundNode) : nextInOrder(foundNode);
            if (predOrSucc != nullptr)
            {
                if (foundNode->lBit)
                {
                    predOrSucc->rBit = true;
                    predOrSucc->right = foundNode->right;
                }
                else
                {
                    predOrSucc->lBit = true;
                    predOrSucc->left = foundNode->left;
                }
            }
            delete foundNode;
        }
    }

    bool isEmpty()
    {
        return (root->left == root && root->right == root);
    }
};

void message(const string &msg)
{
    cout << setw(80) << "_"
         << setw(msg.length() + 10) << setfill('_') << " " << setfill(' ') << endl
         << setw(80) << "|" << setw(msg.length() + 9) << setfill(' ') << "|" << endl
         << setw(84) << "|    " << msg << "    |" << endl
         << setw(80) << "|" << setw(msg.length() + 9) << setfill('_') << "|" << setfill(' ') << endl;
}
void menu() //* displays methods menu
{
    cout << setw(80) << "_" << setfill('_') << setw(57) << "_" << setfill(' ') << endl
         << setw(103) << "|\t Operation\t\t\tSymbol\t\t|" << endl
         << setw(80) << "|" << setfill('_') << setw(57) << "|" << setfill(' ') << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Create  \t\t\t   c \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t InOrder \t\t\t   i \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t PreOrder\t\t\t   p \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Search  \t\t\t   s \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Delete  \t\t\t   d \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Exit    \t\t\t   x \t\t|" << endl
         << setw(80) << "|" << setfill('_') << setw(57) << "|" << setfill(' ') << endl
         << endl;
}
void print_order(const string &type, const string &str_order) //* prints traversal order
{
    cout << setw(80) << " " << setw(str_order.length() + type.length() + 8) << setfill('_') << "_" << setfill(' ') << endl
         << setw(81) << "|" << setw(str_order.length() + type.length() + 7) << setfill(' ') << "|" << endl
         << setw(84) << "|   " << type << str_order << "   |" << endl
         << setw(81) << "|" << setw(str_order.length() + type.length() + 7) << setfill('_') << "|" << setfill(' ') << endl;
}

int main()
{
    TBSTree user_tree;
    bool flag = true;
    while (flag)
    {
        menu();
        char option;
        cout << setw(115) << "Enter the symbol of the operation-> ";
        cin >> option;

        switch (option)
        {
        case 'c':
        {
            user_tree.create();
            break;
        }
        case 'a':
        {
            user_tree.insert();
            break;
        }
        case 'i':
        {
            string orderStr = "";
            user_tree.inOrder(orderStr);
            print_order("InOrder expression-> ", orderStr);
            break;
        }
        case 'p':
        {
            string orderStr = "";
            user_tree.preOrder(orderStr);
            print_order("PreOrder expression-> ", orderStr);
            break;
        }
        case 's':
        {
            user_tree.search();
            break;
        }
        case 'd':
        {
            int key;
            cout << setw(115) << "Enter the delete key-> ";
            cin >> key;
            user_tree.remove(key);
            break;
        }
        case 'x':
        {
            flag = false;
            message("Exit operation executed successfully!");
            break;
        }
        default:
            message("Invalid Operation!");
            break;
        }

        if (option != 'c' && option != 'x') //* case : continue operation
        {
            cout << endl
                 << setw(128) << "Enter 'q' to quit / any other key to continue-> ";
            cin >> option;

            if (option == 'q')
            {
                flag = false;
                message("Exit operation executed successfully!");
            }
        }
    }

    return 0;
}
