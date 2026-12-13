#include "journal.h"
#include "data_storage.h"
#include "database_manager.h"
#include "grade_service.h"
#include "report_service.h"

#include "student.h"
#include "teacher.h"
#include "subject.h"
#include "group.h"
#include "grade.h"

#include "student_report.h"
#include "group_report.h"
#include "subject_report.h"

#include <QDebug>

Journal::Journal(const std::string& dbPath) {
    storage = std::make_unique<DataStorage>();
    dbManager = std::make_unique<DatabaseManager>(QString::fromStdString(dbPath));
    gradeService = std::make_unique<GradeService>(storage.get());
    reportService = std::make_unique<ReportService>(storage.get());

    dbManager->initialize();
}

// Сохранение и загрузка
void Journal::saveToDatabase() {
    dbManager->clearAll();

    std::vector<Student*> studentsPtrs = getAllStudents();
    dbManager->saveStudents(studentsPtrs);

    std::vector<Teacher*> teachersPtrs = getAllTeachers();
    dbManager->saveTeachers(teachersPtrs);

    std::vector<Group*> groupsPtrs = getAllGroups();
    dbManager->saveGroups(groupsPtrs);

    std::vector<Subject*> subjectsPtrs = getAllSubjects();
    dbManager->saveSubjects(subjectsPtrs);
    dbManager->saveGrades(subjectsPtrs);
}

void Journal::loadFromDatabase() {
    storage->clear();

    auto students = dbManager->loadStudents();
    std::vector<Student*> studentsPtrs;
    for (const auto& s : students) {
        studentsPtrs.push_back(s.get());
    }
    auto teachers = dbManager->loadTeachers();
    std::vector<Teacher*> teachersPtrs;
    for (const auto& t : teachers) {
        teachersPtrs.push_back(t.get());
    }
    auto groups = dbManager->loadGroups(studentsPtrs);
    auto subjects = dbManager->loadSubjects(teachersPtrs);

    std::vector<Subject*> subjectsPtrs;
    for (const auto& s : subjects) {
        subjectsPtrs.push_back(s.get());
    }

    dbManager->loadGrades(subjectsPtrs);

    for (auto& s : students) {
        storage->addStudent(std::move(s));
    }
    for (auto& t : teachers) {
        storage->addTeacher(std::move(t));
    }
    for (auto& g : groups) {
        storage->addGroup(std::move(g));
    }
    for (auto& s : subjects) {
        storage->addSubject(std::move(s));
    }
}

// Студенты
void Journal::addStudent(std::unique_ptr<Student> student) {
    storage->addStudent(std::move(student));
}

Student* Journal::findStudentById(unsigned int id) const {
    return storage->findStudentById(id);
}

std::vector<Student*> Journal::findStudentsByGroup(const std::string& groupNumber) const {
    return storage->findStudentsByGroup(groupNumber);
}

void Journal::removeStudent(unsigned int id) {
    storage->removeStudent(id);
}

std::vector<Student*> Journal::getAllStudents() const {
    std::vector<Student*> result;
    for (const auto& s : storage->getAllStudents()) {
        result.push_back(s.get());
    }
    return result;
}

void Journal::addStudentWithGroup(std::unique_ptr<Student> student, const std::string& groupNumber) {
    Student* studentPtr = student.get();
    storage->addStudent(std::move(student));

    Group* group = storage->findGroupByNumber(groupNumber);
    if (group != nullptr) {
        group->addStudent(studentPtr);
    }
}

void Journal::removeStudentWithGroup(unsigned int studentId) {
    Student* student = storage->findStudentById(studentId);
    if (student == nullptr) {
        throw MyException("Студент с ID " + std::to_string(studentId) + " не найден");
    }

    std::string groupNumber = student->getGroupNumber();
    Group* group = storage->findGroupByNumber(groupNumber);

    if (group != nullptr) {
        group->removeStudent(student);
    }

    storage->removeStudent(studentId);
}

void Journal::updateStudent(unsigned int studentId, const std::string& firstName, const std::string& lastName,
                        const std::string& middleName, const std::string& phone, const std::string& email,
                        const std::string& groupNumber) {
    Student* student = storage->findStudentById(studentId);
    if (student == nullptr) {
        throw MyException("Студент с ID " + std::to_string(studentId) + " не найден");
    }

    std::string oldGroupNumber = student->getGroupNumber();

    student->setFirstName(firstName);
    student->setLastName(lastName);
    student->setMiddleName(middleName);
    student->setPhoneNumber(phone);
    student->setEmail(email);
    student->setGroupNumber(groupNumber);

    if (oldGroupNumber != groupNumber) {
        Group* oldGroup = storage->findGroupByNumber(oldGroupNumber);
        if (oldGroup != nullptr) {
            oldGroup->removeStudent(student);
        }

        Group* newGroup = storage->findGroupByNumber(groupNumber);
        if (newGroup != nullptr) {
            newGroup->addStudent(student);
        }
    }
}

bool Journal::isStudentEmailUnique(const std::string& email, unsigned int excludeId) const {
    const auto& students = storage->getAllStudents();
    for (const auto& studentPtr : students) {
        Student* student = studentPtr.get();
        if (student->getId() == excludeId) continue;
        if (student->getEmail() == email) {
            return false;
        }
    }
    return true;
}

// Преподаватели
void Journal::addTeacher(std::unique_ptr<Teacher> teacher) {
    storage->addTeacher(std::move(teacher));
}
Teacher* Journal::findTeacherById(unsigned int id) const {
    return storage->findTeacherById(id);
}
void Journal::removeTeacher(unsigned int id) {
    storage->removeTeacher(id);
}
std::vector<Teacher*> Journal::getAllTeachers() const {
    std::vector<Teacher*> result;
    for (const auto& t : storage->getAllTeachers()) {
        result.push_back(t.get());
    }
    return result;
}
void Journal::updateTeacher(unsigned int teacherId, const std::string& firstName, const std::string& lastName,
                        const std::string& middleName, const std::string& phone, const std::string& email,
                        const std::string& department, const std::string& degree, const std::string& title) {
    Teacher* teacher = storage->findTeacherById(teacherId);
    if (!teacher) throw MyException("Преподаватель не найден");

    teacher->setFirstName(firstName);
    teacher->setLastName(lastName);
    teacher->setMiddleName(middleName);
    teacher->setPhoneNumber(phone);
    teacher->setEmail(email);
    teacher->setDepartment(department);
    teacher->setAcademicDegree(degree);
    teacher->setAcademicTitle(title);
}

// Предметы
void Journal::addSubject(std::unique_ptr<Subject> subject) {
    storage->addSubject(std::move(subject));
}
Subject* Journal::findSubjectById(unsigned int id) const {
    return storage->findSubjectById(id);
}
void Journal::removeSubject(unsigned int id) {
    storage->removeSubject(id);
}
std::vector<Subject*> Journal::getAllSubjects() const {
    std::vector<Subject*> result;
    for (const auto& s : storage->getAllSubjects()) {
        result.push_back(s.get());
    }
    return result;
}
void Journal::updateSubject(unsigned int subjectId, const std::string& name, GradeType gradeType,
                           unsigned int hours, unsigned int lectorId) {
    Subject* subject = storage->findSubjectById(subjectId);
    if (subject == nullptr) {
        throw MyException("Предмет с ID " + std::to_string(subjectId) + " не найден");
    }

    subject->setName(name);
    subject->setGradeType(gradeType);
    subject->setHours(hours);

    if (lectorId == 0) {
        subject->setLector(nullptr);
    }
    else {
        Teacher* lector = storage->findTeacherById(lectorId);
        if (lector != nullptr) {
            subject->setLector(lector);
        }
    }
}

// Группы
void Journal::addGroup(std::unique_ptr<Group> group) {
    storage->addGroup(std::move(group));
}
Group* Journal::findGroupByNumber(const std::string& number) const {
    return storage->findGroupByNumber(number);
}
void Journal::removeGroup(const std::string& number) {
    storage->removeGroup(number);
}
std::vector<Group*> Journal::getAllGroups() const {
    std::vector<Group*> result;
    for (const auto& g : storage->getAllGroups()) {
        result.push_back(g.get());
    }
    return result;
}
void Journal::addGroupWithStudents(std::unique_ptr<Group> group) {
    std::string groupNumber = group->getNumber();
    
    Group* groupPtr = group.get();
    storage->addGroup(std::move(group));

    std::vector<Student*> students = storage->findStudentsByGroup(groupNumber);

    for (Student* student : students) {
        groupPtr->addStudent(student);
    }
}
void Journal::updateGroup(const std::string& groupNumber, const std::string& faculty, unsigned int semNumber) {
    Group* group = storage->findGroupByNumber(groupNumber);
    if (!group) throw MyException("Группа не найдена");

    group->setFaculty(faculty);
    group->setSemNumber(semNumber);
}

// Оценки
void Journal::addGrade(unsigned int studentId, unsigned int subjectId,
                       std::unique_ptr<Grade> grade) {
    gradeService->addGrade(studentId, subjectId, std::move(grade));
}
void Journal::removeGrade(unsigned int subjectId, size_t gradeIndex) {
    gradeService->removeGrade(subjectId, gradeIndex);
}
std::vector<Grade*> Journal::getStudentGrades(unsigned int studentId,
                                               unsigned int subjectId) const {
    return gradeService->getStudentGrades(studentId, subjectId);
}
double Journal::calculateStudentAverage(unsigned int studentId,
                                         unsigned int subjectId) const {
    return gradeService->calculateStudentAverage(studentId, subjectId);
}
double Journal::calculateStudentGPA(unsigned int studentId) const {
    return gradeService->calculateStudentGPA(studentId);
}

// Отчёты
std::unique_ptr<StudentReport> Journal::createStudentReport(unsigned int studentId) const {
    return reportService->createStudentReport(studentId);
}
std::unique_ptr<GroupReport> Journal::createGroupReport(const std::string& groupNumber) const {
    return reportService->createGroupReport(groupNumber);
}
std::unique_ptr<SubjectReport> Journal::createSubjectReport(unsigned int subjectId) const {
    return reportService->createSubjectReport(subjectId);
}