#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
void message(const string &msg);

class DictionaryNode
{
private:
    int key;
    string value;
    DictionaryNode *next;
    friend class Dictionary;

public:
    DictionaryNode()
    {
        key = -1;
        value = "NILL";
        next = NULL;
    }

    DictionaryNode(int key, string value)
    {
        this->key = key;
        this->value = value;
        next = NULL;
    }
};

class Dictionary
{
    int size;
    DictionaryNode *dictArray;

public:
    Dictionary()
    {
        cout << endl
             << setw(115) << setfill(' ') << "Enter the size of Dictionary-> ";
        cin >> size;
        dictArray = new DictionaryNode[size];
        for (int i = 0; i < size; i++)
        {
            dictArray[i] = DictionaryNode();
        }
    }

    bool insert()
    {
        int insertKey;
        cout << endl
             << setw(115) << setfill(' ') << "Enter your key-> ";
        cin >> insertKey;

        string insertValue;
        cout << endl
             << setw(115) << setfill(' ') << "Enter your value-> ";
        cin >> insertValue;

        if (search(insertValue))
        {
            message(insertValue + " node is already existing in Dictionary!");

            char addNew = 'n';
            cout << endl
                 << setw(115) << setfill(' ') << "Enter 'a' to add another node instead.";
            cin >> addNew;

            if (addNew == 'a')
            {
                return true;
            }
            return false;
        }

        else
        {
            int hashIndex = insertKey % size;
            DictionaryNode *insertNode = new DictionaryNode(insertKey, insertValue);
            DictionaryNode *current = &dictArray[hashIndex];
            while (current->next)
            {
                current = current->next;
            }
            current->next = insertNode;
            message("Node '" + insertValue + "' was inserted at index " + to_string(hashIndex));
            current = NULL;
            return false;
        }
    }

    void insertMulti()
    {
        int count;
        cout << endl
             << setw(115) << setfill(' ') << "Enter the count of nodes to add-> ";
        cin >> count;
        cout << endl;
        while (count > 0)
        {
            if (insert())
            {
                continue;
            }
            count--;
        }
    }
    bool search(string searchValue)
    {
        for (int i = 0; i < size; i++)
        {
            DictionaryNode *travel = &dictArray[i];
            while (travel)
            {
                if (travel->value == searchValue)
                {
                    message(searchValue + " was found associated with key " + to_string(travel->key));
                    return true;
                }
                travel = travel->next;
            }
            travel = NULL;
        }
        return false;
    }

    void remove()
    {
        string deleteValue;
        cout << endl
             << setw(115) << setfill(' ') << "Enter your delete value-> ";
        cin >> deleteValue;

        for (int i = 0; i < size; i++)
        {
            DictionaryNode *previous = &dictArray[i];
            DictionaryNode *travel = previous->next;
            while (travel)
            {
                if (travel->value == deleteValue)
                {
                    message(deleteValue + " associated with " + to_string(travel->key) + "was found removed from dictionary ");
                    DictionaryNode *temp = travel;
                    previous->next = travel->next;
                    travel = NULL;
                    previous = NULL;
                    return;
                }
                previous = travel;
                travel = travel->next;
            }
            previous = NULL;
            travel = NULL;
        }
    }

    void display()
    {
        cout << endl
             << setw(90) << "_" << setw(6) << setfill('_') << "_" << setfill(' ') << endl;
        for (int i = 0; i < size; i++)
        {

            cout << setw(90) << "|" << setw(6) << setfill(' ') << "|" << setfill(' ') << endl;
            cout << setw(90) << "|" << setw(3) << i << "  |";
            DictionaryNode *current = dictArray[i].next;
            if (current)
            {
                while (current)
                {
                    cout << "  <-- " << current->key << " : " << current->value;
                    current = current->next;
                }
                cout << "  <-- END";
            }
            cout << endl;
        }
        cout << setw(90) << "|" << setw(6) << setfill('_') << "|" << setfill(' ') << endl;
    }
};

void message(const string &msg)
{
    cout << setw(80) << "_" << setw(msg.length() + 10) << setfill('_') << " " << setfill(' ') << endl
         << setw(80) << "|" << setw(msg.length() + 9) << setfill(' ') << "|" << endl
         << setw(84) << "|    " << msg << "    |" << endl
         << setw(80) << "|" << setw(msg.length() + 9) << setfill('_') << "|" << setfill(' ') << endl
         << endl;
    ;
}
void menu()
{
    cout << endl
         << setw(80) << "_" << setfill('_') << setw(57) << "_" << setfill(' ') << endl
         << setw(103) << "|\t Operation\t\t\tSymbol\t\t|" << endl
         << setw(80) << "|" << setfill('_') << setw(57) << "|" << setfill(' ') << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Display  \t\t\t  d \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Add One  \t\t\t  o \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Add Many \t\t\t  m \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Search   \t\t\t  s \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Remove   \t\t\t  r \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Exit     \t\t\t  x \t\t|" << endl
         << setw(80) << "|" << setfill('_') << setw(57) << "|" << setfill(' ') << endl
         << endl;
}
int main()
{
    Dictionary user_dictionary;
    bool flag = true;
    while (flag)
    {
        menu();
        char option;
        cout << setw(115) << "Enter the operation symbol-> ";
        cin >> option;

        switch (tolower(option))
        {
        case 'd':
        {
            user_dictionary.display();
            break;
        }

        case 'o':
        {
            user_dictionary.insert();
            break;
        }

        case 'm':
        {
            user_dictionary.insertMulti();
            break;
        }

        case 's':
        {
            string searchValue;
            cout << endl
                 << setw(115) << setfill(' ') << "Enter your search value-> ";
            cin >> searchValue;
            user_dictionary.search(searchValue);
            break;
        }

        case 'r':
        {
            user_dictionary.remove();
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
            message("Invalid operation!");
            break;
        }
        }
    }

    return 0;
}