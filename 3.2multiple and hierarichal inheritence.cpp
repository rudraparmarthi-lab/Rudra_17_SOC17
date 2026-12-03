#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
using namespace std;

constexpr double PI = 3.14159265358979;

// ---------------- Personal Details ----------------
class PersonalDetails {
protected:
    string name;
    int age;
    string gender;

public:
    PersonalDetails(const string& n = "Unknown", int a = 0, const string& g = "Unknown")
        : name(n), age(a), gender(g) {}

    void displayPersonal() const {
        cout << "Name   : " << name   << '\n'
             << "Age    : " << age    << '\n'
             << "Gender : " << gender << '\n';
    }
};

// ---------------- Salary Details ----------------
class SalaryDetails {
protected:
    double basicSalary;
    double allowances;
    double deductions;

public:
    SalaryDetails(double bs = 0, double al = 0, double de = 0)
        : basicSalary(bs), allowances(al), deductions(de) {}

    double calculateNetSalary() const {
        return basicSalary + allowances - deductions;
    }

    void displaySalary() const {
        cout << fixed << setprecision(2)
             << "Basic Salary : " << basicSalary           << '\n'
             << "Allowances   : " << allowances            << '\n'
             << "Deductions   : " << deductions            << '\n'
             << "Net Salary   : " << calculateNetSalary()  << '\n';
    }
};

// ---------------- Employee (Multiple Inheritance) ----------------
class Employee : public PersonalDetails, public SalaryDetails {
private:
    int employeeId;
    string department;

public:
    Employee(const string& n, int a, const string& g,
             double bs, double al, double de,
             int id, const string& dept)
        : PersonalDetails(n, a, g),
          SalaryDetails(bs, al, de),
          employeeId(id),
          department(dept) {}

    void displayEmployee() const {
        cout << "Employee ID : " << employeeId << '\n'
             << "Department  : " << department << '\n';
        displayPersonal();
        displaySalary();
    }
};

// ---------------- Shape (Abstract Base Class) ----------------
class Shape {
protected:
    string color;

public:
    explicit Shape(const string& c = "Unknown") : color(c) {}
    virtual ~Shape() = default;

    virtual void draw() const = 0;
    virtual double area() const = 0;
};

class Circle : public Shape {
private:
    double radius;

public:
    Circle(const string& c, double r) : Shape(c), radius(r) {
        if (r <= 0) throw invalid_argument("Radius must be positive.");
    }

    void draw() const override {
        cout << "Drawing a circle of radius " << radius
             << " with color " << color << '\n';
    }

    double area() const override { return PI * radius * radius; }
};

class Rectangle : public Shape {
private:
    double length;
    double width;

public:
    Rectangle(const string& c, double l, double w) : Shape(c), length(l), width(w) {
        if (l <= 0 || w <= 0) throw invalid_argument("Dimensions must be positive.");
    }

    void draw() const override {
        cout << "Drawing a rectangle of " << length << "x" << width
             << " with color " << color << '\n';
    }

    double area() const override { return length * width; }
};

// ---------------- Main ----------------
int main() {
    try {
        Employee emp("Alice Smith", 30, "Female", 60000, 15000, 5000, 1001, "IT");
        emp.displayEmployee();
        cout << '\n';

        // Runtime polymorphism through base-class pointers
        vector<unique_ptr<Shape>> shapes;
        shapes.push_back(make_unique<Circle>("Red", 5));
        shapes.push_back(make_unique<Rectangle>("Blue", 10, 6));

        for (const auto& s : shapes) {
            s->draw();
            cout << "Area : " << fixed << setprecision(2) << s->area() << "\n\n";
        }
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
