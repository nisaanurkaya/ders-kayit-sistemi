#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Instructor.h"
#include "Menu.h"
#include <cassert>
#include <iostream>
using namespace std;

void test_zehra() {
    cout << "Zehra'nin testi\n";

    // Department olusturma ve bos durum kontrolu
    Department dept("Bilgisayar Muhendisligi");
    assert(dept.getName() == "Bilgisayar Muhendisligi");
    assert(dept.getCourses().empty());
    assert(dept.findCourse(101) == nullptr);
    assert(dept.totalCredits(1001) == 0);

    // Kullanicilari (Instructor & Student) olusturma ve ekleme
    Instructor* h1 = new Instructor(201, "Ahmet Yilmaz", "ayilmaz", "1234", "Dr.");
    Instructor* h2 = new Instructor(202, "Elif Kaya", "ekaya", "1234", "Doc. Dr.");
    Student* s1 = new Student(1001, "Nisanur Kaya", "nkaya", "12345", 30);
    Student* s2 = new Student(1002, "Zehra Sodaci", "zsodaci", "12345", 24);

    assert(h1->getID() == 201);
    assert(h1->getTitle() == "Dr.");
    assert(h1->getRole() == "Instructor");

    assert(s1->getID() == 1001);
    assert(s1->getMaxCredits() == 30);
    assert(s1->getRole() == "Student");

    assert(h1->checkAccount("ayilmaz", "1234"));
    assert(!h1->checkAccount("ayilmaz", "yanlis"));
    assert(s1->checkAccount("nkaya", "12345"));

    dept.addUser(h1);
    dept.addUser(h2);
    dept.addUser(s1);
    dept.addUser(s2);

    //  Department login testleri
    User* loggedInInstructor = dept.login("ayilmaz", "1234");
    User* loggedInStudent = dept.login("zsodaci", "12345");
    assert(loggedInInstructor == h1);
    assert(loggedInStudent == s2);
    assert(dept.login("zsodaci", "0000") == nullptr);
    assert(dept.login("olmayan", "12345") == nullptr);

    // Kayitli ders olmadiginda enroll davranisi
    assert(!dept.enroll(s1, 101));
    assert(!dept.enroll(nullptr, 101));

    //  Cikti metotlarinin sorunsuz calisma kontrolu
    h1->printProperties();
    s1->printProperties();
    dept.printCourses();

    //  Menu nesnesi kontrolu
    Menu testMenu("Test Menu");
    (void)testMenu;

    // Bellek temizligi
    delete h1;
    delete h2;
    delete s1;
    delete s2;

    cout << "Tum testler basarili!\n\n\n";
}
