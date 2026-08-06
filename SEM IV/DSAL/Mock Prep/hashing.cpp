#include <iostream>
using namespace std;

class dictionary
{
    int key;
    string value;
    dictionary *next;
    friend class openHashing;

public:
    dictionary()
    {
        key = -1;
        value = "NA";
        next = NULL;
    }

    dictionary(int key, string value)
    {
        this->key = key;
        this->value = value;
        next = NULL;
    }

    void display()
    {
        cout << "-->  " << this->key << " : " << this->value;
    }

    int getKey()
    {
        return this->key;
    }

    string getValue()
    {
        return this->value;
    }
};

class openHashing
{
    dictionary *hashTable[10];

public:
    openHashing()
    {
        for (int i = 0; i < 10; i++)
        {
            hashTable[i] = new dictionary;
        }
    }
    void insert(int key, string value)
    {
        int hashInd = hashIndex(key);
        dictionary *current = hashTable[hashInd]->next;

        while (current)
        {
            if (current->key == key)
            {
                cout << endl
                     << "Key " << key << " is already existent in Hash Table" << endl;
                return;
            }
            current = current->next;
        }

        dictionary *addNode = new dictionary(key, value);
        current = hashTable[hashInd];

        while (current->next)
        {
            current = current->next;
        }

        current->next = addNode;
    }

    void searchByKey(int searchKey)
    {
        int searchIndex = hashIndex(searchKey);
        dictionary *current = hashTable[searchIndex]->next;

        while (current)
        {
            if (current->key == searchKey)
            {
                cout << endl
                     << "Key " << searchKey << " was found at Hash Index : " << searchIndex << endl;
                return;
            }
            current = current->next;
        }

        cout << endl
             << "Key " << searchKey << " was not found in Hash Table." << endl;
    }

    void searchByValue(string searchValue)
    {
        for (int i = 1; i < 10; i++)
        {
            dictionary *current = hashTable[i];

            while (current)
            {
                if (current->value == searchValue)
                {
                    cout << endl
                         << "Value " << searchValue << " was found with key : " << current->key << " at Hash Index : " << i << endl;
                    return;
                }
                current = current->next;
            }
        }

        cout << endl
             << "Value " << searchValue << " was not found in Hash Table." << endl;
    }

    void deleteNode(int searchKey)
    {
        int searchIndex = hashIndex(searchKey);
        dictionary *current = hashTable[searchIndex];
        dictionary *previous = NULL;

        while (current)
        {
            if (current->key == searchKey)
            {
                previous->next = current->next;
                current->next = NULL;
                current = NULL;
                cout << endl
                     << "Key " << searchKey << " was deleted from Hash Table." << endl;
                return;
            }

            previous = current;
            current = current->next;
        }

        cout << endl
             << "Key " << searchKey << " was not found in Hash Table." << endl;
    }

    void display()
    {
        cout << "\n\t  Index\t\tNodes";
        for (int i = 0; i < 10; i++)
        {
            cout << endl
                 << "\t|\t|" << endl
                 << "\t|   " << i << "\t|";
            dictionary *current = hashTable[i]->next;

            if (!current)
            {
                continue;
            }

            while (current)
            {
                current->display();
                current = current->next;
            }
        }
        cout << endl;
    }

    int hashIndex(int key)
    {
        return (key * 3 + 5) % 10;
    }
};

class TelephoneCatalogue
{
    long hashTable[10];

public:
    TelephoneCatalogue()
    {
        for (int i = 0; i < 10; i++)
        {
            hashTable[i] = -1;
        }
    }

    void insert(long phoneNo)
    {
        if (!full())
        {
            int hashInd = hashIndex(phoneNo);
            while (true)
            {
                if (hashTable[hashInd] == -1)
                {
                    hashTable[hashInd] = phoneNo;
                    cout << endl
                         << "Phone no '" << phoneNo << "' was inserted at index : " << hashInd << endl;
                    return;
                }

                else
                    hashInd = (hashInd + 1) % 10;
            }
        }

        else
            cout << endl
                 << "Telephone Catalogue is full!" << endl;
    }

    void insertReplacement(long phoneNo)
    {

        if (!full())
        {
            int hashInd = hashIndex(phoneNo);
            while (true)
            {
                if (hashTable[hashInd] == -1)
                {
                    hashTable[hashInd] = phoneNo;
                    cout << endl
                         << "Phone no '" << phoneNo << "' was inserted at index : " << hashInd << endl;
                    return;
                }

                else if (hashIndex(hashTable[hashInd]) == hashInd)
                {
                    hashInd = (hashInd + 1) % 10;
                    insert(phoneNo);
                    return;
                }

                else
                {
                    swap(hashTable[hashInd], phoneNo);
                    insert(phoneNo);
                    return;
                }
            }
        }
    }

    void search(long searchKey)
    {
        int hashInd = hashIndex(searchKey);
        while (hashTable[hashInd] != -1)
        {
            if (hashTable[hashInd] == searchKey)
            {
                cout << endl
                     << "Key '" << searchKey << "' was found in Telephone Catalogue at index : " << hashInd << endl;
                return;
            }

            hashInd = (hashInd + 1) % 10;
        }

        cout << endl
             << "Key '" << searchKey << "' was not found in Telephone Catalogue" << endl;
    }

    int hashIndex(long key)
    {
        return (key * 3 + 5) % 10;
    }

    bool full()
    {
        for (int i = 0; i < 10; i++)
        {
            if (hashTable[i] == -1)
            {
                return false;
            }
        }
        return true;
    }

    void display()
    {
        cout << endl
             << "\t|  Index\tValue\t|";
        for (int i = 0; i < 10; i++)
        {
            if (hashTable[i] == -1)
            {
                cout << endl
                     << "\t|\t\t\t|\n"
                     << "\t|    " << i << "\t\t -\t|";
                continue;
            }

            cout << endl
                 << "\t|\t\t\t|\n"
                 << "\t|    " << i << "\t\t " << hashTable[i] << "\t|";
        }
        cout << endl;
    }

    void cleanCatalogue()
    {
        for (int i = 0; i < 10; i++)
        {
            hashTable[i] = -1;
        }
    }
};

int main()
{
    // openHashing obj1;
    // obj1.insert(30, "ratge");
    // obj1.insert(30, "omegalul");
    // obj1.insert(10, "badge");
    // obj1.insert(5, "monkaw");
    // obj1.insert(1, "pepega");
    // obj1.insert(3, "xqcL");
    // obj1.insert(1, "NA");
    // obj1.insert(20, "okey");

    // obj1.display();

    // obj1.searchByKey(5);
    // obj1.searchByKey(10);

    // obj1.searchByValue("omegalul");
    // obj1.searchByValue("lul");

    // obj1.deleteNode(30);
    // obj1.display();

    TelephoneCatalogue obj2;
    obj2.insert(15);
    obj2.insert(16);
    obj2.insert(25);
    obj2.insert(17);
    obj2.insert(10);
    obj2.insert(35);

    obj2.display();
    obj2.search(35);
    obj2.search(48);

    obj2.cleanCatalogue();
    obj2.display();
    obj2.insertReplacement(15);
    obj2.insertReplacement(25);
    obj2.insertReplacement(16);
    obj2.insertReplacement(17);
    obj2.insertReplacement(10);
    obj2.insertReplacement(35);

    obj2.display();
    obj2.search(35);
    obj2.search(48);
    return 0;
}