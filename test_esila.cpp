// Yazan: Esila Ezgisu Bektas
// Tarih: 26.12.2026
// Course sinifi icin temel testler

#include "Course.h"
#include "Instructor.h"
#include "Student.h"
#include "Exam.h"
#include "Homework.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"

#include <cassert>
#include <iostream>
#include <stdexcept>

int main() {
    // ornek kullanicilar ve politika
    Instructor hoca(201, "Ahmet Yilmaz", "ayilmaz", "1234", "Dr.");
    Student ogr1(1001, "Ali Kaya", "akaya", "12345", 30);
    Student ogr2(1002, "Ayse Demir", "ademir", "12345", 30);
    Student ogr3(1003, "Mehmet Can", "mcan", "12345", 30);

    LetterGrading harfSistemi;
    Course ders(101, "OOP", 4, 2, &hoca);

    // temel getter ve ogretim elemani kontrolu
    assert(ders.getID() == 101);
    assert(ders.getCredits() == 4);
    assert(ders.getStatus() == CourseStatus::Open);
    assert(ders.isTaughtBy(&hoca) == true);

    // kayit, ayni ogrenciyi tekrar ekleme ve kapasite testi
    ders.enroll(&ogr1);
    assert(ders.hasStudent(1001) == true);

    bool hata = false;
    try {
        ders.enroll(&ogr1);
    } catch (const std::runtime_error&) {
        hata = true;
    }
    assert(hata);

    ders.enroll(&ogr2);

    // kapasite 2 oldugu icin 3. ogrenci reddedilmeli
    hata = false;
    try {
        ders.enroll(&ogr3);
    } catch (const std::runtime_error&) {
        hata = true;
    }
    assert(hata);

    // ders birakma ve geri ekleme
    ders.drop(1002);
    assert(ders.hasStudent(1002) == false);
    ders.enroll(&ogr2);

    // degerlendirme ekleme (toplam agirlik = 100)
    Exam vize("Vize", 30, 0);
    Homework odev("Odev", 20, 10);
    Exam finalSinav("Final", 50, 40);

    ders.addAssessment(&vize);
    ders.addAssessment(&odev);

    // agirlik 100 degilken not girisi baslamamali
    hata = false;
    try {
        ders.startGrading();
    } catch (const std::runtime_error&) {
        hata = true;
    }
    assert(hata);

    ders.addAssessment(&finalSinav);
    ders.setPolicy(&harfSistemi);

    // Open -> Grading gecisi
    ders.startGrading();
    assert(ders.getStatus() == CourseStatus::Grading);

    // not girisi (70, 8, 60 -> 67.00 DC; final 35 -> FF)
    ders.enterScore(1001, 0, 70);
    ders.enterScore(1001, 1, 8);
    ders.enterScore(1001, 2, 60);

    ders.enterScore(1002, 0, 85);
    ders.enterScore(1002, 1, 10);
    ders.enterScore(1002, 2, 35);

    // gecersiz not kontrolu (odev max 10)
    hata = false;
    try {
        ders.enterScore(1001, 1, 15);
    } catch (const std::out_of_range&) {
        hata = true;
    }
    assert(hata);

    // Grading -> Finalized gecisi ve yazdirma
    ders.finalizeGrades();
    assert(ders.getStatus() == CourseStatus::Finalized);

    // Finalized durumunda not degistirilememeli
    hata = false;
    try {
        ders.enterScore(1001, 0, 90);
    } catch (const std::runtime_error&) {
        hata = true;
    }
    assert(hata);

    ders.printProperties();
    ders.printGradeList();
    ders.printStudentGrades(1001);

    std::cout << "\nCourse testleri gecti." << std::endl;
    return 0;
}
