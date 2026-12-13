#include "report_service.h"
#include "data_storage.h"
#include "student.h"
#include "teacher.h"
#include "subject.h"
#include "group.h"
#include "student_report.h"
#include "group_report.h"
#include "subject_report.h"
#include "my_exception.h"
#include <vector>

ReportService::ReportService(DataStorage* storage) : storage(storage) {
    if (storage == nullptr) {
        throw MyException("DataStorage не может быть пустым");
    }
}

std::unique_ptr<StudentReport> ReportService::createStudentReport(unsigned int studentId) const {
    Student* student = storage->findStudentById(studentId);
    if (student == nullptr) {
        throw MyException("Студент с ID " + std::to_string(studentId) + " не найден");
    }

    std::vector<Subject*> subjects;
    for (const auto& subjectPtr : storage->getAllSubjects()) {
        subjects.push_back(subjectPtr.get());
    }

    if (subjects.empty()) {
        throw MyException("В системе нет предметов для создания отчёта");
    }

    std::string title = "Отчёт об успеваемости студента: " + student->getFullName();

    return std::make_unique<StudentReport>(student, subjects, title);
}

std::unique_ptr<GroupReport> ReportService::createGroupReport(const std::string& groupNumber) const {
    Group* group = storage->findGroupByNumber(groupNumber);
    if (group == nullptr) {
        throw MyException("Группа '" + groupNumber + "' не найдена");
    }

    std::vector<Subject*> subjects;
    for (const auto& subjectPtr : storage->getAllSubjects()) {
        subjects.push_back(subjectPtr.get());
    }

    if (subjects.empty()) {
        throw MyException("В системе нет предметов для создания отчёта");
    }

    std::string title = "Отчёт об успеваемости группы: " + groupNumber;

    return std::make_unique<GroupReport>(group, subjects, title);
}

std::unique_ptr<SubjectReport> ReportService::createSubjectReport(unsigned int subjectId) const {
    Subject* subject = storage->findSubjectById(subjectId);
    if (subject == nullptr) {
        throw MyException("Предмет с ID " + std::to_string(subjectId) + " не найден");
    }

    std::vector<Group*> groups;
    for (const auto& groupPtr : storage->getAllGroups()) {
        groups.push_back(groupPtr.get());
    }

    if (groups.empty()) {
        throw MyException("В системе нет групп для создания отчёта");
    }

    std::string title = "Отчёт об успеваемости по предмету: " + subject->getName();

    return std::make_unique<SubjectReport>(subject, groups, title);
}