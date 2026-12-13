#include "student_report.h"
#include "student.h"
#include "subject.h"
#include "grade.h"
#include "my_exception.h"
#include <iostream>
#include <fstream>
#include <QDebug>

class Grade;

StudentReport::StudentReport(Student* student, const std::vector<Subject*>& subjects, const std::string& title)
                            : Report(title, std::time(nullptr)), generalAvgPoint(0.0) {
    if (student == nullptr) {
        throw MyException("Студент не может быть пустым");
    }
    this->student = student;

    if (subjects.empty()) {
        throw MyException("Список предметов не может быть пустым");
    }
    this->subjects = subjects;
}

double StudentReport::calculateGeneralAvgPoint() const {
    double res = 0.0;
    if (averages.empty()) {
        return res;
    }

    for (const std::pair<Subject*, double>& pair : averages) {
        res += pair.second;
    }

    return res / averages.size();
}
std::vector<Subject*> StudentReport::findDebts() const {
    std::vector<Subject*> debts;

    for (const std::pair<Subject*, double>& pair : averages) {
        if(pair.second > 0.0 && pair.second < 3.0) {
            debts.push_back(pair.first);
        }
    }

    

    return debts;
}
std::map<Subject*, double> StudentReport::calculateAverages() const {
    std::map<Subject*, double> averages;

    for (Subject* subject : subjects) {
        std::vector<Grade*> grades = subject->getGradesForStudent(student->getId());

        double sum = 0.0;
        if (grades.empty()) {
            averages[subject] = sum;
            continue;
        }

        for (Grade* grade : grades) {
            sum += grade->getNumericValue();
        }

        double res = sum / grades.size();
        averages[subject] = res;
    }
    return averages;
}
void StudentReport::generate() {
    averages = calculateAverages();
    generalAvgPoint = calculateGeneralAvgPoint();
    debts = findDebts();
}

QString StudentReport::getReportText() const {
    QString text;
    
    text += QString::fromStdString(getTitle()) + "\n\n";
    text += "Дата: " + QString::fromStdString(getDisplayTime()) + "\n";
    text += "Группа: " + QString::fromStdString(student->getGroupNumber()) + "\n\n";

    text += "Общий средний балл: " + QString::number(getGeneralAvgPoint()) + "\n\n";
    
    text += "Средний балл по каждому предмету:\n";
    for (const auto& pair : averages) {
        text += " - " + QString::fromStdString(pair.first->getName()) + ": " + QString::number(pair.second, 'f', 2) + "\n";
    }

    text += "\n";
    if (debts.empty()) {
        text += "Нет задолженностей по предметам.\n";
    }
    else {
        text += "Задолженность по предметам:\n";
        for (const auto& debt : debts) {
            text += " - " + QString::fromStdString(debt->getName()) + "\n";
        }
    }
    
    return text;
}

ReportType StudentReport::getReportType() const  {
    return ReportType::StudentReport;
}

double StudentReport::getGeneralAvgPoint() const {
    return generalAvgPoint;
}
const std::vector<Subject*>& StudentReport::getDebts() const {
    return debts;
}
const std::map<Subject*, double>& StudentReport::getAverages() const {
    return averages;
}