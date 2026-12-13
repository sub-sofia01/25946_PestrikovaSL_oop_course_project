#include "group_report.h"
#include "student.h"
#include "subject.h"
#include "grade.h"
#include "group.h"
#include "my_exception.h"
#include <iostream>
#include <fstream>
#include <QDebug>

GroupReport::GroupReport(Group* group, const std::vector<Subject*>& subjects, const std::string& title) 
                        : Report(title, std::time(nullptr)),
                        generalAvgPoint(0.0), successPercent(0.0), totalStudents(0) {
    if (group == nullptr) {
        throw MyException("Группа не может быть пустая");
    }
    this->group = group;

    if (subjects.empty()) {
        throw MyException("Список предметов не может быть пустым");
    }
    this->subjects = subjects;
}

double GroupReport::calculateGeneralAvgPoint() const {
    double sum = 0.0;
    int count = 0;

    for (const std::pair<Student*, double>& pair : studentAverages) {
        if (pair.second > 0.0) {
            sum += pair.second;
            count++;
        }
    }

    return count > 0 ? sum / count : 0.0;
}
double GroupReport::calculateSuccessPercent() const {
    int total = 0;
    int count = 0;

    for (const auto& pair : studentAverages) {
        if (pair.second > 0.0) {
            total++;
            if (pair.second >= 3.0) {
                count++;
            }
        }
    }
    return total > 0 ? (static_cast<double>(count) / total) * 100.0 : 0.0;
}
size_t GroupReport::cntTotalStudents() const {
    return group->getSize();
}
std::map<Subject*, double> GroupReport::calculateSubjectAverages() const {
    std::map<Subject*, double> result;
    std::vector<Student*> students = group->getStudents();

    for (Subject* subject : subjects) {
        double sum = 0.0;
        unsigned int count = 0;
        for (Student* student : students) {
            double avg = getStudentAvgInSubject(student, subject);
            if (avg > 0.0) {
                sum += avg;
                count++;
            }
        }

        double subjectAvg = count != 0 ? sum / count : 0.0;
        result[subject] = subjectAvg;
    }

    return result;
}
std::map<Student*, double> GroupReport::calculateStudentAverages() const {
    std::map<Student*, double> result;
    std::vector<Student*> students = group->getStudents();

    for (Student* student : students) {
        double sum = 0.0;
        unsigned int count = 0;
        for (Subject* subject : subjects) {
            double avg = getStudentAvgInSubject(student, subject);
            if (avg > 0.0) {
                sum += avg;
                count++;
            }
        }

        double studentAvg = count != 0 ? sum / count : 0.0;
        result[student] = studentAvg;
    }

    return result;
}
std::map<Student*, std::vector<Subject*>> GroupReport::findDebtors() const {
    std::map<Student*, std::vector<Subject*>> result;
    std::vector<Student*> students = group->getStudents();

    for (Student* student : students) {
        double sum = 0.0;
        unsigned int count = 0;
        for (Subject* subject : subjects) {
            double avgSubject = getStudentAvgInSubject(student, subject);
            if(avgSubject > 0.0 && avgSubject < 3.0) {
                result[student].push_back(subject);
            }
        }
    }

    return result;
}
double GroupReport::getStudentAvgInSubject(Student* student, Subject* subject) const {
    std::vector<Grade*> grades = subject->getGradesForStudent(student->getId());
    
    if (grades.empty()) {
        return 0.0;
    }
    
    double sum = 0.0;
    for (const auto& grade : grades) {
        sum += grade->getNumericValue();
    }
    
    return sum / grades.size();
}
void GroupReport::generate() {

    totalStudents = cntTotalStudents();
    studentAverages = calculateStudentAverages();
    subjectAverages = calculateSubjectAverages();
    generalAvgPoint = calculateGeneralAvgPoint();
    successPercent = calculateSuccessPercent();
    debtors = findDebtors();
}
QString GroupReport::getReportText() const {
    QString text;
    
    text += QString::fromStdString(getTitle()) + "\n";
    text += "Дата: " + QString::fromStdString(getDisplayTime()) + "\n\n";

    text += "Всего человек: " + QString::number(getTotalStudents()) + "\n";
    text += "Общий средний балл: " + QString::number(getGeneralAvgPoint(), 'f', 2) + "\n";
    text += "Процент успевающих студентов: " + QString::number(getSuccessPercent(), 'f', 2) + "%\n\n";
    
    text += "Средний балл по каждому предмету:\n";
    for (const auto& pair : subjectAverages) {
        text += " - " + QString::fromStdString(pair.first->getName()) + ": " + QString::number(pair.second, 'f', 2) + "\n";
    }

    text += "\nСредний балл каждого студента:\n";
    int pos = 0;
    for (const auto& pair : studentAverages) {
        text += " " + QString::number(++pos) + ". " + QString::fromStdString(pair.first->getFullName()) + 
                ": " + QString::number(pair.second, 'f', 2) + "\n";
    }

    if (debtors.empty()) {
        text += "\nПо предметам нет должников.\n";
    }
    else {
        text += "\nДолжники:\n";
        pos = 0;
        for (const std::pair<Student*, std::vector<Subject*>>& pair : debtors) {
            text += " " + QString::number(++pos) + ". " + QString::fromStdString(pair.first->getFullName()) + "\n";
            
            text += "  Предметы: ";
            for (size_t i = 0; i < pair.second.size(); ++i) {
                text += QString::fromStdString(pair.second[i]->getName());
                if (i < pair.second.size() - 1) {
                    text += ", ";
                }
            }
            text += ".\n";
        }
    }
    
    return text;
}

ReportType GroupReport::getReportType() const {
    return ReportType::GroupReport;
}

double GroupReport::getGeneralAvgPoint() const {
    return generalAvgPoint;
}
double GroupReport::getSuccessPercent() const {
    return successPercent;
}
size_t GroupReport::getTotalStudents() const {
    return totalStudents;
}
const std::map<Subject*, double>& GroupReport::getSubjectAverages() const {
    return subjectAverages;
}
const std::map<Student*, double>& GroupReport::getStudentAverages() const {
    return studentAverages;
}
const std::map<Student*, std::vector<Subject*>>& GroupReport::getDebtors() const {
    return debtors;
}