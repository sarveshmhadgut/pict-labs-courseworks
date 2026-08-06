#include <iostream>
using namespace std;
#define SIZE 100
class Deque
{

    int front;
    int rear;
    int *arr;
    int size;

public:
    Deque(int size)
    {
        front = -1;
        rear = 0;
        arr = new int[SIZE];
        this->size = size;
    }
    bool isFull()
    {
        return ((front == 0 && rear == size - 1));
    }
    bool isEmpty()
    {
        return (front == -1);
    }

    void insertfront(int key)
    {
        if (isFull())
        {
            cout << "Overflow\n\n";
            return;
        }
        if (front == -1)
        {
            front = 0;
            rear = 0;
        }

        else if (front == 0)
        {
            front = size - 1;
        }
        else
        {
            front = front - 1;
        }

        arr[front] = key;
    }

    void insertrear(int key)
    {
        if (isFull())
        {
            cout << "\nOverflow!!" << endl;
            return;
        }

        if (front == -1)
        {
            front = 0;
            rear = 0;
        }
        else if (rear == size - 1)
        {
            rear = 0;
        }
        else
        {
            rear = rear + 1;
        }

        arr[rear] = key;
    }

    void deletefront()
    {
        if (isEmpty())
        {
            cout << "\nQueue Underflow" << endl;
            return;
        }
        if (front == rear)
        {
            front = -1;
            rear = -1;
        }
        else if (front == size - 1)
        {
            front = 0;
        }
        else
        {
            front = front + 1;
        }
    }

    void deleterear()
    {
        if (isEmpty())
        {
            cout << "\nQueue Underflow!!" << endl;
            return;
        }

        if (front == rear)
        {
            front = -1;
            rear = -1;
        }
        else if (rear == 0)
        {
            rear = size - 1;
        }
        else
        {
            rear = rear - 1;
        }
    }

    int getFront()
    {
        if (isEmpty())
        {
            cout << "\nQueue Underflow" << endl;
            return -1;
        }
        return arr[front];
    }

    int getRear()
    {
        if (isEmpty() || rear < 0)
        {
            cout << "\nQueue is Empty!!" << endl;
            return -1;
        }
        cout << "Rear: " << rear;
        return arr[rear];
    }

    void display()
    {
        cout << "\nFront: " << front << " Rear: " << rear << endl;
        if (isEmpty())
        {
            cout << "\nQueue is Empty!!" << endl;
            return;
        }
        for (int i = 0; i < size; i++)
        {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};

int main()
{

    Deque dq(5);

    int flag = true;
    int choice;
    int temp;

    while (flag)
    {
        cout << "\n\n #### Dequeue ####\n1. Insert Rear\n2. Insert Front\n3. Delete Front\n4. Delete rear\n5. Display\n\nEnter Your choice: ";

        cin >> choice;

        switch (choice)
        {

        case 1:
            cout << "Enter Data: ";
            cin >> temp;
            dq.insertrear(temp);
            break;
        case 2:
            cout << "Enter Data: ";
            cin >> temp;
            dq.insertfront(temp);
            break;
        case 3:
            cout << dq.getFront() << endl;
            cout << "Remove Front";
            dq.deletefront();
            break;
        case 4:
            cout << dq.getRear() << endl;
            cout << "Delete Rear" << endl;
            dq.deleterear();
            break;
        case 5:
            cout << "Queue: " << endl;
            dq.display();
            break;
        case 6:
            flag = false;
            break;
        default:
            cout << "Wrong Choice" << endl;
            break;
        }
    }

    return 0;
}