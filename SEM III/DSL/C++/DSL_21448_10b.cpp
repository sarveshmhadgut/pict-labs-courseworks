#include <iostream>
#include <string>
using namespace std;
#define size 100
class Stack
{
    int *arr;
    int top;

public:
    Stack()
    {
        arr = new int[size];
        top = -1;
    }
    void push(int c)
    {
        if (top == size - 1)
        {
            cout << "\n\t\t\t\t\t\t\t\t\tStack Overflow";
        }

        top++;
        arr[top] = c;
    }
    int pop()
    {
        if (top == -1)
        {
            cout << "\n\t\t\t\t\t\t\t\t\tStack Underflow" << endl;
        }

        int t = arr[top];
        top--;
        return t;
    }

    int Top()
    {
        if (top == -1)
        {
            cout << "\n\t\t\t\t\t\t\t\t\tStack is Empty";
        }
        return arr[top];
    }

    bool isEmpty()
    {
        return top == -1;
    }

    void display()
    {

        if (top > -1)
        {
            cout << "\n\t\t\t\t\t\t\t\t\t_________\n\t\t\t\t\t\t\t\t\t|       |\n\t\t\t\t\t\t\t\t\t|  TOP  |\n\t\t\t\t\t\t\t\t\t|       |";
            for (int i = top; i >= 0; i--)
            {
                cout << "\n\t\t\t\t\t\t\t\t\t|  " << arr[i] << "  |\n\t\t\t\t\t\t\t\t\t|       |";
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

int postFixEvaluation(string expr)
{
    Stack st;
    for (int i = 0; i < expr.length(); i++)
    {
        if (expr[i] == ' ')
            continue;

        else if (isdigit(expr[i]))
        {
            int num = 0;
            while (isdigit(expr[i]))
            {
                num = num * 10 + (int)(expr[i] - '0');
                i++;
            }

            i--;
            cout << "\n\t\t\t\t\t\t\t\t\tNumber " << num << " was pushed in stack" << endl;
            st.push(num);
            st.display();
        }
        else
        {
            int val1 = st.pop();
            cout << "\n\t\t\t\t\t\t\t\t\tNumber " << val1 << " was removed from stack" << endl;
            st.display();

            int val2 = st.pop();
            cout << "\nNumber " << val2 << " was removed from stack" << endl;
            st.display();

            switch (expr[i])
            {
            case '+':
                st.push(val1 + val2);
                cout << "\n\t\t\t\t\t\t\t\t\tResult " << val2 + val1 << " was pushed in stack" << endl;
                st.display();
                break;

            case '-':
                st.push(val2 - val1);
                cout << "\n\t\t\t\t\t\t\t\t\tResult " << val2 - val1 << " was pushed in stack" << endl;
                st.display();
                break;

            case '/':
                st.push(val1 / val2);
                cout << "\n\t\t\t\t\t\t\t\t\tResult " << val2 / val1 << " was pushed in stack" << endl;
                st.display();
                break;

            case '*':
                st.push(val1 * val2);
                cout << "\n\t\t\t\t\t\t\t\t\tResult " << val2 * val1 << " was pushed in stack" << endl;
                st.display();
                break;
            }
        }
    }
    return st.Top();
}

int main()
{
    cout << "\n\t\t\t\t\t\t\t\t\tEnter your postfix expression: ";
    cout << "\n\t\t\t\t\t\t\t\t\t";
    string expression;
    getline(cin, expression);
    int res = postFixEvaluation(expression);
    cout << "\n\t\t\t\t\t\t\t\t\tFinal evaluated answer: " << res << endl;

    return 0;
}