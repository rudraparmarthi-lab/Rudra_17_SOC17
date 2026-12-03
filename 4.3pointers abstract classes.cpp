#include <iostream>
#include <string>
using namespace std;

// ---------------- Abstract Base Class ----------------
class Employee {
protected:
    int empId;
    string name;
    float baseSalary;

public:
    Employee(int id = 0, const string& n = "Unknown", float salary = 0)
        : empId(id), name(n), baseSalary(salary) {}

    virtual ~Employee() {}   // virtual destructor: needed for delete via base pointer

    virtual float calculateSalary() const = 0;
    virtual void displayInfo() const = 0;

    void setBaseSalary(float salary) {
        this->baseSalary = salary;
    }

    // Return *this to allow method chaining
    Employee& setEmpId(int id) {
        this->empId = id;
        return *this;
    }

    Employee& setName(const string& n) {
        this->name = n;
        return *this;
    }
};

// ---------------- Permanent Employee ----------------
class PermanentEmployee : public Employee {
private:
    float bonus;
    float allowances;

public:
    PermanentEmployee(int id = 0, const string& n = "Unknown",
                      float salary = 0, float b = 0, float a = 0)
        : Employee(id, n, salary), bonus(b), allowances(a) {}

    float calculateSalary() const override {
        return baseSalary + bonus + allowances;
    }

    void displayInfo() const override {
        cout << "--- Permanent Employee ---" << endl;
        cout << "ID: " << empId << endl;
        cout << "Name: " << name << endl;
        cout << "Base Salary: " << baseSalary << endl;
        cout << "Bonus: " << bonus << endl;
        cout << "Allowances: " << allowances << endl;
        cout << "Total Salary: " << calculateSalary() << endl;
    }
};

// ---------------- Contract Employee ----------------
class ContractEmployee : public Employee {
private:
    int contractDuration;
    float hourlyRate;
    int hoursWorked;

public:
    ContractEmployee(int id, const string& n, float salary,
                     int duration, float rate, int hours)
        : Employee(id, n, salary),
          contractDuration(duration), hourlyRate(rate), hoursWorked(hours) {}

    float calculateSalary() const override {
        return hourlyRate * hoursWorked;
    }

    void displayInfo() const override {
        cout << "--- Contract Employee ---" << endl;
        cout << "ID: " << empId << endl;
        cout << "Name: " << name << endl;
        cout << "Contract Duration: " << contractDuration << " months" << endl;
        cout << "Hourly Rate: " << hourlyRate << endl;
        cout << "Hours Worked: " << hoursWorked << endl;
        cout << "Total Salary: " << calculateSalary() << endl;
    }
};

// ---------------- Pointers to Objects ----------------
void demonstratePointers() {
    cout << "\n=== Pointers to Objects ===" << endl;

    PermanentEmployee emp1(101, "John Doe", 50000, 10000, 5000);
    ContractEmployee emp2(102, "Jane Smith", 0, 6, 200, 160);

    PermanentEmployee* ptr1 = &emp1;
    ptr1->displayInfo();
    cout << endl;

    Employee* ptr2 = &emp2;   // base pointer to derived object
    ptr2->displayInfo();
    cout << endl;

    // Dynamic allocation + runtime polymorphism
    Employee* employees[2];
    employees[0] = new PermanentEmployee(103, "Bob Johnson", 60000, 15000, 7000);
    employees[1] = new ContractEmployee(104, "Alice Brown", 0, 3, 250, 150);

    for (int i = 0; i < 2; i++) {
        employees[i]->displayInfo();
        cout << endl;
        delete employees[i];
    }
}

// ---------------- this Pointer & Method Chaining ----------------
void demonstrateThisPointer() {
    cout << "=== this Pointer and Method Chaining ===" << endl;

    PermanentEmployee emp;
    emp.setEmpId(105)
       .setName("Charlie Wilson")
       .setBaseSalary(45000);   // returns void, so it must be last in the chain

    emp.displayInfo();
}

// ---------------- Main ----------------
int main() {
    PermanentEmployee perm(1001, "David Miller", 55000, 12000, 6000);
    ContractEmployee contract(1002, "Sarah Davis", 0, 4, 180, 160);

    perm.displayInfo();
    cout << endl;
    contract.displayInfo();

    demonstratePointers();
    demonstrateThisPointer();

    return 0;
}
