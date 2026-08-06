#include <iostream>
#include <cctype>
#include <cstdlib>
#include <ctime>
using namespace std;

class Node
{
    char status;
    Node *next;
    Node *previous;
    friend class LinkedList;

public:
    Node()
    {
        this->status = 'A';
        this->next = NULL;
        this->next = NULL;
    }
    Node(char status)
    {
        this->status = status;
        this->next = NULL;
        this->next = NULL;
    }
};

class LinkedList
{
    Node *start;

public:
    LinkedList()
    {
        start = NULL;
    }

    void insertionOperation(char status)
    {
        Node *current = new Node(status);
        if (start == NULL)
        {

            start = current;
            current->next = current->previous = current;
        }

        else
        {
            Node *end = start->previous;
            end->next = current;
            current->previous = end;
            current->next = start;
            start->previous = current;
            start = current;
        }
    }
    void randomBook(int seats)
    {
        for (int i = 0; i < seats; i++)
        {
            Node *current = start;
            int num = 1;

            num = rand() % 8 + 1;
            for (int j = 0; j < num; j++)
            {
                current = current->next;
            }

            if (current->status == 'A')
            {
                current->status = '-';
            }

            else
            {
                i--;
            }
            current = NULL;
        }
    }
    void displaySeats()
    {
        Node *p = start;
        while (p->next != start)
        {
            std::cout << p->status << "\t";
            p = p->next;
        }
        cout << p->status << "\t|\n\n";
    }

    void seatStatus()
    {
        int avail = 0, booked = 0;
        Node *current = start;
        for (int i = 0; i < 10; i++)
        {
            if (current->status == 'A')
            {
                avail++;
            }

            else
            {
                booked++;
            }
            current = current->next;
        }

        cout << "No.of booked seats:" << booked << "\nNo.of available seats:" << avail << endl;
    }

    void bookSeats(int seats)
    {
        int counter = seats;
        Node *current1 = start;
        do
        {
            Node *current2 = current1;

            for (int i = 0; i < seats; i++)
            {
                if (current2->status == '-')
                {
                    break;
                }

                current2 = current2->next;
                counter--;
            }

            if (counter == 0)
            {
                for (int i = 0; i < seats; i++)
                {
                    current1->status = '-';
                    current1 = current1->next;
                }
                cout << seats << " seat(s) booked successfully!" << endl;
                cout << "Updated row:" << endl;
                displaySeats();
                break;
            }

            current1 = current1->next;
            counter = seats;
        } while (current1 != start);

        if (counter != 0)
        {
            cout << "\nNo consecutive seats found!" << endl;
        }
    }

    void cancelSeat(int seat)
    {
        Node *current = start;
        int i = 1;
        while (i <= seat)
        {
            current = current->next;
            i++;
        }

        if (current->status == '-')
        {
            current->status = 'A';
        }
    }
};

int main()
{
    LinkedList start_array[10];
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            start_array[i].insertionOperation('A');
        }
    }

    srand(time(0));
    for (int i = 0; i < 10; i++)
    {
        int num = 0;
        num = rand() % 9;

        start_array[i].randomBook(num);
    }

    bool flag = true;
    while (flag)
    {
        char option;
        cout << "\n\t\t\t\t\t\t\t\t_____________________________________________" << endl;
        cout << "\t\t\t\t\t\t\t\t|\t  OPERATION\t\tSYMBOL      |\n\t\t\t\t\t\t\t\t|___________________________________________|\n\t\t\t\t\t\t\t\t|\t   Display\t\t  'd'       |\n\n\t\t\t\t\t\t\t\t|\t Book Seats\t\t  'b'       |\n\n\t\t\t\t\t\t\t\t|\tCancel Seats\t\t  'c'       |\n\n\t\t\t\t\t\t\t\t|\t    Exit\t\t  'e'       |" << endl;
        cout << "\t\t\t\t\t\t\t\t|___________________________________________|" << endl;
        cout << "\n\t\t\t\t\t\t\t\t\tEnter the symbol of operation-> ";
        cin >> option;

        switch (tolower(option))
        {
        case 'd':
        {
            char row1 = 'A';
            cout << "\n\t\t\t\t_________________________________________________________________________________________________";
            cout << "\n\t\t\t\t|\t                                    Screen this way!\t\t\t\t\t|";
            cout << "\n\t\t\t\t:\t                                    \\______________/\t\t\t\t\t:\n\n";
            for (int j = 0; j < 10; j++)
            {
                cout << "\t\t\t\t|\t" << row1 << "->     ";
                start_array[j].displaySeats();
                row1++;
            }

            for (int i = -1; i < 10; i++)
            {
                if (i == -1)
                {
                    cout << " \t\t\t\t:\t\t";
                }
                else
                {
                    cout << "^\t";
                }
            }
            cout << ":\n";
            for (int i = -1; i < 10; i++)
            {
                if (i == -1)
                {
                    cout << " \t\t\t\t|\t\t";
                }
                else
                {
                    cout << i << "\t";
                }
            }
            cout << "|";
            cout << "\n\t\t\t\t_________________________________________________________________________________________________";
            break;
        }

        case 'b':
        {
            cout << "\nEnter the row character:";
            char inp1;
            cin >> inp1;
            int rowB = toupper(inp1) - 65;
            if (int(rowB) <= 10)
            {
                start_array[rowB].displaySeats();
                start_array[rowB].seatStatus();

                cout << "Enter the no.of seats to book:";
                int seats;
                cin >> seats;
                start_array[rowB].bookSeats(seats);
                start_array[rowB].displaySeats();
            }

            else
            {
                cout << "\nNo.of seats cannot exceed no of total seats in a row!" << endl;
            }

            break;
        }

        case 'c':
        {
            cout << "\nEnter the row character: ";
            char inp2;
            cin >> inp2;
            int rowC = toupper(inp2) - 65;
            start_array[rowC].displaySeats();
            start_array[rowC].seatStatus();

            cout << "Enter the seat index: ";
            int seat2;
            cin >> seat2;
            start_array[rowC].cancelSeat(seat2);
            start_array[rowC].displaySeats();
            break;
        }

        case 'e':
        {
            cout << "\nExit operation executed successfully!" << endl;
            flag = false;
            break;
        }

        default:
        {
            cout << "\nEnter valid input!" << endl;
            break;
        }
        }
    }

    return 0;
}
