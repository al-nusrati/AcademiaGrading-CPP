#include <iostream>
#include <string>
using namespace std;

class Course {
private:
    string courseName;
    int creditHours;
    char grade;

    friend class TranscriptProcessor;

public:
    void inputCourseDetails() {
        cout << "Enter course name: ";
        cin >> courseName;
        cout << "Enter credit hours: ";
        cin >> creditHours;
        cout << "Enter grade: ";
        cin >> grade;
    }

    void displayCourse() const {
        cout << courseName << " | " << creditHours << " credits | Grade: " << grade << endl;
    }
};

class Student {
protected:
    string name;
    string rollNumber;
    string department;
    Course* courses;
    int numberOfCourses;

    friend class TranscriptProcessor;

public:
    Student() : courses(nullptr), numberOfCourses(0) {}

    virtual ~Student() {
        delete[] courses;
    }

    void inputBasicInfo() {
        cout << "Enter name: ";
        cin >> name;
        cout << "Enter roll number: ";
        cin >> rollNumber;
        cout << "Enter department: ";
        cin >> department;
    }

    void inputCourses() {
        cout << "Enter number of courses: ";
        cin >> numberOfCourses;
        courses = new Course[numberOfCourses];

        for (int i = 0; i < numberOfCourses; i++) {
            cout << "Course " << (i + 1) << ":" << endl;
            courses[i].inputCourseDetails();
        }
    }

    virtual void displayInfo() const {
        cout << "Name: " << name << " | Roll: " << rollNumber << " | Dept: " << department << endl;
    }

    void displayAllCourses() const {
        for (int i = 0; i < numberOfCourses; i++) {
            courses[i].displayCourse();
        }
    }
};

class UndergraduateStudent : public Student {
public:
    void displayInfo() const override {
        cout << "Undergraduate - ";
        Student::displayInfo();
    }
};

class PostGraduateStudent : public Student {
public:
    void displayInfo() const override {
        cout << "PostGraduate - ";
        Student::displayInfo();
    }
};

class TranscriptProcessor {
public:
    double calculateGPA(UndergraduateStudent* student) {
        if (student->numberOfCourses == 0) return 0.0;

        double totalPoints = 0.0;
        int totalCredits = 0;

        for (int i = 0; i < student->numberOfCourses; i++) {
            double points = gradeToPoints(student->courses[i].grade);
            totalPoints += points * student->courses[i].creditHours;
            totalCredits += student->courses[i].creditHours;
        }

        return totalPoints / totalCredits;
    }

    double calculateGPA(PostGraduateStudent* student) {
        if (student->numberOfCourses == 0) return 0.0;

        double totalPoints = 0.0;
        int totalCredits = 0;

        for (int i = 0; i < student->numberOfCourses; i++) {
            if (student->courses[i].creditHours >= 3) {
                double points = gradeToPoints(student->courses[i].grade);
                totalPoints += points * student->courses[i].creditHours;
                totalCredits += student->courses[i].creditHours;
            }
        }

        return totalCredits > 0 ? totalPoints / totalCredits : 0.0;
    }

    void displayTranscript(Student* student, double gpa) {
        student->displayInfo();
        student->displayAllCourses();
        cout << "GPA: " << gpa << endl;
        cout << "\n" << endl;
    }

private:
    double gradeToPoints(char grade) {
        switch (grade) {
        case 'A': return 4.0;
        case 'B': return 3.0;
        case 'C': return 2.0;
        case 'D': return 1.0;
        case 'F': return 0.0;
        default: return 0.0;
        }
    }
};

int main() {
    TranscriptProcessor processor;

    // Undergraduate student
    UndergraduateStudent ug;
    cout << "Undergraduate Student:" << endl;
    ug.inputBasicInfo();
    ug.inputCourses();

    // Postgraduate student  
    PostGraduateStudent pg;
    cout << "\nPostGraduate Student:" << endl;
    pg.inputBasicInfo();
    pg.inputCourses();

    // Calculate and display results
    cout << "\nTranscripts:" << endl;
    cout << "-------------------" << endl;

    double ugGPA = processor.calculateGPA(&ug);
    processor.displayTranscript(&ug, ugGPA);

    double pgGPA = processor.calculateGPA(&pg);
    processor.displayTranscript(&pg, pgGPA);

    system("pause>0");
    return 0;
}