/*
 * Yazar: Zehra Sodaci
 * Tarih: 25.12.2026
 * Aciklama: Instructor sinifi metotlari.
 */
#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
using namespace std;

namespace {
    void ekraniTemizle() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    void ekranTemizleVeBekle() {
        cout << "\nDevam etmek icin Enter'a basin...";
        cin.ignore(10000, '\n');
        cin.get();
        ekraniTemizle();
    }
}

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
        cout << "2. Not girisini baslat\n";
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
            ekraniTemizle();
            const vector<Course*>& dersler = dept.getCourses();
            if (dersler.empty()) {
                cout << "Kayitli ders bulunamadi.\n";
            } else {
                for (Course* c : dersler) {
                    if (c != nullptr) {
                        c->printProperties();
                        cout << "-----------------\n";
                    }
                }
            }
            ekranTemizleVeBekle();
        } else if (secim == 2) {
            int courseID = 0;
            cout << "Ders ID: ";
            cin >> courseID;
            Course* c = dept.findCourse(courseID);
            if (c != nullptr) {
                try {
                    c->startGrading();
                    cout << "Not girisi baslatildi.\n";
                    ekranTemizleVeBekle();
                } catch (const exception& e) {
                    cout << "Islem basarisiz: " << e.what() << endl;
                }
            }
        } else if (secim == 3) {
            int courseID = 0, studentID = 0, sira = 0;
            double score = 0.0;
            cout << "Ders ID: ";
            cin >> courseID;
            Course* c = dept.findCourse(courseID);
            if (c != nullptr) {
                size_t adet = c->getAssessmentCount();
                if (adet == 0) {
                    cout << "Bu ders icin tanimli notlandirma bulunmamaktadir.\n";
                    ekranTemizleVeBekle();
                    continue;
                }

                cout << "\nDersin notlandirma kalemleri:\n";
                for (size_t i = 0; i < adet; ++i) {
                    cout << "  " << (i + 1) << " - " << c->getAssessmentName(i) << "\n";
                }

                cout << "\nOgrenci ID: ";
                cin >> studentID;
                cout << "Notlandirma secimi (1-" << adet << "): ";
                cin >> sira;
                cout << "Not: ";
                cin >> score;

                if (cin.fail() || sira < 1 || static_cast<size_t>(sira) > adet) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Gecersiz deger veya sira secimi.\n";
                    continue;
                }

                try {
                    c->enterScore(studentID, sira - 1, score);
                    cout << "Notlar basariyla girildi.\n";
                    ekranTemizleVeBekle();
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
                    ekranTemizleVeBekle();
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
                ekranTemizleVeBekle();
            }
        } else if (secim == 6) {
            cout << "Oturum kapatiliyor.\n";
        } else {
            cout << "Gecersiz secim.\n";
        }
    } while (secim != 6);
}
