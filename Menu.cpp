/*
- Yazar: Zehra Sodaci
- Tarih: 25.12.2026
- Aciklama: Menu sinifi metotlari.
 */
#include "Menu.h"
#include "Course.h"
#include "Department.h"
#include "User.h"
#include <iostream>
#include <limits>
#include <string>
#include <vector>
using namespace std;

Menu::Menu(const string& title)
    : title(title) {}

    // Hatali giriste cin'i temizler
    //sonraki getline icin satir sonunu '\n' yapar
int Menu::readInt(const string& prompt) {
    int value = -1;
    cout << prompt;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

void Menu::run(Department& dept) {
    while (true) {
        cout << "\n=== " << title << " ===\n";
        cout << "1. Giris Yap\n";
        cout << "2. Dersleri Listele\n";
        cout << "0. Cikis\n";

        int secim = readInt("Seciminiz: ");

        if (secim == 0) {
            cout << "Programdan cikiliyor.\n";
            break;
        }

        if (secim == 1) {
            string username;
            string password;

            // Bosluklu girisleri de alabilmek icin cin yerine getline kullandik
            cout << "Kullanici adi: ";
            getline(cin, username);
            cout << "Sifre: ";
            getline(cin, password);

            User* aktifKullanici = dept.login(username, password);
            if (aktifKullanici == nullptr) {
                cout << "Hatali kullanici adi veya sifre.\n";
                continue;
            }

            cout << "\nHos geldiniz, " << aktifKullanici->getName()
                 << " (" << aktifKullanici->getRole() << ")\n";
            // Polimorfizm ile kullanicinin rolune uygun menu acilir
            aktifKullanici->showMenu(dept);
        } else if (secim == 2) {
            const vector<Course*>& dersler = dept.getCourses();
            if (dersler.empty()) {
                cout << "Tanimli ders bulunamadi.\n";
            } else {
                cout << "\n--- Tum Dersler ---\n";
                for (Course* c : dersler) {
                    if (c != nullptr) {
                        c->printProperties();
                        cout << "-----------------\n";
                    }
                }
            }
        } else {
            cout << "Gecersiz secim.\n";
        }
    }
}
