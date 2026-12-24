/*
 * Yazar: Zehra Sodaci
 * Tarih: 24.12.2026
 * Aciklama: Ana menu sinifi.
 */
#ifndef MENU_H
#define MENU_H

#include <string>
using namespace std;

class Department;

class Menu {
private:
    string title;

public:
    Menu(const string& title);
    void run(Department& dept);
};

#endif
