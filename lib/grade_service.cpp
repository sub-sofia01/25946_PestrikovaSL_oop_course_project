#include "grade_service.h"
#include "data_storage.h"
#include "student.h"
#include "subject.h"
#include "grade.h"
#include "person.h"

#include <algorithm>
#include <ctime>

Student* GradeService::validateStudent(unsigned int studentId) const {
    Student* student = storage->findStudentById(studentId);
    if (student == nullptr) {
        throw MyException("Студент с ID " + std::to_string(studentId) + " не найден");
    }
    return student;
}
Subject* GradeService::validateSubject(unsigned int subjectId) const {
    Subject* subject = storage->findSubjectById(subjectId);
    if (subject == nullptr) {
        throw MyException("Предмет с ID " + std::to_string(subjectId) + " не найден");
    }
    return subject;
}
bool GradeService::hasDuplicateGrade(unsigned int studentId, unsigned int subjectId, std::time_t date) const {
    Subject* subject = storage->findSubjectById(subjectId);
    if (subject == nullptr) {
        return false;
    }

    std::vector<Grade*> grades = subject->getGradesForStudent(studentId);

    for (const Grade* grade : grades) {
        if (grade->getDate() == date) {
            return true;
        }
    }

    return false;
}

GradeService::GradeService(DataStorage* storage) : storage(storage) {
    if (storage == nullptr) {
        throw MyException("DataStorage не может быть пустым");
    }
}

void GradeService::addGrade(unsigned int studentId, unsigned int subjectId, std::unique_ptr<Grade> grade) {
    Subject* subject = validateSubject(subjectId);

    if (!grade) {
        throw MyException("Оценка не может быть пустой");
    }
    if (grade->getStudentId() != studentId) {
        throw MyException("ID студента в оценке не совпадает с указанным");
    }
    if (grade->getSubjectId() != subjectId) {
        throw MyException("ID предмета в оценке не совпадает с указанным");
    }
    if (hasDuplicateGrade(studentId, subjectId, grade->getDate())) {
        throw MyException("Оценка на эту дату уже существует");
    }

    subject->addGrade(std::move(grade));
}
void GradeService::removeGrade(unsigned int subjectId, size_t gradeIndex) {
    Subject* subject = validateSubject(subjectId);
    const auto& grades = subject->getGrades();

    if (gradeIndex >= grades.size()) {
        throw MyException("Индекс оценки вне диапазона");
    }

    subject->removeGrade(gradeIndex);
}
std::vector<Grade*> GradeService::getStudentGrades(unsigned int studentId, unsigned int subjectId) const {
    validateStudent(studentId);
    Subject* subject = validateSubject(subjectId);

    return subject->getGradesForStudent(studentId);
}
double GradeService::calculateStudentAverage(unsigned int studentId, unsigned int subjectId) const {
    validateStudent(studentId);
    Subject* subject = validateSubject(subjectId);
    std::vector<Grade*> grades = subject->getGradesForStudent(studentId);

    if (grades.empty()) {
        return 0.0;
    }

    double sum = 0.0;
    for (const Grade* grade : grades) {
        sum += grade->getNumericValue();
    }

    return sum / grades.size();
}
double GradeService::calculateStudentGPA(unsigned int studentId) const {
    validateStudent(studentId);
    const auto& allSubjects = storage->getAllSubjects();

    double totalSum = 0.0;
    int subjectsCount = 0;

    for (const auto& subjectPtr : allSubjects) {
        std::vector<Grade*> grades = subjectPtr->getGradesForStudent(studentId);

        if (!grades.empty()) {
            double subjectSum = 0.0;
            for (const Grade* grade : grades) {
                subjectSum += grade->getNumericValue();
            }
            double subjectAvg = subjectSum / grades.size();
            totalSum += subjectAvg;
            subjectsCount++;
        }
    }

    return subjectsCount > 0 ? totalSum / subjectsCount : 0.0;
}