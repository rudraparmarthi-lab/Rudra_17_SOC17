#include <iostream>
#include <string>
using namespace std;

// ---------------- Virtual Inheritance (Diamond Problem) ----------------
class Person {
protected:
    string name;
    int age;

public:
    Person(const string& n = "Unknown", int a = 0) : name(n), age(a) {}

    void display() const {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
    }
};

class Student : virtual public Person {
protected:
    int rollNumber;
    string course;

public:
    Student(const string& n, int a, int roll, const string& c)
        : Person(n, a), rollNumber(roll), course(c) {}

    void displayStudent() const {
        display();
        cout << "Roll Number: " << rollNumber << endl;
        cout << "Course: " << course << endl;
    }
};

class Employee : virtual public Person {
protected:
    int employeeId;
    float salary;

public:
    Employee(const string& n, int a, int id, float s)
        : Person(n, a), employeeId(id), salary(s) {}

    void displayEmployee() const {
        display();
        cout << "Employee ID: " << employeeId << endl;
        cout << "Salary: " << salary << endl;
    }
};

// Most derived class initializes the virtual base (Person) directly
class WorkingStudent : public Student, public Employee {
private:
    int workHours;

public:
    WorkingStudent(const string& n, int a, int roll, const string& c,
                   int id, float s, int hours)
        : Person(n, a),
          Student(n, a, roll, c),
          Employee(n, a, id, s),
          workHours(hours) {}

    void displayWorkingStudent() const {
        display();
        cout << "Roll Number: " << rollNumber << endl;
        cout << "Course: " << course << endl;
        cout << "Employee ID: " << employeeId << endl;
        cout << "Salary: " << salary << endl;
        cout << "Work Hours: " << workHours << endl;
    }
};

// ---------------- Ambiguity Resolution ----------------
class Base1 {
public:
    void show() const    { cout << "Base1 Show" << endl; }
    void display() const { cout << "Base1 Display" << endl; }
};

class Base2 {
public:
    void show() const  { cout << "Base2 Show" << endl; }
    void print() const { cout << "Base2 Print" << endl; }
};

class Derived : public Base1, public Base2 {
public:
    // Overriding show() removes the ambiguity for d.show()
    void show() const {
        cout << "Derived Show" << endl;
    }

    void resolveAmbiguity() const {
        Base1::show();   // scope resolution picks the version
        Base2::show();
        display();       // only in Base1, so no ambiguity
        print();         // only in Base2, so no ambiguity
    }
};

// ---------------- Main ----------------
int main() {
    WorkingStudent ws("Bob Johnson", 25, 202, "CS", 5001, 45000, 20);
    ws.displayWorkingStudent();

    cout << endl;

    Derived d;
    d.show();
    d.resolveAmbiguity();

    return 0;
}
