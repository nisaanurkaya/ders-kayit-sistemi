#include "Assessment.h"
#include "Enrollment.h"
#include "Exam.h"
#include "GradingPolicy.h"
#include "Homework.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Project.h"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
int testCount = 0;
int failureCount = 0;

void check(bool condition, const std::string& testName) {
    ++testCount;

    if (condition) {
        std::cout << "[PASS] " << testName << '\n';
    } else {
        ++failureCount;
        std::cout << "[FAIL] " << testName << '\n';
    }
}
}

void main() {
    LetterGrading letterPolicy;
    PassFailGrading passFailPolicy;

    check(letterPolicy.letterFor(90.0, true) == "AA", "LetterGrading: 90 -> AA");
    check(letterPolicy.letterFor(85.0, true) == "BA", "LetterGrading: 85 -> BA");
    check(letterPolicy.letterFor(80.0, true) == "BB", "LetterGrading: 80 -> BB");
    check(letterPolicy.letterFor(75.0, true) == "CB", "LetterGrading: 75 -> CB");
    check(letterPolicy.letterFor(70.0, true) == "CC", "LetterGrading: 70 -> CC");
    check(letterPolicy.letterFor(65.0, true) == "DC", "LetterGrading: 65 -> DC");
    check(letterPolicy.letterFor(60.0, true) == "DD", "LetterGrading: 60 -> DD");
    check(letterPolicy.letterFor(50.0, true) == "FD", "LetterGrading: 50 -> FD");
    check(letterPolicy.letterFor(49.99, true) == "FF", "LetterGrading: 49.99 -> FF");
    check(letterPolicy.letterFor(95.0, false) == "FF",
          "LetterGrading: passed=false -> FF");

    check(passFailPolicy.letterFor(60.0, true) == "YT",
          "PassFailGrading: 60 ve passed=true -> YT");
    check(passFailPolicy.letterFor(59.99, true) == "YZ",
          "PassFailGrading: 59.99 ve passed=true -> YZ");
    check(passFailPolicy.letterFor(95.0, false) == "YZ",
          "PassFailGrading: passed=false -> YZ");

    GradingPolicy* strategy = &passFailPolicy;
    check(strategy->letterFor(75.0, true) == "YT",
          "Strategy Pattern: GradingPolicy uzerinden YT");

    strategy = &letterPolicy;
    check(strategy->letterFor(75.0, true) == "CB",
          "Strategy Pattern: GradingPolicy uzerinden CB");

    Enrollment enrollment(nullptr);
    Exam exam("Vize", 40.0, 50.0);
    Homework homework("Odev", 20.0, 10.0);
    Project project("Proje", 40.0, 10.0);

    std::vector<Assessment*> assessments = {&exam, &homework, &project};

    enrollment.setScore(0, 90.0);
    enrollment.setScore(1, 8.0);
    enrollment.setScore(2, 100.0);

    double average = enrollment.calculateAverage(assessments);

    check(std::abs(average - 92.0) < 0.0001,
          "Enrollment: Agirlikli ortalama 92.00");
    check(enrollment.getScores().size() == 3,
          "Enrollment: Uc not saklaniyor");
    check(enrollment.getAverage() == 92.0,
          "Enrollment: getAverage 92.00");

    enrollment.setLetterGrade("AA");
    check(enrollment.getLetterGrade() == "AA",
          "Enrollment: Harf notu saklanabiliyor");

    Enrollment missingScores(nullptr);
    missingScores.setScore(0, 100.0);

    check(std::abs(missingScores.calculateAverage(assessments) - 40.0) < 0.0001,
          "Enrollment: Girilmeyen notlar 0 puan olarak kabul ediliyor");

    bool negativeIndexThrows = false;

    try {
        enrollment.setScore(-1, 80.0);
    } catch (const std::out_of_range&) {
        negativeIndexThrows = true;
    }

    check(negativeIndexThrows,
          "Enrollment: Negatif assessment index out_of_range firlatiyor");

    check(std::abs(project.contribution(110.0) - 44.0) < 0.0001,
          "Enrollment: Project bonus limiti uzerinde katkiyi hesapliyor");

    std::cout << "\nToplam: " << testCount
              << ", Basarili: " << testCount - failureCount
              << ", Basarisiz: " << failureCount << '\n';

    return failureCount == 0 ? 0 : 1;
}
