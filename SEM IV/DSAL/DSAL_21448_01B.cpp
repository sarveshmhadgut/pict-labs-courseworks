#include<iostream>
#include<iomanip>
#include<string>
#define stack_size 100
using namespace std;

void message(const string &);
class Node
{
    char data;
    Node *left, *right;
    friend class expressionTree;
    friend class Stack;

public:
    Node()
    {
        this->data = ' ';
        this->left = NULL;
        this->right = NULL;
    }

    Node(char data)
    {
        this->data = data;
        this->left = NULL;
        this->right = NULL;
    }
};

class Stack //* user defined stack data structure
{
private:
    int top;
    Node* stack_array[stack_size];
    friend class BinaryTree;

public:
    Stack()
    {
        top = -1;
    }

    void push(Node* var)  //* function to add data to the stack
    {
        if (!full())
        {
            top++;
            stack_array[top] = var;
        }

        else
        {
            message("Stack Overflow");
        }
    }

    Node* pop() //* function to delete data from the stack
    {
        if (!empty())
        {
            Node* c = stack_array[top];
            top--;
            return c;
        }

        else
        {
            message("Stack Underflow!");
            return NULL;
        }
    }

    Node* peek()  //* return element at the top of stack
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

    bool empty()  //* checks whether the stack is empty
    {
        return top == -1;
    }

    bool full() //* checks whether the stack is full
    {
        return top == stack_size-1;
    }

    void display() //* displays complete stack
    {
        if (top > -1)
        {
            cout << setw(81)<<setfill(' ')<<" " <<"  STACK  " << " " << endl;
            cout << setw(81)<<setfill(' ')<<"_" << setw(10) << setfill('_') << "_" << endl;
            cout << setw(81)<<setfill(' ')<<"|" << setw(10) << setfill(' ') << "|" << endl;
            cout << setw(81)<<setfill(' ')<<"|" <<"   TOP   " << "|" << endl;
            cout << setw(81)<<setfill(' ')<<"|" << setw(10) << setfill(' ') << "|" << endl;

            for (int i = top; i >= 0; i--)
            {
                cout << setw(81) << setfill(' ') << "|" << "    " << stack_array[i]->data << "    " << "|" << endl;
                cout << setw(81)<<setfill(' ')<<"|" << setw(10) << setfill(' ') << "|" << endl;
            }
            cout << setw(81)<<setfill(' ')<<"|" << setw(10) << setfill('_') << "|" << setfill(' ')  << endl;

        }
        else if (top == -1)
        {
            cout << endl << setw(81)<<setfill(' ')<<" " <<"  STACK  " << " " << endl;
            cout << setw(81)<<setfill(' ')<<"_" << setw(10) << setfill('_') << "_" << endl;
            cout << setw(81)<<setfill(' ')<<"|" << setw(10) << setfill(' ') << "|" << endl;
            cout << setw(81)<<setfill(' ')<<"|" <<"  EMPTY  " << "|" << endl;
            cout << setw(81)<<setfill(' ')<<"|" << setw(10) << setfill('_') << "|" << setfill(' ')  << endl;
        }
    }
};

class expressionTree
{
    Node *root;

public:
    void create(const string &expression)
    {
        Stack exp_stack;
        Node *p = NULL;
        for (int i = expression.length() - 1; i >= 0; --i)
        {
            Node *p = new Node(expression[i]);
            string str_p(1, p->data);
            if (i == 0)
            {
                root = p;
            }

            if (expression[i] == ' ')
            {
                continue;
            }

            else if (isalNum(expression[i]))
            {
                exp_stack.push(p);
            }

            else if (isOperator(expression[i]))
            {
                Node *pl = exp_stack.pop();
                Node *pr = exp_stack.pop();

                p->left = pl;
                string str_left(1, pl->data);
                message("Node '" + str_left + "' was inserted to the left of node '" + str_p + "'.");

                p->right = pr;
                string str_right(1, pr->data);
                message("Node '" + str_right + "' was inserted to the right of node '" + str_p + "'.");
                exp_stack.push(p);
            }

            else
            {
                message("Invalid Expresion!");
                break;
            }
        }
    }

    void postOrder(string &str_order)
    {
        if (root == NULL)
        {
            return;
        }

        Stack s1, s2;
        s1.push(root);

        while (!s1.empty())
        {
            Node* current = s1.pop();
            s2.push(current);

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
            string str1(1, s2.pop()->data);
            str_order = str_order + str1 + " ";
        }
    }

    int operatorCount(Node *parent, int &operand_count)
    {
        if (parent != NULL)
        {
            operatorCount(parent->left,operand_count);
            operatorCount(parent->right,operand_count);

            if (isOperator(parent->data))
            {
                operand_count++;
            }
        }
        return operand_count;
    }

    int operandCount(Node *parent, int &operand_count)
    {
        if (parent != NULL)
        {
            operandCount(parent->left,operand_count);
            operandCount(parent->right,operand_count);

            if (isalNum(parent->data))
            {
                operand_count++;
            }
        }
        return operand_count;
    }

    bool isalNum(char c)
    {
        return ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'));
    }

    bool isOperator(char c)
    {
        return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
    }

    Node * ret_root()
    {
        return this->root;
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
    cout << setw(80) << " " << "|\t\t Postorder\t\t\t  p  \t\t|" << endl;
    cout << setw(80) << " " << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " " << "|\t\t Count   \t\t\t  n  \t\t|" << endl;
    cout << setw(80) << " " << "|" << setfill(' ') << setw(64) << "|" << endl;
    cout << setw(80) << " " << "|\t\t Exit    \t\t\t  x  \t\t|" << endl;
    cout << setw(80) << " " << "|"<< setfill('_') << setw(64) <<"|" << setfill(' ') << endl;
}
void message(const string &msg) //* displays messages
{
    cout << setw(80) << " " << setw(msg.length() + 10) << setfill('_') << "_" << setfill(' ')  << endl;
    cout << setw(80) << " " << "|" << setw(msg.length() + 9) << setfill(' ') << "|"<< endl;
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
    expressionTree user_tree;
    bool flag = true;
    while (flag)  //* infinite loop to execute bin tree methods
    {
        menu();
        char option;
        cout << endl << setw(80)<< " "  << "Enter the symbol of the operation-> ";
        cin >> option;

        switch (tolower(option))
        {
        case 'c': //* case : create bin tree
        {
            string expression;
            cout << endl << setw(80) << " " << "Enter your prefix mathematical expression-> ";
            cin >> expression;
            user_tree.create(expression);
            break;
        }
        case 'p': //* case : traversal
        {
            string str_order = "";
            user_tree.postOrder(str_order);
            print_order("Post-Order Expression-> ", str_order);
            break;
        }
        case 'n': //* case : count of leaves & internal nodes
        {
            int count_operands = 0,count_operators = 0;
            user_tree.operandCount(user_tree.ret_root(), count_operands);
            message("Count of operands-> " + to_string(count_operands));

            user_tree.operatorCount(user_tree.ret_root(), count_operators);
            message("Count of operators-> " + to_string(count_operators));
            break;
        }
        case 'x': //* case : exit operation (end loop)
        {
            flag = false;
            message("Exit operation executed successfully!");
            break;
        }
        default:  //* case : exceptional operations
        {
            message("Invalid operation!");
            break;
        }
        }

        if (option != 'c') //* case : continue operation
        {
            cout << endl << setw(80)<< " " << "Enter 'q' to quit / any other key to continue-> ";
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