/*
 * Yazar: Zehra Sodaci
 * Tarih: 24.12.2026
 * Aciklama: Student sinifi metotlari.
 */
#include "Student.h"
#include "Department.h"
#include <iostream>
using namespace std;

Student::Student(int userID, const string& name,
                 const string& username, const string& password,
                 int maxCredits)
    : User(userID, name, username, password), maxCredits(maxCredits) {}

int Student::getMaxCredits() const {
    return maxCredits;
}

string Student::getRole() const {
    return "Student";
}

void Student::printProperties() const {
    cout << "ID: " << userID
         << " | Ad: " << name
         << " | Rol: " << getRole()
         << " | Max Kredi: " << maxCredits << endl;
}

void Student::showMenu(Department& dept) {
    int secim = 0;
    do {
        cout << "\n--- Ogrenci Menusu ---\n";
        cout << "1. Dersleri listele\n";
        cout << "2. Derse kaydol\n";
        cout << "3. Dersi birak\n";
        cout << "4. Derslerimi ve notlarimi goster\n";
        cout << "5. Oturumu kapat\n";
        cout << "Seciminiz: ";
        cin >> secim;

        if (secim == 2) {
            int courseID;
            cout << "Ders ID: ";
            cin >> courseID;
            // dept.enroll(this, courseID); // Course birlesince acilacak
        }
        // Diger secenekler Course sinifi eklendikten sonra baglanacak
    } while (secim != 5);
}
