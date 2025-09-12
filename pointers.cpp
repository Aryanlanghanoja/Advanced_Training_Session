#include <bits/stdc++.h>
using namespace std;

struct Person
{
    string name;
    int rollNo;

    Person()
    {
    }

    Person(string name, int rollNo)
    {
        this->name = name;
        this->rollNo = rollNo;
    }
};

void print_person(Person ***p)
{
    for (int i = 0; i < 10; i++)
    {
        cout << "Name : " << (*p)[i]->name << " Roll No : " << (*p)[i]->rollNo << endl;
    }
}

Person *make_student_array(int n, Person person_array[])
{
    for (int i = 0; i < n; i++)
    {
        string name;
        int rollNo;

        cout << "Enter the name and roll number of person " << i + 1 << " :- ";
        cin >> name >> rollNo;

        person_array[i].name = name;
        person_array[i].rollNo = rollNo;
    }

    return person_array;
}

Person **make_student_array_pointer(int n, Person *arr)
{
    Person **person_array = new Person *[n];
    for (int i = 0; i < n; i++)
    {
        person_array[i] = &arr[i];
    }

    return person_array;
}

void Solve()
{
    int n = 10;
    Person person_array[n];
    Person *students = make_student_array(n, person_array);
    Person **students_pointer = make_student_array_pointer(n, students);
    Person ***students_pointer_pointer = &students_pointer;
    print_person(students_pointer_pointer);
}

int main()
{
    Solve();

    return 0;
}