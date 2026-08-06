#include <iostream>
#include <fstream>
using namespace std;

class Student
{
    int rollNo;
    string name;
    char division;
    string address;
    friend class SeqFileHandling;
    friend class DirectFileAccess;

public:
    Student()
    {
        rollNo = 0;
        name = "NA";
        division = '-';
        address = "NA";
    }

    Student(string name, int rollNo, char division, string address)
    {
        this->rollNo = rollNo;
        this->name = name;
        this->division = division;
        this->address = address;
    }

    void getData()
    {
        cout << endl
             << "Enter name of the student->";
        cin >> this->name;

        cout << "Enter Roll no of " << this->name << "-> ";
        cin >> this->rollNo;

        cout << "Enter Division of " << this->name << "-> ";
        cin >> this->division;

        cout << "Enter Address of " << this->name << "-> ";
        cin >> this->address;
    }

    void display()
    {
        cout << endl
             << "\tRoll No\tName\tDivision\tAddress" << endl
             << "\t" << this->rollNo << "\t" << this->name << "\t" << this->division << "\t\t" << this->address << endl;
    }

    bool placeholder()
    {
        return (this->name == "NA" && this->division == '-' && this->address == "NA");
    }
};

class SeqFileHandling
{
    fstream writer;
    fstream reader;

public:
    void writeData(Student &studentData)
    {
        if (!studentData.placeholder())
        {
            writer.open("register.dat", ios::out | ios::binary | ios::trunc);
            if (writer)
            {
                writer.write((char *)&studentData, sizeof(studentData));
            }

            else
            {
                cout << endl
                     << "Error while opening file (writing mode)!" << endl;
                return;
            }
            writer.close();
        }

        else
        {
            cout << endl
                 << "Student data is empty!" << endl;
            return;
        }
    }

    void appendData(Student &studentData)
    {
        if (!studentData.placeholder())
        {
            writer.open("register.dat", ios::out | ios::binary | ios::app);
            if (writer)
            {
                writer.write((char *)&studentData, sizeof(studentData));
            }

            else
            {
                cout << endl
                     << "Error while opening file (append mode)!" << endl;
                return;
            }
            writer.close();
        }

        else
        {
            cout << endl
                 << "Student data is empty!" << endl;
            return;
        }
    }

    void readData()
    {
        reader.open("register.dat", ios::in | ios::binary);
        if (reader)
        {
            Student readObj;
            cout << "\nDataBase Entries:" << endl;
            ;
            while (reader.read((char *)&readObj, sizeof(readObj)))
            {
                readObj.display();
            }
            reader.close();
        }

        else
        {
            cout << endl
                 << "Error while opening file (reading)!" << endl;
            return;
        }
    }

    void search(string key)
    {
        reader.open("register.dat", ios::in | ios::binary);
        if (reader)
        {
            Student readObj;
            while (true)
            {
                reader.read((char *)&readObj, sizeof(readObj));
                if (readObj.name == key)
                {
                    cout << endl
                         << "Student's data was found in Database:" << endl;
                    readObj.display();
                    reader.close();
                    return;
                }
            }

            reader.close();
        }

        else
        {
            cout << endl
                 << "Error while opening file (searching)!" << endl;
            return;
        }
    }
};

class DirectFileAccess
{
    fstream reader;
    fstream writer;

public:
    DirectFileAccess()
    {
        writer.open("direct3.dat", ios::out | ios::binary | ios::trunc);
        if (writer)
        {
            Student placeholder;
            for (int i = 0; i < 10; i++)
            {
                writer.write((char *)&placeholder, sizeof(placeholder));
            }
            writer.close();
        }

        else
        {
            cout << endl
                 << "Error while opening file (writing)!" << endl;
            return;
        }
    }

    void writeData(Student &studentData)
    {
        if (!full())
        {
            writer.open("direct3.dat", ios::in | ios::out | ios::binary);
            if (writer)
            {
                Student readObj;
                int size = sizeof(Student);

                int hashInd = hashIndex(studentData.rollNo);
                int offset = (hashIndex(studentData.rollNo) * size);
                while (true)
                {

                    writer.seekg(offset, ios::beg);
                    writer.read((char *)&readObj, size);
                    if (readObj.placeholder())
                    {
                        writer.seekp(offset, ios::beg);
                        writer.write((char *)&studentData, sizeof(studentData));
                        cout << studentData.name << "'s data was written at index : " << offset / size << endl;

                        writer.close();
                        return;
                    }

                    else
                    {
                        offset = (offset + size) % (size * 10);
                    }
                }
                writer.close();
            }

            else
            {
                cout << endl
                     << "Error while opening file!" << endl;
                return;
            }
        }
    }

    void readData()
    {
        reader.open("direct3.dat", ios::in | ios::binary);
        if (reader)
        {
            Student readObj;
            cout << "\nDataBase Entries:" << endl;

            while (reader.read((char *)&readObj, sizeof(readObj)))
            {
                readObj.display();
            }
            reader.close();
        }

        else
        {
            cout << endl
                 << "Error while opening file (reading)!" << endl;
            return;
        }
    }

    void deleteData(string key)
    {
        writer.open("direct3.dat", ios::in | ios::out | ios::binary);
        if (writer)
        {
            cout << "1->" << writer.tellp() << endl;
            Student readObj;
            cout << "test";
            while (writer.read((char *)&readObj, sizeof(Student)))
            {
                if (readObj.name == key)
                {
                    Student placeholder;
                    cout << endl
                         << "Student's data was found in Database:" << endl;
                    readObj.display();

                    writer.seekp(hashIndex((readObj.rollNo)) * sizeof(Student));
                    writer.write((char *)&placeholder, sizeof(Student));

                    writer.close();
                    return;
                }
            }
        }

        else
        {
            cout << "err";
        }
    }
    int hashIndex(int key)
    {
        return (key % 10);
    }

    bool full()
    {
        Student readObj;
        reader.open("direct3.dat", ios::in | ios::binary);
        if (reader)
        {
            reader.seekg(0);
            for (int i = 0; i < 10; i++)
            {
                reader.read((char *)&readObj, sizeof(readObj));
                if (readObj.placeholder())
                {
                    reader.close();
                    return false;
                }
            }
            reader.close();
            return false;
        }

        else
        {
            cout << endl
                 << "Error while opening file (reading)!" << endl;
            return false;
        }
    }
};

int main()
{
    Student obj1("Jimmy", 5, 'A', "Dallas");
    Student obj2("Barry", 6, 'C', "Texas");
    Student obj3("Dennis", 15, 'A', "Florida");
    Student obj4("Victor", 4, 'A', "Florida");
    Student obj5("Jake", 24, 'A', "Florida");

    // SeqFileHandling file;
    // file.writeData(obj1);
    // file.appendData(obj2);
    // file.appendData(obj3);

    // file.search("Jimmy");
    // file.readData();

    DirectFileAccess dfa;
    dfa.writeData(obj1);
    dfa.writeData(obj2);
    dfa.writeData(obj3);
    dfa.writeData(obj4);
    dfa.writeData(obj5);
    dfa.readData();
    dfa.deleteData("Victor");
    dfa.deleteData("Barry");
    dfa.readData();
    return 0;
}