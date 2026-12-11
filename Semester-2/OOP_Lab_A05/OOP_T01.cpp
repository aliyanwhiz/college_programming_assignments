#include <iostream>
using namespace std;

class Vehicle {
private:
    string regNo;
    string brand;
    double dailyRate;

public:
    Vehicle(string r, string b, double rate) {
        regNo = r;
        brand = b;
        dailyRate = rate;
    }

    string getRegNo() { return regNo; }
    string getBrand() { return brand; }
    double getDailyRate() { return dailyRate; }

    virtual double calculateRent(int days) = 0;

    virtual string getType() = 0;

    virtual ~Vehicle() {}
};

class Bike : public Vehicle {
public:
    Bike(string r, string b, double rate) : Vehicle(r, b, rate) {}

    double calculateRent(int days) {
        return getDailyRate() * days;
    }

    string getType() { return "Bike"; }
};

class Car : public Vehicle {
private:
    double insurance;

public:
    Car(string r, string b, double rate, double ins) : Vehicle(r, b, rate) {
        insurance = ins;
    }

    double calculateRent(int days) {
        return getDailyRate() * days + insurance;
    }

    string getType() { return "Car"; }

protected:
    double getInsurance() { return insurance; }
};

class LuxuryCar : public Car {
private:
    double chauffeurFee;

public:
    LuxuryCar(string r, string b, double rate, double ins, double fee)
        : Car(r, b, rate, ins) {
        chauffeurFee = fee;
    }

    double calculateRent(int days) {
        return Car::calculateRent(days) + chauffeurFee * days;
    }

    string getType() { return "Luxury Car"; }
};

int main() {
    Vehicle* shop[10];
    int count = 0;

    shop[count++] = new Bike("BK-101", "Honda", 500);
    shop[count++] = new Bike("BK-102", "BMW", 6000);
    shop[count++] = new Car("CR-201", "Toyota", 3000, 1000);
    shop[count++] = new Car("CR-202", "Suzuki", 2500, 800);
    shop[count++] = new LuxuryCar("LX-301", "Mercedes", 8000, 2000, 1500);

    int days = 7;
    double totalIncome = 0;

    cout << "\nRent for " << days << " days\n";
    for (int i = 0; i < count; i++) {
        double rent = shop[i]->calculateRent(days);
        cout << shop[i]->getRegNo() << " | "
             << shop[i]->getType() << " | "
             << shop[i]->getBrand() << " | Rent: " << rent << endl;
        totalIncome += rent;
    }

    cout << "\nTotal income if all rented: " << totalIncome << endl;
    cout << "Total vehicles owned: " << count << endl;

    return 0;
}