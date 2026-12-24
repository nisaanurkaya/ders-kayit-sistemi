/*
 * Yazar: Zehra Sodaci
 * Tarih: 24.12.2026
 * Aciklama: Program giris noktasi, ornek veriler ve modul testleri.
 */
#include "Menu.h"
#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include <cassert>
#include <iostream>
using namespace std;

static void TestZehra(Department& dept) {
    // Basarili ve hatali giris kontrolu
    User* okUser = dept.login("zsodaci", "12345");
    assert(okUser != nullptr);
    assert(okUser->getID() == 1004);
    assert(okUser->getRole() == "Student");

    User* badUser = dept.login("zsodaci", "yanlis");
    assert(badUser == nullptr);

    // Ogretim elemani rol ve ozellik kontrolu
    User* inst = dept.login("ayilmaz", "1234");
    assert(inst != nullptr);
    assert(inst->getRole() == "Instructor");

    // Ders yokken ve kredi baslangicinda beklenen durum
    assert(dept.findCourse(999) == nullptr);
    assert(dept.totalCredits(1004) == 0);

    okUser->printProperties();
    inst->printProperties();
}

int main() {
    Department dept("Bilgisayar Muhendisligi");

    // En az 2 ogretim elemani
    Instructor* h1 = new Instructor(201, "Ahmet Yilmaz", "ayilmaz", "1234", "Dr.");
    Instructor* h2 = new Instructor(202, "Elif Kaya", "ekaya", "1234", "Doc. Dr.");

    // En az 5 ogrenci (grup uyeleri + 1 ornek ogrenci)
    Student* s1 = new Student(1001, "Nisanur Kaya", "nkaya", "12345", 30);
    Student* s2 = new Student(1002, "Nezahat Cetin", "ncetin", "12345", 30);
    Student* s3 = new Student(1003, "Esila Ezgisu Bektas", "ebektas", "12345", 30);
    Student* s4 = new Student(1004, "Zehra Sodaci", "zsodaci", "12345", 30);
    Student* s5 = new Student(1005, "Ali Kaya", "akaya", "12345", 30);

    dept.addUser(h1);
    dept.addUser(h2);
    dept.addUser(s1);
    dept.addUser(s2);
    dept.addUser(s3);
    dept.addUser(s4);
    dept.addUser(s5);

    TestZehra(dept);

    // 4 ders ve her derse en az 3 degerlendirme Course sinifi birlesince eklenecek
    Menu anaMenu("Ana Menu");
    anaMenu.run(dept);

    delete h1;
    delete h2;
    delete s1;
    delete s2;
    delete s3;
    delete s4;
    delete s5;

    return 0;
}
