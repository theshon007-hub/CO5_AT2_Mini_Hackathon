#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

// Abstract Class
class Person
{
protected:
    string name;
    int age;

public:
    Person(string n, int a)
    {
        name = n;
        age = a;
    }

    virtual void display() = 0;

    virtual ~Person()
    {
        cout << "Person Destructor Called\n";
    }
};

// Single Inheritance
class Patient : public Person
{
protected:
    int patientID;

public:
    Patient(string n, int a, int id)
        : Person(n, a)
    {
        patientID = id;
    }

    void display()
    {
        cout << "\nPatient Name: " << name;
        cout << "\nAge: " << age;
        cout << "\nPatient ID: " << patientID << endl;
    }

    // Operator Overloading
    bool operator==(Patient &p)
    {
        return patientID == p.patientID;
    }

    ~Patient()
    {
        cout << "Patient Destructor Called\n";
    }
};

// Multilevel Inheritance
class InPatient : public Patient
{
private:
    int roomNo;

public:
    InPatient(string n, int a, int id, int room)
        : Patient(n, a, id)
    {
        roomNo = room;
    }

    void display()
    {
        cout << "\n--- In Patient Details ---";
        cout << "\nName: " << name;
        cout << "\nAge: " << age;
        cout << "\nID: " << patientID;
        cout << "\nRoom No: " << roomNo << endl;
    }

    ~InPatient()
    {
        cout << "InPatient Destructor Called\n";
    }
};

// Multiple Inheritance
class Billing
{
protected:
    double amount;

public:
    Billing(double amt = 0)
    {
        amount = amt;
    }
};

class Insurance
{
protected:
    string company;

public:
    Insurance(string c = "None")
    {
        company = c;
    }
};

class Payment : public Billing, public Insurance
{
public:
    Payment(double amt, string c)
        : Billing(amt), Insurance(c)
    {
    }

    void showPayment()
    {
        cout << "\nBill Amount: Rs." << amount;
        cout << "\nInsurance Company: " << company << endl;
    }
};

// Function Overloading
class Appointment
{
public:
    void book()
    {
        cout << "\nGeneral Appointment Booked\n";
    }

    void book(string doctor)
    {
        cout << "\nAppointment Booked with Dr. "
             << doctor << endl;
    }
};

int main()
{
    try
    {
        int age;

        cout << "Enter Patient Age: ";
        cin >> age;

        if (age <= 0)
        {
            throw "Invalid Age!";
        }

        // Dynamic Memory Allocation
        Person *p = new InPatient(
            "John",
            age,
            101,
            205);

        p->display();

        Appointment a1;
        a1.book();
        a1.book("Smith");

        Payment pay(5000, "Star Health");
        pay.showPayment();

        // File Handling
        ofstream file("patient.txt");

        if (!file)
        {
            throw "File Error!";
        }

        file << "Patient Record\n";
        file << "Name: John\n";
        file << "Age: " << age << endl;

        file.close();

        cout << "\nData Saved Successfully!\n";

        delete p;
    }

    catch (const char *msg)
    {
        cout << "\nException: " << msg << endl;
    }

    return 0;
}