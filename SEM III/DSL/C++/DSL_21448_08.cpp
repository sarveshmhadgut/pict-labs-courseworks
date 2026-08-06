#include <iostream>
#include <cmath>
#include <cctype>
#include <cstdlib>
#include <vector>

using namespace std;

class Time
{
    int hours;
    int minutes;
    friend class Node;
    friend class Schedule;

public:
    Time()
    {
        this->hours = 0;
        this->minutes = 0;
    }

    Time minutesConversion()
    {
        Time mins_format;
        mins_format.minutes = this->hours * 60 + minutes;

        return mins_format;
    }

    Time hoursConversion()
    {
        Time hours_format;
        hours_format.hours = floor(this->minutes / 60);
        hours_format.minutes = this->minutes % 60;

        return hours_format;
    }

    Time operator+(Time &obj)
    {
        Time add_time;
        int add_min = this->minutes + obj.minutes;
        int add_hrs = this->hours + obj.hours;

        if (add_min >= 60)
        {
            add_min = add_min % 60;
            add_hrs++;
        }

        add_time.hours = add_hrs;
        add_time.minutes = add_min;

        return add_time;
    }

    Time operator-(Time &obj)
    {
        Time sub_time;
        int sub_min = this->minutes - obj.minutes;
        int sub_hrs = this->hours - obj.hours;

        if (sub_min <= 0)
        {
            sub_min = 60 + sub_min;
            sub_hrs--;
        }

        if (sub_min == 60)
        {
            sub_min = 0;
            sub_hrs++;
        }

        sub_time.hours = sub_hrs;
        sub_time.minutes = sub_min;

        return sub_time;
    }

    bool operator<(Time &obj)
    {
        Time a = this->minutesConversion();
        Time b = obj.minutesConversion();

        return a.minutes < b.minutes;
    }

    bool operator>(Time &objR)
    {
        Time a = this->minutesConversion();
        Time b = objR.minutesConversion();

        return a.minutes > b.minutes;
    }

    bool operator==(Time &obj)
    {
        Time a = this->minutesConversion();
        Time b = obj.minutesConversion();

        return a.minutes == b.minutes;
    }

    bool operator<=(Time &obj)
    {
        Time a = this->minutesConversion();
        Time b = obj.minutesConversion();

        return a.minutes <= b.minutes;
    }

    bool operator>=(Time &objR)
    {
        Time a = this->minutesConversion();
        Time b = objR.minutesConversion();

        return a.minutes >= b.minutes;
    }

    friend ostream &operator<<(ostream &out, Time &obj);
    friend istream &operator>>(istream &in, Time &obj2);
};

ostream &operator<<(ostream &out, Time &obj)
{
    if (obj.hours == 0)
    {
        out << obj.minutes << " mins";
        return out;
    }

    out << obj.hours << " : " << obj.minutes << " H";
    return out;
}

istream &operator>>(istream &in, Time &obj)
{
    while (true)
    {
        cout << "\nHour(s): ";
        in >> obj.hours;

        cout << "Minute(s): ";
        in >> obj.minutes;

        if (obj.minutes < 60)
        {
            break;
        }

        else
        {
            cout << "\nMinutes cannot exceed 60!" << endl;
        }
    }

    return in;
}

class Node
{
private:
    Time startTime;
    Time endTime;
    Time duration;
    bool status;
    string clientName;
    Node *next;
    friend class Schedule;

public:
    Node()
    {
        this->next = NULL;
        this->status = false;
    }

    Node(Time startTime, Time endTime, Time duration)
    {
        this->next = NULL;
        this->startTime = startTime;
        this->endTime = endTime;
        this->duration = duration;
    }
};

class Schedule
{
private:
    Node *start;
    Time min;
    Time max;

public:
    Schedule()
    {
        start = NULL;
    }

    void setMinMax()
    {
        cout << "\nEnter minimum appointment time bound:" << endl;
        cin >> min;

        cout << "\nEnter maximum appointment time bound:" << endl;
        cin >> max;

        min = min.minutesConversion();
        max = max.minutesConversion();
    }

    void createSchedule()
    {
        Time sch_start;
        sch_start.hours = 8;
        sch_start.minutes = 0;

        Time sch_end;
        sch_end.hours = 17;
        sch_end.minutes = 0;

        Time sch_dur;
        sch_dur.hours = 0;
        sch_dur.minutes = 30;

        for (int i = 0; i < 18; i++)
        {
            Node *create = new Node(sch_end - sch_dur, sch_end, sch_dur);
            if (start == NULL)
            {
                start = create;
            }

            else
            {
                Node *temp = start;
                start = create;
                create->next = temp;
            }
            sch_end = sch_end - sch_dur;
            create = NULL;
        }
    }

    void sortedAppointment()
    {
        Time startTime, duration;
        cout << "\nEnter the appointment's commencement time: ";
        cin >> startTime;

        bool flag_dur = true;
        while (flag_dur)
        {
            cout << "\nEnter the appointment's duration: ";
            cin >> duration;
            if (duration >= min && duration <= max)
            {
                flag_dur = false;
            }

            else
            {
                cout << min << "<  duration > " << max << endl;
            }
        }

        Node *current = new Node(startTime, startTime + duration, duration);
        string user_name;
        cout << "\nEnter client's name: ";
        cin >> user_name;

        transform(user_name.begin(), user_name.end(), user_name.begin(), ::toupper);
        current->clientName = user_name;

        if (start == NULL)
        {
            start = current;
        }

        else
        {

            Node *p = start;
            Node *q = NULL;

            while (current->startTime > p->startTime)
            {
                if (p->next == NULL)
                {
                    break;
                }
                q = p;
                p = p->next;
            }

            if (p == start && p->next == NULL)
            {

                if (current->startTime < p->startTime && current->endTime <= p->startTime)
                {

                    Node *temp = start;
                    start = current;
                    current->next = temp;
                }

                else if (current->startTime > p->startTime)
                {

                    p->next = current;
                    current->next = NULL;
                }

                else
                {
                    cout << "Appointment slot's timing clashing with other client's slot timing1" << endl;
                }
            }

            else if (p->next == NULL)
            {

                if (current->startTime >= p->endTime)
                {

                    p->next = current;
                    current->next = NULL;
                }

                else if (current->endTime <= p->startTime && current->startTime >= q->endTime)
                {
                    q->next = current;
                    current->next = p;
                }

                else
                {
                    cout << "Appointment slot's timing clashing with other client's slot timing2" << endl;
                }
            }

            else
            {

                if (p == start)
                {
                    if (current->startTime < p->startTime && current->endTime <= p->startTime)
                    {

                        Node *temp = start;
                        start = current;
                        current->next = temp;
                    }

                    else
                    {
                        cout << "Appointment slot's timing clashing with other client's slot timing1" << endl;
                    }
                }

                else
                {
                    if (current->startTime >= q->endTime && current->endTime <= p->startTime)
                    {

                        q->next = current;
                        current->next = p;
                    }

                    else
                    {
                        cout << "Appointment slot's timing clashing with other client's slot timing3" << endl;
                    }
                }
            }
        }
    }

    void cancelAppointment()
    {
        if (start == NULL)
        {
            cout << "\nNo booked appointments found!" << endl;
            return;
        }
        string clientName1;
        cout << "\nEnter client's name: ";
        cin >> clientName1;

        transform(clientName1.begin(), clientName1.end(), clientName1.begin(), ::toupper);

        if (start->clientName == clientName1)
        {

            Node *p = start;
            start = start->next;
            p->next = NULL;
            delete p;
        }

        else
        {

            Node *p = start;
            Node *q = NULL;
            bool flag = true;

            while (flag)
            {
                if (p->next == NULL)
                {
                    if (p->clientName == clientName1)
                    {
                        Node *temp = p;
                        q->next = p->next;
                        p->next = NULL;
                        delete temp;
                        break;
                    }

                    else
                    {
                        cout << "\nClient has no booked appointments!" << endl;
                        break;
                    }
                }

                else if (p->clientName == clientName1)
                {
                    Node *temp = p;
                    q->next = p->next;
                    p->next = NULL;
                    delete temp;
                    break;
                }

                else
                {
                    q = p;
                    p = p->next;
                }
            }
        }
    }

    void displaySchedule()
    {
        Node *current = start;

        int slot_no = 1;
        cout << "\n\t\t_________________________________________________________________________________________________________________";
        cout << "\n\t\t|\tSlot.No\t\tClient's Name\t\tCommencement Time\tConclusion Time\t\tDuration\t|" << endl;
        while (current != NULL)
        {
            cout << "\n\t\t|\t " << slot_no << "\t\t" << current->clientName << "\t\t\t     " << current->startTime << "\t\t    " << current->endTime << "\t\t " << current->duration << "\t|" << endl;

            current = current->next;
            slot_no++;
        }

        cout << "\t\t|_______________________________________________________________________________________________________________|" << endl;
        current = NULL;
    }
};

int main()
{
    Schedule appointmentsLL;
    appointmentsLL.setMinMax();
    bool flag = true;
    while (flag)
    {
        char option;
        cout << "\n\t\t\t\t\t_____________________________________________" << endl;
        cout << "\t\t\t\t\t|\t    OPERATION\t\tSYMBOL      |\n\t\t\t\t\t|___________________________________________|\n\t\t\t\t\t|\tDisplay Schedule\t  'd'       |\n\n\t\t\t\t\t|\tBook Appointment\t  'b'       |\n\n\t\t\t\t\t|\tCancel Appointment\t  'c'       |\n\n\t\t\t\t\t|\t       Exit\t\t  'e'       |" << endl;
        cout << "\t\t\t\t\t|___________________________________________|" << endl;
        cout << "\n\tEnter the symbol of operation-> ";
        cin >> option;
        switch (tolower(option))
        {
        case 'd':
        {
            appointmentsLL.displaySchedule();
            break;
        }

        case 'b':
        {
            appointmentsLL.sortedAppointment();
            appointmentsLL.displaySchedule();
            break;
        }

        case 'c':
        {
            appointmentsLL.cancelAppointment();
            appointmentsLL.displaySchedule();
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