#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

void message(const string &);
class Node
{
private:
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

    void insert() //* inserts element into the BST
    {
        int val;
        cout << endl << setw(80)<< " "  << "Enter the value of data-> ";
        cin >> val;
        Node *current = new Node(val);

        if (!root)
        {
            root = current;
            message("Binary Seach Tree was initialized with node '" + to_string(current->data) + "' as root node.");
            return;
        }

        Node *travel = root;
        while (travel)
        {

            if (current->data == travel->data)
            {
                Node *p = travel->right;
                travel->right = current;
                current->right = p;
                message("'" + to_string(current->data) + "' was inserted to the right of " + to_string(travel->data));
                return;
            }

            else if (current->data > travel->data)
            {
                if (!travel->right)
                {
                    travel->right = current;
                    message("'" + to_string(current->data) + "' was inserted to the right of " + to_string(travel->data));
                    return;
                }
                travel = travel->right;
            }

            else
            {
                if (!travel->left)
                {
                    travel->left = current;
                    message("'" + to_string(current->data) + "' was inserted to the left of " + to_string(travel->data));
                    return;
                }
                travel = travel->left;
            }
        }
    }

    int longestPath(Node *parent) //* returns the length of the longest path
    {
        if (!parent)
        {
            return 0;
        }

        int len_left = longestPath(parent->left);
        int len_right = longestPath(parent->right);

        if (len_left > len_right)
        {
            return 1 + len_left;
        }
        else
        {
            return 1 + len_right;
        }
    }

    int min() //* returns the smallest element from the BST
    {
        if (!root)
        {
            return -1;
        }

        Node *travel = root;
        while (travel->left)
        {
            travel = travel->left;
        }

        return travel->data;
    }

    int max() //* returns the greatest element from the BST
    {
        if (!root)
        {
            return -1;
        }

        Node *travel = root;
        while (travel->right)
        {
            travel = travel->right;
        }

        return travel->data;
    }

    void swap(Node *parent) //* swaps left & right nodes recursively
    {
        if (!parent)
        {
            return;
        }

        swap(parent->left);
        swap(parent->right);

        Node *p = parent->left;
        parent->left = parent->right;
        parent->right = p;

        message("Node '" + to_string(parent->right->data) + "' & node '" + to_string(parent->left->data) + "' were swapped");
    }

    void inOrder(Node *parent, string &str_order) //* method to perform recursive in-order traversal
    {
        if (parent == NULL)
        {
            return;
        }

        inOrder(parent->left, str_order);
        str_order = str_order + to_string(parent->data) + " ";
        inOrder(parent->right, str_order);
    }

    bool search(int key) //*searches key into the BST
    {
        if (!root)
        {
            return false;
        }

        Node *travel = root;
        while (travel)
        {
            if (travel->data == key)
            {

                return true;
            }

            else if (travel->data > key)
            {
                travel = travel->left;
            }

            else
            {
                travel = travel->right;
            }
        }
        return false;
    }

    void del(Node *parent) //* deletes each node from the BST recursively
    {
        if (!parent)
        {
            return;
        }

        del(parent->left);
        del(parent->right);

        parent->left = NULL;
        parent->right = NULL;

        message("Node '" + to_string(parent->data) + "' was deleted");
        delete parent;
    }

    Node* deleteNodeIterative(Node* root, int value) {
        Node* current = root;
        Node* parent = nullptr;

        while (current != nullptr && current->data != value)
        {
            parent = current;
            if (value < current->data)
                current = current->left;
            else
                current = current->right;
        }

        if (current == nullptr)
            return root;

        if (current->left == nullptr)
        {
            Node* temp = current->right;
            delete current;
            if (parent == nullptr)
                return temp;
            else if (parent->left == current)
                parent->left = temp;
            else
                parent->right = temp;
        }
        else if (current->right == nullptr)
        {
            Node* temp = current->left;
            delete current;
            if (parent == nullptr)
                return temp;
            else if (parent->left == current)
                parent->left = temp;
            else
                parent->right = temp;

        }

        else {
            Node* successorParent = current;
            Node* successor = current->right;
            while (successor->left != nullptr)
            {
                successorParent = successor;
                successor = successor->left;
            }

            current->data = successor->data;

            if (successorParent->left == successor)
                successorParent->left = successor->right;
            else
                successorParent->right = successor->right;
            delete successor;
        }
        return root;
    }


    Node *return_root()  //*returns pointer to the root node of the BST
    {
        return root;
    }
};

void menu() //* displays methods menu
{
    cout << setw(80) << " " << setfill('_') << setw(65) << "_" << setfill(' ') << endl;
    cout << setw(80) << " " << "|\t\tOperation\t\t\tSymbol\t\t|" <<endl;
    cout << setw(80) << " " << "|"<< setfill('_') << setw(64) <<"|"<< setfill(' ') <<endl;
    cout << setw(80) << " " << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " " << "|\t\t Create  \t\t\t  c  \t\t|" << endl;
    cout << setw(80) << " " << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " " << "|\t\t Insert  \t\t\t  i  \t\t|" << endl;
    cout << setw(80) << " " << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " " << "|\t\t Traverse\t\t\t  t  \t\t|" << endl;
    cout << setw(80) << " " << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " " << "|\t\t Min     \t\t\t  m  \t\t|" << endl;
    cout << setw(80) << " " << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " " << "|\t\t Max     \t\t\t  M  \t\t|" << endl;
    cout << setw(80) << " " << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " " << "|\t\t Longest \t\t\t  l  \t\t|" << endl;
    cout << setw(80) << " " << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " " << "|\t\t Swap    \t\t\t  s  \t\t|" << endl;
    cout << setw(80) << " " << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " " << "|\t\t Search  \t\t\t  f  \t\t|" << endl;
    cout << setw(80) << " " << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " " << "|\t\t Delete  \t\t\t  d  \t\t|" << endl;
    cout << setw(80) << " " << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " " << "|\t\t Exit    \t\t\t  x  \t\t|" << endl;
    cout << setw(80) << " " << "|"<< setfill('_') << setw(64) <<"|" << setfill(' ') << endl;
}
void message(const string &msg) //* displays messages
{
    cout << setw(80) << " " << setw(msg.length() + 10) << setfill('_') << "_" << setfill(' ') << endl;
    cout << setw(80) << " " << "|" << setw(msg.length() + 9) << setfill(' ') << "|" << endl;
    cout << setw(80) << " " << "|    " << msg << "    |" << endl;
    cout << setw(80) << " " << "|" << setw(msg.length() + 9) << setfill('_') << "|" << setfill(' ') << endl;
}
void print_order(const string &type,const string &str_order) //* prints traversal order
{
    cout << setw(80) << " " << setw(str_order.length() + type.length() + 8) << setfill('_') << "_" << setfill(' ') << endl;
    cout << setw(80) << " " << "|" << setw(str_order.length() + type.length() + 7) << setfill(' ') << "|" << endl;
    cout << setw(80) << " " << "|   "<< type << str_order << "   |" << endl;
    cout << setw(80) << " " << "|" << setw(str_order.length() + type.length() + 7) << setfill('_') << "|" << setfill(' ')  << endl;
}

int main()
{
    BST user_BST;
    bool flag = true;
    while (flag)  //* infinite loop to execute bin tree methods
    {
        menu();
        char option;
        cout << endl << setw(80)<< " "  << "Enter the symbol of the operation-> ";
        cin >> option;
        switch (option)
        {
        case 'c':
        {
            int count;
            cout << endl << setw(80)<< " "  << "Enter count of elements to insert-> ";
            cin >> count;
            for (auto i = 0; i < count; i++)
            {
                user_BST.insert();
            }
            break;
        }

        case 'i':
        {
            user_BST.insert();
            break;
        }

        case 't':
        {
            string ord_string;
            user_BST.inOrder(user_BST.return_root(), ord_string);
            print_order("In-order Expression-> ", ord_string);
            break;
        }

        case 'l':
        {
            int len = user_BST.longestPath(user_BST.return_root());
            message("Number of nodes in the longest path->" + to_string(len));
            break;
        }

        case 'm':
        {
            int minVal = user_BST.min();
            message("Minimum valued element from the tree->" + to_string(minVal));
            break;
        }

        case 'M':
        {
            int maxVal = user_BST.max();
            message("Maximum valued element from the tree->" + to_string(maxVal));
            break;
        }


        case 's':
        {
            user_BST.swap(user_BST.return_root());
            break;
        }


        case 'f':
        {
            int key;
            cout << endl << setw(80)<< " "  << "Enter the value to search in BST-> ";
            cin >> key;
            bool res = user_BST.search(key);
            if (res)
            {
                message("Element" + to_string(key)+ " was found in BST");
            }

            else
            {
                message("Element" + to_string(key)+ " was not found in BST");
            }

            break;
        }

        case 'd':
        {
            user_BST.del(user_BST.return_root());
            message("Binary Search Tree was deleted successfully!");
            break;
        }

        case 'x':
        {
            flag = false;
            message("Exit operation executed successfully");
            break;
        }

        default:
        {
            message("Invalid Operation");
            break;
        }
        }

        if (option != 'c') //* case : continue operation
        {
            cout << endl << setw(80)<< " " << "Enter 'x' to quit / any other key to continue-> ";
            cin >> option;
            if (option == 'x')
            {
                message("Exit operation executed successfully!");
                flag = false;
            }
        }
    }
    return 0;
}