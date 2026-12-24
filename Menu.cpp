/*
 * Yazar: Zehra Sodaci
 * Tarih: 24.12.2026
 * Aciklama: Ana menu metotlari.
 */
#include "Menu.h"
#include "Department.h"
#include "User.h"
#include <iostream>
using namespace std;

Menu::Menu(const string& title) : title(title) {}

void Menu::run(Department& dept) {
    int secim = 0;

    do {
        cout << "\n=== " << title << " ===\n";
        cout << "1. Giris yap\n";
        cout << "2. Dersleri listele\n";
        cout << "3. Cikis\n";
        cout << "Seciminiz: ";
        cin >> secim;

        if (secim == 1) {
            string kullaniciAdi, sifre;
            cout << "Kullanici adini giriniz: ";
            cin >> kullaniciAdi;
            cout << "Sifreyi giriniz: ";
            cin >> sifre;

            User* aktifKullanici = dept.login(kullaniciAdi, sifre);
            if (aktifKullanici != nullptr) {
                cout << "Hos geldiniz, " << aktifKullanici->getRole() << endl;
                aktifKullanici->showMenu(dept);
            }
        } else if (secim == 2) {
            // Ders listesi Course sinifi birlesince baglanacak
            cout << "Ders listesi henuz baglanmadi.\n";
        } else if (secim == 3) {
            cout << "Cikis yapiliyor.\n";
        } else {
            cout << "Gecersiz secim.\n";
        }
    } while (secim != 3);
}
