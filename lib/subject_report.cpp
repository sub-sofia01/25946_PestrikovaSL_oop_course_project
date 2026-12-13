#include "subject_report.h"
#include "student.h"
#include "teacher.h"
#include "subject.h"
#include "grade.h"
#include "group.h"
#include "my_exception.h"
#include<iostream>
#include <fstream>
#include <QDebug>

SubjectReport::SubjectReport(Subject* subject, const std::vector<Group*>& groups, const std::string& title)
                : Report(title, std::time(nullptr)), subject(subject),
                groups(groups), avgGrade(0.0), cntStudents(0) {
    if (subject == nullptr) {
        throw MyException("Предмет не может быть пустым");
    }
    this->subject = subject;
    if (groups.empty()) {
        throw MyException("Список групп не может быть пустым");
    }
    this->groups = groups;
}

double SubjectReport::calculateAvgGrade() const {
    double sum = 0.0;
    int count = 0;
    if (groupsAvg.empty()) {
        return sum;
    }

    for (const std::pair<Group*, double>& pair : groupsAvg) {
        if (pair.second > 0.0) {
            sum += pair.second;
            count++;
        }
    }

    return count > 0 ? sum / count : 0.0;
}
size_t SubjectReport::countStudents() const {
    size_t count = 0;
    for (Group* group : groups) {
        count += group->getSize();
    }
    return count;
}
std::map<Group*, double> SubjectReport::calculateGroupsAvg() const {
    std::map<Group*, double> result;

    for (Group* group : groups) {
        double groupSum = 0.0;
        size_t count = 0;
        std::vector<Student*> students = group->getStudents();

        for (Student* student : students) {
            std::vector<Grade*> grades = subject->getGradesForStudent(student->getId());

            if (!grades.empty()) {
                double studentSum = 0.0;
                for (Grade* grade : grades) {
                    studentSum += grade->getNumericValue();
                }
                groupSum += (studentSum / grades.size());
                count++;
            }
        }

        result[group] = (count > 0) ? (groupSum / count) : 0.0;
    }

    return result;
}
std::map<Group*, double> SubjectReport::findUnderperformingGroups() const {
    std::map<Group*, double> underperforming;
    for (const std::pair<Group*, double>& pair : groupsAvg) {
        if (pair.second > 0.0 && pair.second < 3.0) {
            underperforming[pair.first] = pair.second;
        }
    }

    return underperforming;
}

void SubjectReport::generate() {
    cntStudents = countStudents();
    groupsAvg = calculateGroupsAvg();
    avgGrade = calculateAvgGrade();
    underperformingGroups = findUnderperformingGroups();
}

QString SubjectReport::getReportText() const {
    QString text;
    
    text += QString::fromStdString(getTitle()) + "\n";
    text += "Дата: " + QString::fromStdString(getDisplayTime()) + "\n";
    
    if (subject->getLector() != nullptr) {
        text += "Лектор: " + QString::fromStdString(subject->getLector()->getFullName()) + "\n\n";
    }
    else {
        text += "Лектор: не назначен\n\n";
    }

    text += "Общий средний балл: " + QString::number(getAvgGrade(), 'f', 2) + "\n";
    text += "Число студентов, изучающих предмет: " + QString::number(getCntStudents()) + "\n\n";
    
    text += "Средний балл по группам:\n";
    for (const auto& pair : groupsAvg) {
        text += " - " + QString::fromStdString(pair.first->getNumber()) + ": " + QString::number(pair.second, 'f', 2);
        if (pair.second == 0.0) {
            text += " (нет оценок)";
        }
        text += "\n";
    }

    if (underperformingGroups.empty()) {
        text += "\nНет неуспевающих групп по предмету.\n";
    }
    else {
        text += "\nНеуспевающие группы по предмету:\n";
        for (const auto& pair : underperformingGroups) {
            text += " - " + QString::fromStdString(pair.first->getNumber()) + ": " + QString::number(pair.second, 'f', 2) + "\n";
        }
    }
    
    return text;
}

ReportType SubjectReport::getReportType() const {
    return ReportType::SubjectReport;
}

double SubjectReport::getAvgGrade() const {
    return avgGrade; 
}
size_t SubjectReport::getCntStudents() const {
    return cntStudents;
}
const std::map<Group*, double>& SubjectReport::getGroupsAvg() const {
    return groupsAvg;
}
const std::map<Group*, double>& SubjectReport::getUnderperformingGroups() const {
    return underperformingGroups;
}