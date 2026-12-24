/*
 * Yazar: Zehra Sodaci
 * Tarih: 24.12.2026
 * Aciklama: Instructor sinifi metotlari.
 */
#include "Instructor.h"
#include "Department.h"
#include <iostream>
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
        cout << "1. Derslerimi goster\n";
        cout << "2. Degerlendirme ekle\n";
        cout << "3. Notlandirma politikasini degistir\n";
        cout << "4. Not girisini baslat\n";
        cout << "5. Not gir\n";
        cout << "6. Notlari kesinlestir\n";
        cout << "7. Not listesini goster\n";
        cout << "8. Oturumu kapat\n";
        cout << "Seciminiz: ";
        cin >> secim;

        // Seceneklerin Course uzerindeki cagrilari 3. uyenin kodu birlesince eklenecek
    } while (secim != 8);
}
