/*
 * Yazar: Zehra Sodaci
 * Tarih: 24.12.2026
 * Aciklama: Department sinifi.
 */
#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <string>
#include <vector>
using namespace std;

class User;
class Student;
class Course;

class Department {
private:
    string name;
    vector<User*> users;
    vector<Course*> courses;

public:
    Department(const string& name);
    ~Department() = default;

    string getName() const;
    const vector<Course*>& getCourses() const;

    void addUser(User* u);
    void addCourse(Course* c);

    User* login(const string& user, const string& pass) const;
    Course* findCourse(int courseID) const;
    int totalCredits(int studentID) const;
    bool enroll(Student* s, int courseID);
};

#endif
