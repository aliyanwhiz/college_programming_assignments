#include <iostream>
#include <string>
#include <sstream>
using namespace std;

class EnrollmentException {
public:
    string message;
    EnrollmentException(string msg) {
        message = msg;
    }
};

class Course {
private:
    string courseCode;
    int totalSeats;
    int enrolledCount;
    string enrolledStudents[100];

public:
    static int failedAttempts;

    Course(string code, int seats) {
        courseCode = code;
        totalSeats = seats;
        enrolledCount = 0;
    }

    string getCode() {
        return courseCode;
    }

    bool validID(string id) {
        if (id.length() != 4) {
            return false;
        }
        for (int i = 0; i < 4; i++) {
            if (id[i] < '0' || id[i] > '9') {
                return false;
            }
        }
        return true;
    }

    bool hasStudent(string id) {
        for (int i = 0; i < enrolledCount; i++) {
            if (enrolledStudents[i] == id) {
                return true;
            }
        }
        return false;
    }

    void enrollStudent(string id, Course courses[], int totalCourses) {
        if (!validID(id)) {
            failedAttempts++;
            throw EnrollmentException(
                "Student ID must be exactly 4 digits with no spaces."
            );
        }

        if (hasStudent(id)) {
            failedAttempts++;
            throw EnrollmentException(
                "Student is already enrolled in this course."
            );
        }

        if (enrolledCount >= totalSeats) {
            failedAttempts++;
            ostringstream msg;
            msg << "Course is full! Total seats: " << totalSeats;
            throw EnrollmentException(msg.str());
        }

        int studentCourseCount = 0;
        for (int i = 0; i < totalCourses; i++) {
            if (courses[i].hasStudent(id)) {
                studentCourseCount++;
            }
        }

        if (studentCourseCount >= 3) {
            failedAttempts++;
            throw EnrollmentException(
                "Student cannot take more than 3 courses."
            );
        }

        enrolledStudents[enrolledCount] = id;
        enrolledCount++;
        cout << "Student Aliyan Ahmed (" << id << ") successfully enrolled in " << courseCode << endl;
    }

    void displayCourse() {
        cout << "\nCourse Code: " << courseCode << endl;
        cout << "Total Seats: " << totalSeats << endl;
        cout << "Enrolled Students: " << enrolledCount << endl;

        for (int i = 0; i < enrolledCount; i++) {
            cout << enrolledStudents[i] << " - Aliyan Ahmed" << endl;
        }
    }
};

int Course::failedAttempts = 0;

int main() {
    Course courses[4] = {
        Course("CS101", 2),
        Course("CS102", 3),
        Course("CS103", 3),
        Course("CS104", 3)
    };

    int totalCourses = 4;
    int attempts;
    int choice;
    string id;

    cout << "*\t* COURSE ENROLLMENT SYSTEM *\t*" << endl;
    cout << "Enter number of enrollment attempts: ";
    cin >> attempts;

    for (int i = 0; i < attempts; i++) {
        cout << "\nAvailable Courses:" << endl;
        for (int j = 0; j < totalCourses; j++) {
            cout << j + 1 << ". " << courses[j].getCode() << endl;
        }

        cout << "Enter course number: ";
        cin >> choice;
        cin.ignore(1000, '\n');

        if (choice < 1 || choice > totalCourses) {
            cout << "Invalid course selection!" << endl;
            continue;
        }

        cout << "Enter Student ID (4 digits, no spaces): ";
        getline(cin, id);

        try {
            courses[choice - 1].enrollStudent(id, courses, totalCourses);
        } catch (EnrollmentException e) {
            cout << "Enrollment Failed: " << e.message << endl;
        }
    }

    cout << "\n*\t* COURSE DETAILS *\t*" << endl;
    for (int i = 0; i < totalCourses; i++) {
        courses[i].displayCourse();
    }

    cout << "\nTotal Failed Attempts: " << Course::failedAttempts << endl;
    return 0;
}