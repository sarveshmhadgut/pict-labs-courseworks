#include <iostream>
#include <vector>
#include <string>
#define size_stack 10
#define size_expression 100
using namespace std;

class Stack
{
private:
    int top;
    char stack_array[size_stack];
    friend class BalancedDelimiter;

public:
    Stack()
    {
        top = -1;
    }

    void pushback(char var)
    {
        if (top < size_stack)
        {
            top++;
            stack_array[top] = var;
        }

        else
        {
            cout << "\t\t\t\t\t\t\tStack Overflow!" << endl;
        }
    }

    char pop()
    {
        if (top > -1)
        {
            char c = stack_array[top];
            top--;
            return c;
        }

        else
        {
            cout << "\t\t\t\t\t\t\tStack Underflow!" << endl;
            return '0';
        }
    }

    char topChar()
    {
        if (top > -1)
        {
            return stack_array[top];
        }

        else
        {
            cout << "\t\t\t\t\t\t\tStack Underflow!" << endl;
            return '0';
        }
    }

    void display()
    {   
        
        if (top > -1)
        {
            cout << "\n\t\t\t\t\t\t\t\t\t_________\n\t\t\t\t\t\t\t\t\t|       |\n\t\t\t\t\t\t\t\t\t|  TOP  |\n\t\t\t\t\t\t\t\t\t|       |";
            for (int i = top; i >= 0; i--)
            {
                cout << "\n\t\t\t\t\t\t\t\t\t|  '" << stack_array[i] << "'  |\n\t\t\t\t\t\t\t\t\t|       |";
            }
            cout << "\n\t\t\t\t\t\t\t\t\t|_______|" << endl;
        }

        else if (top == -1)
        {
            cout << "\n\t\t\t\t\t\t\t\t\t_________\n\t\t\t\t\t\t\t\t\t|       |\n\t\t\t\t\t\t\t\t\t|  TOP  |\n\t\t\t\t\t\t\t\t\t|       |";
            cout << "\n\t\t\t\t\t\t\t\t\t|_______|" << endl;

        }
        
        
        
    }
};

class BalancedDelimiter
{
private:
    Stack brackets_stack;

public:
    void parenthesis()
    {
        cout << "\t\t\t\t\t\t\tEnter the expression: " << endl;
        cout << "\t\t\t\t\t\t\t";
        string expression_str;
        getline(cin, expression_str);
        cout << endl;

        for (int i = 0; i < int(expression_str.length()); i++)
        {   
            
            char *c = new char;
            c = &expression_str[i];

            if (*c == ' ' || *c == '+' || *c == '-' || *c == '*' || *c == '/' || *c == '%' || *c == '|' || *c == '<' || *c == '=' || *c == '>' || (*c >= '0' && *c <= '9') || (*c >= 'a' && *c <= 'z') || (*c >= 'A' && *c <= 'Z') || (*c >= 'a' && *c <= 'z'))
            {   
                continue;
            }

            else if (*c == '(' || *c == '[' || *c == '{')
            {
                brackets_stack.pushback(*c);
                cout << "\n\t\t\t\t\t\t\tStack when operator '"<< *c <<"' was scanned:" << endl;
                brackets_stack.display();
            }

            else if ((brackets_stack.topChar() == '(' && *c == ')') || (brackets_stack.topChar() == '[' && *c == ']') || (brackets_stack.topChar() == '{' && *c == '}'))
            {
                brackets_stack.pop();
                cout << "\n\t\t\t\t\t\t\tStack when operator '"<< *c <<"' was scanned:" << endl;
                brackets_stack.display();
            }

            else
            {
                if (!(*c == ')' || *c == ']' || *c == '}'))
                {
                    cout << "\n\t\t\t\t\t\t\tEntered expression is invalid!" << endl;
                }

                break;
            }
        }

        if (brackets_stack.top == -1)
        {
            cout << "\n\t\t\t\t\t\t\tEntered expression is well parenthesized!" << endl;
            cout << "\t\t\t\t\t\t\t_________________________________________" << endl;
        }

        else
        {
            cout << "\n\t\t\t\t\t\t\tEntered expression is not well parenthesized!" << endl;
            cout << "\t\t\t\t\t\t\t_________________________________________" << endl;
        }
    }
};

int main()
{
    string expression_str;
    // getline(cin, expression_str);
    bool flag = true;
    while (flag)
    {
        char option;
        cout << "\n\t\t\t\t\t\t\t_____________________________________________" << endl;
        cout << "\t\t\t\t\t\t\t|\t    OPERATION\t\tSYMBOL      |\n\t\t\t\t\t\t\t|___________________________________________|\n\t\t\t\t\t\t\t|\tBalanced Delimiter\t  'b'       |\n\t\t\t\t\t\t\t|\t       Exit\t\t  'e'       |" << endl;
        cout << "\t\t\t\t\t\t\t|___________________________________________|" << endl;
        cout << "\n\t\t\t\t\t\t\tEnter the symbol of operation:";
        cin >> option;
        switch (option)
        {
        case 'b':
        {
            string expression_str;
            getline(cin, expression_str);
            cout << expression_str << endl;
            string exp;
            BalancedDelimiter p;
            p.parenthesis();

            char continue_char;
            cout << "\n\t\t\t\t\t\t\tEnter 'e' to exit / any other key to continue: ";
            cin >> continue_char;
            if (continue_char == 'e')
            {
                flag = false;
                cout << "\n\t\t\t\t\t\t\tExit operation executed successfully!" << endl;
            }
            break;
        }

        case 'e':
        {
            flag = false;
            cout << "\n\t\t\t\t\t\t\tExit operation executed successfully!" << endl;
            break;
        }

        default:
        {
            cout << "\n\t\t\t\t\t\t\tEnter valid input!" << endl;
            break;
        }
        }
    }
    return 0;
}