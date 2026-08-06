#include <iostream>
#define array_size 100
using namespace std;

class Queue
{
private:
    int queue_size;
    int queue_array[array_size];
    int front, end;

public:
    Queue()
    {
        cout << "\n\t\t\t\t\t\t\tEnter the size of the queue-> ";
        cin >> this->queue_size;

        front = -1;
        end = -1;
    }

    bool enqueue(int stop)
    {
        for (int i = 0; i < stop; i++)
        {
            if (end < queue_size - 1)
            {
                bool flag = true;
                int jobID;
                int *ptr = new int;

                cout << "\t\t\t\t\t\t\tEnter the job ID: ";
                cin >> jobID;

                for (int i = front; i < end; i++)
                {
                    if (queue_array[i] == jobID)
                    {
                        cout << " JobID already entered!, Re-enter jobID below." << endl;
                        flag = false;
                        i--;
                        break;
                    }
                }

                if (flag)
                {
                    end++;
                    queue_array[end] = jobID;
                    ptr = NULL;
                }

                return true;
            }

            else
            {
                cout << "\n\t\t\t\t\t\t\tQueue has reached it's limit!" << endl;
                return false;
            }
        }
    }

    bool dequeue()
    {
        if (front < end - 1)
        {
            front++;
            cout << "\n\t\t\t\t\t\t\tJob ID-" << queue_array[front] << " has be dequeued!" << endl;
            return true;
        }

        else
        {
            cout << "\n\t\t\t\t\t\t\tQueue is empty!" << endl;
            return false;
        }
    }

    void status()
    {
        if (end == front)
        {
            cout << "\n\t\t\t\t\t\t\tQueue is Empty!, Queue size : " << queue_size << endl;
        }

        else if (end == queue_size - 1)
        {
            cout << "\n\t\t\t\t\t\t\tQueue has reached it's limit!" << endl;
        }

        else
        {
            cout << "\n\t\t\t\t\t\t\tQueue can hold " << queue_size - end - 1 << "more jobs." << endl;
        }
    }

    void display()
    {
        cout << "\n\t\t\t\t\t\t\t\t\t_________\n\t\t\t\t\t\t\t\t\t|       |\n\t\t\t\t\t\t\t\t\t| FRONT |\n\t\t\t\t\t\t\t\t\t|       |";
        for (int i = (front + 1); i <= end; i++)
        {
            if (i == end)
            {
                cout << "\n\t\t\t\t\t\t\t\t\t| " << queue_array[i] << " |\n\t\t\t\t\t\t\t\t\t|   ^   |\n\t\t\t\t\t\t\t\t\t|   :   |\n\t\t\t\t\t\t\t\t\t|  END  |";
                continue;
            }

            cout << "\n\t\t\t\t\t\t\t\t\t| " << queue_array[i] << " |\n\t\t\t\t\t\t\t\t\t|       |\n\t\t\t\t\t\t\t\t\t|   ^   |\n\t\t\t\t\t\t\t\t\t|   :   |";
        }
        cout << "\n\t\t\t\t\t\t\t\t\t|_______|" << endl;
    }
};

int main()
{
    Queue job_queue;
    bool flag = true;
    while (flag)
    {
        char option;
        cout << "\n\t\t\t\t\t\t\t_____________________________________________" << endl;
        cout << "\t\t\t\t\t\t\t|\t    OPERATION\t\tSYMBOL      |\n\t\t\t\t\t\t\t|___________________________________________|\n\t\t\t\t\t\t\t|\t  Display Queue\t\t  'd'       |\n\n\t\t\t\t\t\t\t|\t  Display Status\t  's'       |\n\n\t\t\t\t\t\t\t|\t    Add Job\t\t  '+'       |\n\n\t\t\t\t\t\t\t|\t   Delete Job\t\t  '-'       |\n\n\t\t\t\t\t\t\t|\t      Exit\t\t  'e'       |" << endl;
        cout << "\t\t\t\t\t\t\t|___________________________________________|" << endl;
        cout << "\n\t\t\t\t\t\t\tEnter the symbol of operation-> ";

        cin >> option;
        switch (option)
        {
        case 'd':
        {
            job_queue.display();
            break;
        }

        case 's':
        {
            job_queue.status();
            break;
        }

        case '+':
        {
            bool flag = true;
            int i = 0, stop = 0;

            cout << "\n\t\t\t\t\t\t\tEnter the no of jobs to be queued-> ";
            cin >> stop;
            {
                while (flag)
                {
                    flag = job_queue.enqueue(stop);
                }
            }
            break;
        }
        case '-':
        {
            bool flag = true;
            int i = 0, stop = 0;

            cout << "\n\t\t\t\t\t\t\tEnter the no of jobs to be dequeued-> ";
            cin >> stop;
            {
                while (i < stop && flag)
                {
                    flag = job_queue.dequeue();
                    i++;
                }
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
            cout << "\n\t\t\t\t\t\t\tEnter valid input!" << endl;
            break;
        }
    }
    return 0;
}