#include <iostream>
using namespace std;

class Person {
private:
    int id;
    string name;
    int age;

public:
    Person(int i, string n, int a) {
        id = i;
        name = n;
        age = a;
    }

    int getId() { return id; }
    string getName() { return name; }
    int getAge() { return age; }
};

class Staff : public Person {
public:
    Staff(int i, string n, int a) : Person(i, n, a) {}

    virtual double calculatePay() = 0;
    virtual string getRole() = 0;
};

class Doctor : public Staff {
private:
    double salary;
    double feePerPatient;
    int patientsTreated;

public:
    Doctor(int i, string n, int a, double sal, double fee, int patients)
        : Staff(i, n, a) {
        salary = sal;
        feePerPatient = fee;
        patientsTreated = patients;
    }

    double calculatePay() {
        return salary + feePerPatient * patientsTreated;
    }

    string getRole() { return "Doctor"; }
};

class Consultant : public Doctor {
private:
    double hospitalShare;

public:
    Consultant(int i, string n, int a, double sal, double fee, int patients,
               double share)
        : Doctor(i, n, a, sal, fee, patients) {
        hospitalShare = share;
    }

    double calculatePay() {
        return Doctor::calculatePay() + hospitalShare;
    }

    string getRole() { return "Consultant"; }
};

class Nurse : public Staff {
private:
    double salary;
    double nightAllowance;

public:
    Nurse(int i, string n, int a, double sal, double night)
        : Staff(i, n, a) {
        salary = sal;
        nightAllowance = night;
    }

    double calculatePay() {
        return salary + nightAllowance;
    }

    string getRole() { return "Nurse"; }
};

class Lecturer : public Staff {
private:
    double payPerLecture;
    int lecturesTaken;

public:
    Lecturer(int i, string n, int a, double perLecture, int lectures)
        : Staff(i, n, a) {
        payPerLecture = perLecture;
        lecturesTaken = lectures;
    }

    double calculatePay() {
        return payPerLecture * lecturesTaken;
    }

    string getRole() { return "Lecturer"; }
};

class TeachingDoctor : public Doctor {
private:
    double payPerLecture;
    int lecturesTaken;

public:
    TeachingDoctor(int i, string n, int a, double sal, double fee, int patients,
                   double perLecture, int lectures)
        : Doctor(i, n, a, sal, fee, patients) {
        payPerLecture = perLecture;
        lecturesTaken = lectures;
    }

    double calculatePay() {
        return Doctor::calculatePay() + payPerLecture * lecturesTaken;
    }

    string getRole() { return "Teaching Doctor"; }
};

class Patient : public Person {
private:
    double roomChargePerDay;
    int daysStayed;
    double medicineCost;

public:
    Patient(int i, string n, int a, double room, int days, double medicines)
        : Person(i, n, a) {
        roomChargePerDay = room;
        daysStayed = days;
        medicineCost = medicines;
    }

    double calculateBill() {
        return roomChargePerDay * daysStayed + medicineCost;
    }
};

int main() {
    Staff* staff[10];
    int staffCount = 0;

    staff[staffCount++] = new Doctor(1, "Dr. Aliyan", 40, 100000, 500, 30);
    staff[staffCount++] = new Consultant(2, "Dr. Sara", 50, 150000, 800, 20, 40000);
    staff[staffCount++] = new Nurse(3, "Nurse Hina", 30, 50000, 8000);
    staff[staffCount++] = new Lecturer(4, "Prof. Khan", 45, 3000, 10);
    staff[staffCount++] = new TeachingDoctor(5, "Dr. Bilal", 42, 110000, 500, 25, 3000, 8);

    Patient* patients[100];
    int patientCount = 0;

    patients[patientCount++] = new Patient(101, "Ahmed", 35, 5000, 3, 2500);
    patients[patientCount++] = new Patient(102, "Zainab", 60, 7000, 5, 6000);
    patients[patientCount++] = new Patient(103, "Usman", 25, 5000, 2, 1200);

    cout << "Staff Monthly Pay\n";
    for (int i = 0; i < staffCount; i++) {
        cout << staff[i]->getId() << " | "
             << staff[i]->getName() << " | "
             << staff[i]->getRole() << " | Pay: "
             << staff[i]->calculatePay() << endl;
    }

    cout << "\nPatient Bills\n";
    for (int i = 0; i < patientCount; i++) {
        cout << patients[i]->getId() << " | "
             << patients[i]->getName() << " | Bill: "
             << patients[i]->calculateBill() << endl;
    }

    cout << "\nTotal people registered: " << staffCount + patientCount << endl;

    return 0;
}