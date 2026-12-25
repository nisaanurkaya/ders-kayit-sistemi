/*
 * Yazar: Zehra Sodaci
 * Tarih: 24.12.2026
 * Aciklama: Instructor sinifi metotlari.
 */
#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include <iostream>
#include <stdexcept>
using namespace std;

Instructor::Instructor(int userID, const string& name,
                       const string& username, const string& password,
                       const string& title)
    : User(userID, name, username, password), title(title) {}

string Instructor::getTitle() const {
    return title;
}

string Instructor::getRole() const {
    return "Instructor";
}

void Instructor::printProperties() const {
    cout << "ID: " << userID
         << " | Unvan: " << title
         << " | Ad: " << name
         << " | Rol: " << getRole() << endl;
}

void Instructor::showMenu(Department& dept) {
    int secim = 0;
    do {
        cout << "\n--- Ogretim Elemani Menusu ---\n";
        cout << "1. Dersleri listele\n";
        cout << "2. Not girisi baslat\n";
        cout << "3. Not gir\n";
        cout << "4. Notlari kesinlestir\n";
        cout << "5. Not listesini goster\n";
        cout << "6. Oturumu kapat\n";
        cout << "Seciminiz: ";
        cin >> secim;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Gecersiz giris.\n";
            continue;
        }

        if (secim == 1) {
            for (Course* c : dept.getCourses()) {
                if (c != nullptr) {
                    c->printProperties();
                }
            }
        } else if (secim == 2) {
            int courseID = 0;
            cout << "Ders ID: ";
            cin >> courseID;
            Course* c = dept.findCourse(courseID);
            if (c != nullptr) {
                try {
                    c->startGrading();
                    cout << "Not girisi baslatildi.\n";
                } catch (const exception& e) {
                    cout << "Islem basarisiz: " << e.what() << endl;
                }
            }
        } else if (secim == 3) {
            int courseID = 0, studentID = 0, index = 0;
            double score = 0.0;
            cout << "Ders ID: ";
            cin >> courseID;
            Course* c = dept.findCourse(courseID);
            if (c != nullptr) {
                cout << "Ogrenci ID: ";
                cin >> studentID;
                cout << "Degerlendirme sirasi (0 tabanli): ";
                cin >> index;
                cout << "Not: ";
                cin >> score;
                try {
                    c->enterScore(studentID, index, score);
                    cout << "Not kaydedildi.\n";
                } catch (const exception& e) {
                    cout << "Islem basarisiz: " << e.what() << endl;
                }
            }
        } else if (secim == 4) {
            int courseID = 0;
            cout << "Ders ID: ";
            cin >> courseID;
            Course* c = dept.findCourse(courseID);
            if (c != nullptr) {
                try {
                    c->finalizeGrades();
                    cout << "Notlar kesinlestirildi.\n";
                } catch (const exception& e) {
                    cout << "Islem basarisiz: " << e.what() << endl;
                }
            }
        } else if (secim == 5) {
            int courseID = 0;
            cout << "Ders ID: ";
            cin >> courseID;
            Course* c = dept.findCourse(courseID);
            if (c != nullptr) {
                c->printGradeList();
            }
        }
    } while (secim != 6);
}
