// Yazan: Nisanur Kaya
// Tarih: 24.12.2026
// Assessment class'larinin test programi

#include <iostream>
#include "Exam.h"
#include "Homework.h"
#include "Project.h"

int main() {
    Exam final("Final", 50, 40);
    Homework odev("Odev", 20, 10);
    Project proje("Proje", 30, 10);

    // Exam testleri
    std::cout << "Katki (60): " << final.contribution(60) << "\n";
    std::cout << "60 gecer mi: " << final.isPassing(60) << "\n";
    std::cout << "35 gecer mi: " << final.isPassing(35) << "\n";

    // Homework ve Project testleri
    std::cout << "Odev katki (8): " << odev.contribution(8) << "\n";
    std::cout << "Proje katki (110): " << proje.contribution(110) << "\n";

    // Gecersiz notlar reddedilmeli
    try {
        final.validateScore(120);
    } catch (const std::exception& e) {
        std::cout << "Sinav hatasi: " << e.what() << "\n";
    }

    try {
        odev.validateScore(11);
    } catch (const std::exception& e) {
        std::cout << "Odev hatasi: " << e.what() << "\n";
    }

    return 0;
}
