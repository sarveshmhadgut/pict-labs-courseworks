#include <iostream>
#include <iomanip>
#include <string>
#include <typeinfo>
using namespace std;
void message(const string &);
class hashNode
{
private:
    int key;
    long value;
    friend class HashTable;

public:
    hashNode()
    {
        key = -1;
        value = 0;
    }

    hashNode(int key, long value)
    {
        this->key = key;
        this->value = value;
    }

    bool operator==(hashNode obj1)
    {
        return (obj1.value == this->value);
    }
};

class HashTable
{
private:
    int size;
    hashNode *hashArray;
    hashNode *emptyNode = new hashNode();

public:
    HashTable()
    {
        cout << endl
             << setw(115) << setfill(' ') << "Enter the size of Hash Table-> ";
        cin >> size;
        hashArray = new hashNode[size];
        for (int i = 0; i < size; i++)
        {
            hashArray[i] = hashNode(i, 0);
        }
    }

    bool insert()
    {
        if (isFull())
        {
            message("Telephone Catalogue is full!");
            return false;
        }

        long insertVal;
        cout << endl
             << setw(115) << setfill(' ') << "Enter the telephone number-> ";
        cin >> insertVal;

        int hashIndex = insertVal % size;
        while (true)
        {
            if (boolSearch(insertVal))
            {
                message(to_string(insertVal) + " was found in Telephone Catalogue.");
                char addNew = 'n';
                cout << endl
                     << setw(115) << setfill(' ') << "Enter 'a' to add another number instead.";
                cin >> addNew;
                if (addNew == 'a')
                {
                    return true;
                }
                return false;
            }
            else if (hashArray[hashIndex] == *emptyNode)
            {
                hashArray[hashIndex] = hashNode(hashIndex, insertVal);
                message(to_string(insertVal) + " was added to the Telephone Catalogue at index " + to_string(hashIndex));
                return false;
            }
            hashIndex = (hashIndex + 1) % size;
        }
    }

    bool insertRep()
    {
        if (isFull())
        {
            message("Telephone Catalogue is full!");
            return false;
        }

        long insertVal;
        cout << endl
             << setw(115) << setfill(' ') << "Enter the telephone number-> ";
        cin >> insertVal;

        int originalIndex = insertVal % size;
        hashNode *insertNode = new hashNode(insertVal % size, insertVal);
        int hashIndex = originalIndex;

        if (boolSearch(insertVal))
        {
            message(to_string(insertVal) + " was found in Telephone Catalogue.");
            char addNew = 'n';
            cout << endl
                 << setw(115) << setfill(' ') << "Enter 'a' to add another number instead.";
            cin >> addNew;
            if (addNew == 'a')
            {
                return true;
            }
            return false;
        }

        while (true)
        {

            if (hashArray[hashIndex] == *emptyNode)
            {
                hashArray[hashIndex] = *insertNode;
                message(to_string(insertNode->value) + " was added to the Telephone Catalogue at index " + to_string(insertNode->key));
                return false;
            }

            else if (hashIndex == originalIndex)
            {
                cout << "test" << endl;
                insertNode->value = hashArray[hashIndex].value;
                insertNode->key = hashArray[hashIndex].key;

                hashArray[hashIndex].value = insertVal;
                hashArray[hashIndex].key = insertVal % size;

                message(to_string(insertNode->value) + " node was swapped with node " + to_string(hashArray[hashIndex].value));
            }

            hashIndex = (hashIndex + 1) % size;
        }
    }

    void multiAdd()
    {
        if (isFull())
        {
            message("Telephone Catalogue is full!");
            return;
        }

        int count;
        cout << endl
             << setw(115) << setfill(' ') << "Enter the count of telephone number to add-> ";
        cin >> count;

        while (count > 0 && !isFull())
        {
            if (insert())
            {
                continue;
            }

            count--;
        }
    }

    void multiAddRep()
    {
        if (isFull())
        {
            message("Telephone Catalogue is full!");
            return;
        }

        int count;
        cout << endl
             << setw(115) << setfill(' ') << "Enter the count of telephone number to add-> ";
        cin >> count;

        while (count > 0 && !isFull())
        {
            if (insertRep())
            {
                continue;
            }

            count--;
        }
    }

    bool boolSearch(long searchKey)
    {
        int searchIndex = searchKey % size;
        hashNode *travel = hashArray;
        for (int i = 0; i < size; i++)
        {
            if (travel->value == searchKey)
            {
                return true;
            }
            else if (travel == emptyNode)
            {
                break;
            }
            travel++;
        }
        return false;
    }

    int keySearch(long searchKey)
    {
        int searchIndex = searchKey % size;
        hashNode *travel = hashArray;
        for (int i = 0; i < size; i++)
        {
            if (travel->value == searchKey)
            {
                return travel->key;
            }
            else if (travel == emptyNode)
            {
                break;
            }
            travel++;
        }
        return -1;
    }

    void remove(long removeKey)
    {
        int deleteIndex = keySearch(removeKey);
        if (deleteIndex == -1)
        {
            message(to_string(removeKey) + " was not found in the Telephone Catalogue");
            return;
        }

        hashArray[deleteIndex].value = 0;
        message(to_string(removeKey) + " was removed from the index " + to_string(deleteIndex));
    }

    bool isFull()
    {
        for (int i = 0; i < size; i++)
        {
            if (hashArray[i] == *emptyNode)
            {
                return false;
            }
        }
        return true;
    }

    void display();
};
void menu() //* displays methods menu
{
    cout << setw(80) << "_" << setfill('_') << setw(57) << "_" << setfill(' ') << endl
         << setw(103) << "|\t Operation\t\t\tSymbol\t\t|" << endl
         << setw(80) << "|" << setfill('_') << setw(57) << "|" << setfill(' ') << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Display  \t\t\t  d \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Add One  \t\t\t  o \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(112) << "|\t Add One (Replacement)\t\t  e \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Add Many \t\t\t  m \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(113) << "|\t Add Many (Replacement)\t\t  y \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Search   \t\t\t  s \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Remove   \t\t\t  r \t\t|" << endl
         << setw(80) << "|" << setfill(' ') << setw(57) << "|" << endl
         << setw(101) << "|\t Exit     \t\t\t  x \t\t|" << endl
         << setw(80) << "|" << setfill('_') << setw(57) << "|" << setfill(' ') << endl
         << endl;
}
void message(const string &msg)
{
    cout << setw(80) << "_" << setw(msg.length() + 10) << setfill('_') << " " << setfill(' ') << endl
         << setw(80) << "|" << setw(msg.length() + 9) << setfill(' ') << "|" << endl
         << setw(84) << "|    " << msg << "    |" << endl
         << setw(80) << "|" << setw(msg.length() + 9) << setfill('_') << "|" << setfill(' ') << endl
         << endl;
    ;
}
void HashTable::display()
{
    cout << endl
         << setw(98) << setfill(' ')
         << "--Telephone Catalogue--" << endl
         << setw(80) << "_" << setw(22) << setfill('_') << " " << setfill(' ') << endl;
    for (int i = 0; i < size; i++)
    {
        string data = to_string(hashArray[i].key) + "  :  " + to_string(hashArray[i].value);
        if (hashArray[i].value == 0)
        {
            data = to_string(hashArray[i].key) + "  :       -    ";
        }

        cout << setw(80) << "|" << setw(data.length() + 5) << setfill(' ') << "|" << endl
             << setw(82) << "|  " << data << "  |" << endl
             << setw(80) << "|" << setw(data.length() + 5) << setfill('_') << "|" << setfill(' ') << endl;
    }
}

int main()
{
    HashTable user_hash;
    bool flag = true;
    while (flag)
    {
        menu();
        char option;
        cout << setw(115) << "Enter the symbol of the operation-> ";
        cin >> option;
        switch (option)
        {
        case 'd':
        {
            user_hash.display();
            break;
        }

        case 'o':
        {
            user_hash.insert();
            break;
        }

        case 'e':
        {
            user_hash.insertRep();
            break;
        }

        case 'm':
        {
            user_hash.multiAdd();
            break;
        }

        case 'y':
        {
            user_hash.multiAddRep();
            break;
        }
        case 's':
        {
            long searchKey;
            cout << setw(115) << "Enter the Telephone.no to search in database-> ";
            cin >> searchKey;
            int searchIndex = user_hash.keySearch(searchKey);
            if (searchIndex == -1)
            {
                message(to_string(searchKey) + " was not found in Telephone Catalogue.");
                break;
            }

            message(to_string(searchKey) + " was found in Telephone Catalogue at index " + to_string(searchIndex));
            break;
        }

        case 'r':
        {
            long removeKey;
            cout << setw(115) << "Enter the Telephone.no to remove in Telephone Catalogue-> ";
            cin >> removeKey;
            user_hash.remove(removeKey);
            break;
        }

        case 'x':
        {
            flag = false;
            message("Exit operation executed successfully!");
            break;
        }

        default:
            message("Invalid operation!");
            break;
        }
    }
    return 0;
}