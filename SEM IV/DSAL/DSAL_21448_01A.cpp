#include <iostream>
#include <cctype>
#include <string>
#include <iomanip>
#include <algorithm>
#define stack_size 100
using namespace std;

void message(const string &);
void print_order(const string &, const string &);

class Node //* class to define node structure of binary tree
{
    int data;
    Node *left;
    Node *right;
    friend class BinaryTree;
    friend class Stack;

public:
    Node()
    {
        left = NULL;
        right = NULL;
    }
    Node(int data)
    {
        this->data = data;
        left = NULL;
        right = NULL;
    }
};

class Stack //* user defined stack data structure
{
private:
    int top;
    Node *stack_array[stack_size];
    friend class BinaryTree;

public:
    Stack()
    {
        top = -1;
    }

    void push(Node *var) //* function to add data to the stack
    {
        if (!full())
        {
            top++;
            stack_array[top] = var;
            message(to_string(var->data) + " was pushed into the stack");
        }

        else
        {
            message("Stack Overflow");
        }
    }

    Node *pop() //* function to delete data from the stack
    {
        if (!empty())
        {
            Node *c = stack_array[top];
            message(to_string(c->data) + " was popped from the stack");
            top--;
            return c;
        }

        else
        {
            message("Stack Underflow!");
            return NULL;
        }
    }

    Node *peek() //* return element at the top of stack
    {
        if (empty())
        {
            return stack_array[top];
        }

        else
        {
            message("Stack is Empty!");
            return NULL;
        }
    }

    bool empty() //* checks whether the stack is empty
    {
        return top == -1;
    }

    bool full() //* checks whether the stack is full
    {
        return top == stack_size - 1;
    }

    void display() //* displays complete stack
    {
        if (top > -1)
        {
            cout << setw(81) << setfill(' ') << " "
                 << "  STACK  "
                 << " " << endl;
            cout << setw(81) << setfill(' ') << "_" << setw(10) << setfill('_') << "_" << endl;
            cout << setw(81) << setfill(' ') << "|" << setw(10) << setfill(' ') << "|" << endl;
            cout << setw(81) << setfill(' ') << "|"
                 << "   TOP   "
                 << "|" << endl;
            cout << setw(81) << setfill(' ') << "|" << setw(10) << setfill(' ') << "|" << endl;

            for (int i = top; i >= 0; i--)
            {
                cout << setw(81) << setfill(' ') << "|"
                     << "   " << stack_array[i]->data << "   "
                     << "|" << endl;
                cout << setw(81) << setfill(' ') << "|" << setw(10) << setfill(' ') << "|" << endl;
            }
            cout << setw(81) << setfill(' ') << "|" << setw(10) << setfill('_') << "|" << setfill(' ') << endl;
        }
        else if (top == -1)
        {
            cout << endl
                 << setw(81) << setfill(' ') << " "
                 << "  STACK  "
                 << " " << endl;
            cout << setw(81) << setfill(' ') << "_" << setw(10) << setfill('_') << "_" << endl;
            cout << setw(81) << setfill(' ') << "|" << setw(10) << setfill(' ') << "|" << endl;
            cout << setw(81) << setfill(' ') << "|"
                 << "  EMPTY  "
                 << "|" << endl;
            cout << setw(81) << setfill(' ') << "|" << setw(10) << setfill('_') << "|" << setfill(' ') << endl;
        }
    }
};

class BinaryTree // user defined binary tree data structure
{
    Node *root;

public:
    BinaryTree()
    {
        root = NULL;
    }

    void kickOff() //* initializes bin tree by setting up root node
    {
        int root_data;
        cout << endl
             << setw(80) << " "
             << "Enter data of root node-> ";
        cin >> root_data;

        this->root = new Node(root_data);
        message("Binary Tree was initialize with node " + to_string(root_data) + " as root!");
    }

    void insertNode(Node *parent, const int parent_val, const int data, const char option) //* inserts new node to L/R of a node
    {
        if (parent == NULL)
        {
            return;
        }

        if (parent->data == parent_val)
        {
            switch (option)
            {
            case 'L':
            {
                parent->left = new Node(data);
                message(to_string(data) + " was inserted to the left of " + to_string(parent->data));
                break;
            }

            case 'R':
            {
                parent->right = new Node(data);
                message(to_string(data) + " was inserted to the right of " + to_string(parent->data));
                break;
            }

            default:
            {
                break;
            }
            }
        }

        else
        {
            insertNode(parent->left, parent_val, data, option);
            insertNode(parent->right, parent_val, data, option);
        }
    }

    void create() //* method to create bin tree recursively
    {
        kickOff();
        bool flag = true;

        while (flag)
        {
            int parent_data, data;
            char option;

            cout << endl
                 << setw(80) << " "
                 << "Enter data of the parent node-> ";
            cin >> parent_data;

            cout << endl
                 << setw(80) << " "
                 << "Enter position of the node (L/R)-> ";
            cin >> option;

            cout << endl
                 << setw(80) << " "
                 << "Enter data of the node-> ";
            cin >> data;

            insertNode(root, parent_data, data, toupper(option));

            char add_more;
            cout << endl
                 << setw(80) << " "
                 << "Do you want to add more nodes? (Enter 'y' to continue)-> ";
            cin >> add_more;
            if (toupper(add_more) == 'Y')
            {
                flag = true;
            }

            else
            {
                flag = false;
            }
        }
    }

    void preOrder(Node *parent, string &str_order) //* method to perform recursive pre-order traversal
    {
        if (parent == NULL)
        {
            return;
        }

        str_order = str_order + to_string(parent->data) + " ";
        preOrder(parent->left, str_order);
        preOrder(parent->right, str_order);
    }

    void preOrderIterative(Node *parent, string &str_order) //* method to perform iterative pre-order traversal
    {
        Stack order_stack;

        if (parent == NULL)
        {
            return;
        }
        order_stack.push(parent);
        order_stack.display();

        while (!(order_stack.empty()))
        {
            Node *parent = order_stack.pop();
            order_stack.display();
            str_order = str_order + to_string(parent->data) + " ";

            if (parent->right != NULL)
            {
                order_stack.push(parent->right);
                order_stack.display();
            }

            if (parent->left != NULL)
            {
                order_stack.push(parent->left);
                order_stack.display();
            }
        }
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

    void inOrderIterative(Node *parent, string &str_order)
    {
        Stack order_stack;
        while (true)
        {
            while (parent != NULL)
            {
                order_stack.push(parent);
                order_stack.display();
                parent = parent->left;
            }

            if (order_stack.empty())
            {
                return;
            }

            parent = order_stack.pop();
            order_stack.display();
            str_order = str_order + to_string(parent->data) + " ";
            parent = parent->right;
        }
    }

    void postOrder(Node *parent, string &str_order) //* method to perform recursive post-order traversal
    {
        if (parent == NULL)
        {
            return;
        }

        postOrder(parent->left, str_order);
        postOrder(parent->right, str_order);
        str_order = str_order + to_string(parent->data) + " ";
    }

    void postOrderIterative(Node *root, string &str_order) //* method to perform iterative post-order traversal
    {
        if (root == NULL)
        {
            return;
        }

        Stack s1, s2;
        s1.push(root);

        while (!s1.empty())
        {
            Node *current = s1.pop();
            s2.push(current);
            s2.display();

            if (current->left)
            {
                s1.push(current->left);
            }

            if (current->right)
            {
                s1.push(current->right);
            }
        }

        while (!s2.empty())
        {
            str_order = str_order + to_string(s2.pop()->data) + " ";
            s2.display();
        }
    }

    void swapNodes(Node *travel) //* method to recursively swap left & right nodes
    {
        if (travel == NULL)
        {
            return;
        }

        swapNodes(travel->left);
        swapNodes(travel->right);

        Node *p = travel->left;
        travel->left = travel->right;
        travel->right = p;

        message("Node " + to_string(travel->left->data) + " & node " + to_string(travel->right->data) + " were swapped!");
    }

    int leaves(Node *travel, int &count) //* returns count of leaves of bin tree
    {
        if (travel != NULL)
        {
            leaves(travel->left, count);
            leaves(travel->right, count);

            if (travel->left == NULL && travel->right == NULL)
            {
                count++;
            }
        }
        return count;
    }

    int internalNodes(Node *travel, int &count) //* returns count of internal nodes of bin tree
    {
        if (travel != NULL)
        {
            internalNodes(travel->left, count);
            internalNodes(travel->right, count);

            if (!(travel->left == NULL && travel->right == NULL) && travel != root)
            {
                count++;
            }
        }
        return count;
    }

    int height(Node *parent) //* returns height of bin tree
    {
        if (parent == NULL)
        {
            return 0;
        }

        int height_left = height(parent->left);
        int height_right = height(parent->right);

        if (height_left > height_right)
        {
            return height_left + 1;
        }

        else
        {
            return height_right + 1;
        }
    }

    Node *replicate(Node *parent) //* return pointer to root node of replica tree
    {
        if (parent == NULL)
        {
            return NULL;
        }

        Node *new_parent = new Node(parent->data);

        new_parent->left = replicate(parent->left);
        new_parent->right = replicate(parent->right);

        return new_parent;
    }

    void erase(Node *travel) //* method to erases bin tree recursively
    {
        if (travel != NULL)
        {
            string del_data = to_string(travel->data);
            erase(travel->left);
            erase(travel->right);

            travel->left = travel->right = NULL;

            delete travel;
            message("Node " + del_data + " has been deleted!");
        }
    }

    Node *return_root() //* returns pointer to the root node
    {
        return root;
    }
};

void menu() //* displays methods menu
{
    cout << setw(80) << " " << setfill('_') << setw(65) << "_" << setfill(' ') << endl;
    cout << setw(80) << " "
         << "|\t\tOperation\t\t\tSymbol\t\t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill('_') << setw(64) << "|" << setfill(' ') << endl;
    cout << setw(80) << " "
         << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " "
         << "|\t\t Seeding \t\t\t  s  \t\t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " "
         << "|\t\t Insert  \t\t\t  i  \t\t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " "
         << "|\t\t Create  \t\t\t  c  \t\t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " "
         << "|\t\tTraversal\t\t\t  t  \t\t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " "
         << "|\t\tReplicate\t\t\t  r  \t\t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " "
         << "|\t\t Count   \t\t\t  n  \t\t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " "
         << "|\t\t Erase   \t\t\t  e  \t\t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " "
         << "|\t\t Exit    \t\t\t  x  \t\t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill('_') << setw(64) << "|" << setfill(' ') << endl;
}
void message(const string &msg) //* displays messages
{
    cout << setw(80) << " " << setw(msg.length() + 10) << setfill('_') << "_" << setfill(' ') << endl;
    cout << setw(80) << " "
         << "|" << setw(msg.length() + 9) << setfill(' ') << "|" << endl;
    cout << setw(80) << " "
         << "|    " << msg << "    |" << endl;
    cout << setw(80) << " "
         << "|" << setw(msg.length() + 9) << setfill('_') << "|" << setfill(' ') << endl;
}
void print_order(const string &type, const string &str_order) //* prints traversal order
{
    cout << setw(80) << " " << setw(str_order.length() + type.length() + 8) << setfill('_') << "_" << setfill(' ') << endl;
    cout << setw(80) << " "
         << "|" << setw(str_order.length() + type.length() + 7) << setfill(' ') << "|" << endl;
    cout << setw(80) << " "
         << "|   " << type << str_order << "   |" << endl;
    cout << setw(80) << " "
         << "|" << setw(str_order.length() + type.length() + 7) << setfill('_') << "|" << setfill(' ') << endl;
}
void traversal_menu() //* displays traversal methods menu
{
    cout << setw(80) << " " << setfill('_') << setw(65) << "_" << setfill(' ') << endl;
    cout << setw(80) << " "
         << "|\t\t   Order   \t\t\tSymbol   \t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill('_') << setw(64) << "|" << setfill(' ') << endl;
    cout << setw(80) << " "
         << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " "
         << "|\t\tPreorder(I)\t\t\t pre-i   \t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " "
         << "|\t\tPreorder(R)\t\t\t pre-r   \t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " "
         << "|\t\t Inorder(I)\t\t\t in-i    \t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " "
         << "|\t\t Inorder(R)\t\t\t in-r    \t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " "
         << "|\t\tPostorder(I)\t\t\t post-i \t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " "
         << "|\t\tPostorder(R)\t\t\t post-r \t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " "
         << "|\t\t   Exit    \t\t\t exit   \t|" << endl;
    cout << setw(80) << " "
         << "|" << setfill('_') << setw(64) << "|" << setfill(' ') << endl;
}

int main()
{
    BinaryTree user_tree;
    bool flag = true;
    while (flag) //* infinite loop to execute bin tree methods
    {
        menu();
        char option;
        cout << endl
             << setw(80) << " "
             << "Enter the symbol of the operation-> ";
        cin >> option;

        switch (tolower(option))
        {
        case 's': //* case : seeding
        {
            user_tree.kickOff();
            break;
        }
        case 'i': //* case : insert
        {
            int parent_data, data;
            char option;

            cout << endl
                 << setw(80) << " "
                 << "Enter data of the parent node-> ";
            cin >> parent_data;

            cout << endl
                 << setw(80) << " "
                 << "Enter position of the node (L/R)-> ";
            cin >> option;

            cout << endl
                 << setw(80) << " "
                 << "Enter data of the node-> ";
            cin >> data;

            user_tree.insertNode(user_tree.return_root(), parent_data, data, toupper(option));
            break;
        }
        case 'c': //* case : create bin tree
        {
            user_tree.create();
            break;
        }
        case 't': //* case : traversal
        {
            string travel_option;
            traversal_menu();

            cout << endl
                 << setw(80) << " "
                 << "Enter the traversal method symbol-> ";
            cin >> travel_option;
            transform(travel_option.begin(), travel_option.end(), travel_option.begin(), ::tolower);
            string str_order = "";
            if (travel_option == "pre-r") //* case : recursive pre-order
            {
                user_tree.preOrder(user_tree.return_root(), str_order);
                print_order("Pre-order Expression-> ", str_order);
            }

            else if (travel_option == "in-r") //* case : recursive in-order
            {
                user_tree.inOrder(user_tree.return_root(), str_order);
                print_order("In-order Expression-> ", str_order);
            }

            else if (travel_option == "post-r") //* case : recursive post-order
            {

                user_tree.postOrder(user_tree.return_root(), str_order);
                print_order("Post-order Expression-> ", str_order);
            }

            else if (travel_option == "pre-i") //* case : iterative pre-order
            {
                user_tree.preOrderIterative(user_tree.return_root(), str_order);
                print_order("Pre-Order Expression-> ", str_order);
            }

            else if (travel_option == "in-i") //* case : iterative in-order
            {
                user_tree.inOrderIterative(user_tree.return_root(), str_order);
                print_order("In-Order Expression-> ", str_order);
            }

            else if (travel_option == "post-i") //* case : iterative post-order
            {
                user_tree.postOrderIterative(user_tree.return_root(), str_order);
                print_order("Post-Order Expression-> ", str_order);
            }

            else if (travel_option == "exit") //* case : exit traversal
            {
                message("Quitting traversal operation");
            }

            else //* case : exceptional operations
            {
                message("Invalid Operation!");
            }
            break;
        }
        case 'r': //* case : replicate
        {
            Node *replica_root = user_tree.replicate(user_tree.return_root());
            cout << setw(80) << " " << setw(89 + 10) << setfill('_') << "_" << setfill(' ') << endl;
            cout << setw(80) << " "
                 << "|" << setw(89 + 9) << setfill(' ') << "|" << endl;
            cout << setw(80) << " "
                 << "|    "
                 << "Copy of Binary tree (Root addr-> " << user_tree.return_root() << " ) was created at root address-> " << replica_root << "."
                 << "    |" << endl;
            cout << setw(80) << " "
                 << "|" << setw(89 + 9) << setfill('_') << "|" << setfill(' ') << endl;
            break;
        }
        case 'n': //* case : count of leaves & internal nodes
        {
            int count_leaves = 0, count_internal = 0;
            user_tree.leaves(user_tree.return_root(), count_leaves);
            message("Count of leaves-> " + to_string(count_leaves));

            user_tree.internalNodes(user_tree.return_root(), count_internal);
            message("Count of internal nodes-> " + to_string(count_internal));
            break;
        }
        case 'h': //* case : height of bin tree
        {
            int tree_height = user_tree.height(user_tree.return_root()) - 1;
            message("Height of the binary tree-> " + to_string(tree_height));
        }
        case 'e': //* case : erase tree
        {
            user_tree.erase(user_tree.return_root());
            message("Binary tree has been successfully erased from the database!");
            break;
        }
        case 'x': //* case : exit operation (end loop)
        {
            flag = false;
            message("Exit operation executed successfully!");
            break;
        }
        default: //* case : exceptional operations
        {
            message("Invalid operation!");
            break;
        }
        }

        if (option != 'c') //* case : continue operation
        {
            cout << endl
                 << setw(80) << " "
                 << "Enter 'q' to quit / any other key to continue-> ";
            cin >> option;
            if (option == 'q')
            {
                message("Exit operation executed successfully!");
                flag = false;
            }
        }
    }
    return 0;
}