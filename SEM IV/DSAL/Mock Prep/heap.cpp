#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

class Student
{
    string name;
    int marks;
    friend class Heap;

public:
    Student()
    {
        name = "";
        marks = 0;
    }

    Student(string name, int marks)
    {
        this->name = name;
        this->marks = marks;
    }

    string getName()
    {
        return this->name;
    }

    int getMarks()
    {
        return this->marks;
    }

    void display()
    {
        cout << endl
             << setw(40) << setfill(' ') << this->name << "\t\t" << this->marks;
    }
};

class Heap
{
    vector<Student *> studentsList;

public:
    void insertData()
    {
        int size = 0;
        cout << "\nEnter count of students-> ";
        cin >> size;

        for (int i = 0; i < size; i++)
        {
            string userName;
            int userMarks;

            cout << endl
                 << setw(50) << "Enter name of the student->";
            cin >> userName;

            cout
                << endl
                << setw(50) << "Enter marks of the student->";
            cin >> userMarks;

            Student *newStudent = new Student(userName, userMarks);
            studentsList.push_back(newStudent);

            int index = studentsList.size() - 1;
            ;
            while (index != 0 && studentsList[index]->marks < studentsList[parentIndex(index)]->marks)
            {
                swap(*studentsList[index], *studentsList[parentIndex(index)]);
                index = parentIndex(index);
            }
        }
    }
    int parentIndex(int index) { return (index - 1) / 2; }
    int leftChildIndex(int index) { return (2 * index + 1); }
    int rightChildIndex(int index) { return (2 * index + 2); }

    void swap(Student &marks1, Student &marks2)
    {
        Student temp = marks1;
        marks1 = marks2;
        marks2 = temp;
    }

    int getMin()
    {
        return studentsList[0]->marks;
    }

    void minHeapify(int i, int n)
    {
        int leftIndex = leftChildIndex(i);
        int rightIndex = rightChildIndex(i);
        int smallest = i;

        if (leftIndex < n && studentsList[leftIndex]->getMarks() < studentsList[smallest]->getMarks())
            smallest = leftIndex;

        if (rightIndex < n && studentsList[rightIndex]->getMarks() < studentsList[smallest]->getMarks())
            smallest = rightIndex;

        if (smallest != i)
        {
            swap(*studentsList[i], *studentsList[smallest]);
            minHeapify(smallest, n);
        }
    }

    Student *extractMin()
    {
        if (studentsList.size() == 0)
            return NULL;

        if (studentsList.size() == 1)
        {
            Student *retData = studentsList[0];
            studentsList.pop_back();
            return retData;
        }

        Student *retData = studentsList[0];
        studentsList[0] = studentsList[studentsList.size() - 1];
        studentsList.pop_back();
        minHeapify(0, studentsList.size());
        return retData;
    }

    void minHeapSort()
    {
        int limit = studentsList.size();
        for (int i = 0; i < limit; i++)
        {
            Student *current = extractMin();
            current->display();
        }
    }

    void displayList()
    {
        cout << endl
             << setw(50) << setfill(' ') << "Name\t\tMarks";
        for (int i = 0; i < studentsList.size(); i++)
            studentsList[i]->display();

        cout << endl;
    }
};

int main()
{
    Heap obj;
    obj.insertData();
    obj.displayList();

    cout << "Min heap" << endl;
    obj.minHeapSort();

    obj.displayList();
    return 0;
}