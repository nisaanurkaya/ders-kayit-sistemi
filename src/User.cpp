/*
 * Yazar: Zehra Sodaci
 * Tarih: 24.12.2026
 * Aciklama: User sinifi metotlari.
 */
#include "User.h"
using namespace std;

User::User(int userID, const string& name,
           const string& username, const string& password)
    : userID(userID), name(name), username(username), password(password) {}

int User::getID() const {
    return userID;
}

bool User::checkAccount(const string& user, const string& pass) const {
    // Kullanici adi ve sifre kontrolu
    return (username == user && password == pass);
}
