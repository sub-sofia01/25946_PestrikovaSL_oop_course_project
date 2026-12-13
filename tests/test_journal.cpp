#include <gtest/gtest.h>
#include "lib/journal.h"
#include "lib/student.h"
#include "lib/teacher.h"
#include "lib/subject.h"
#include "lib/group.h"
#include "lib/grade.h"
#include "lib/exam_grade.h"
#include "lib/test_grade.h"
#include "lib/lab_grade.h"
#include "lib/coursework_grade.h"
#include "lib/enums.h"
#include "lib/my_exception.h"

#include <filesystem>

// Вспомогательная функция для создания временного пути к БД
std::string getTempDbPath() {
    return "test_journal_temp.db";
}

class JournalTest : public ::testing::Test {
protected:
    std::unique_ptr<Journal> journal;
    
    void SetUp() override {
        std::filesystem::remove(getTempDbPath());
        journal = std::make_unique<Journal>(getTempDbPath());
    }
    
    void TearDown() override {
        journal.reset();
        std::filesystem::remove(getTempDbPath());
    }
};

TEST_F(JournalTest, AddAndFindStudent) {
    auto student = std::make_unique<Student>("Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", "ИВТ-21-1");
    unsigned int id = student->getId();
    
    journal->addStudent(std::move(student));
    
    Student* found = journal->findStudentById(id);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->getFirstName(), "Иван");
    EXPECT_EQ(found->getEmail(), "ivan@mail.ru");
}

TEST_F(JournalTest, FindStudentByIdNotFound) {
    Student* found = journal->findStudentById(999);
    EXPECT_EQ(found, nullptr);
}

TEST_F(JournalTest, RemoveStudent) {
    auto student = std::make_unique<Student>("Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", "ИВТ-21-1");
    unsigned int id = student->getId();
    
    journal->addStudent(std::move(student));
    journal->removeStudent(id);
    
    Student* found = journal->findStudentById(id);
    EXPECT_EQ(found, nullptr);
}

TEST_F(JournalTest, GetAllStudents) {
    journal->addStudent(std::make_unique<Student>("Иван", "Иванов", "", "+7999123456", "ivan1@mail.ru", "ИВТ-21-1"));
    journal->addStudent(std::make_unique<Student>("Пётр", "Петров", "", "+7999123457", "petr@mail.ru", "ИВТ-21-1"));
    
    auto students = journal->getAllStudents();
    EXPECT_EQ(students.size(), 2u);
}

TEST_F(JournalTest, AddStudentWithGroup) {
    auto group = std::make_unique<Group>("ИВТ-21-1", "Информатика", 3);
    journal->addGroup(std::move(group));
    
    auto student = std::make_unique<Student>("Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", "ИВТ-21-1");
    journal->addStudentWithGroup(std::move(student), "ИВТ-21-1");
    
    Group* g = journal->findGroupByNumber("ИВТ-21-1");
    ASSERT_NE(g, nullptr);
    EXPECT_EQ(g->getSize(), 1u);
}

TEST_F(JournalTest, EmailUniqueness) {
    journal->addStudent(std::make_unique<Student>("Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", "ИВТ-21-1"));
    
    EXPECT_FALSE(journal->isStudentEmailUnique("ivan@mail.ru"));
    EXPECT_TRUE(journal->isStudentEmailUnique("petr@mail.ru"));
}

TEST_F(JournalTest, EmailUniquenessExcludeId) {
    auto student = std::make_unique<Student>("Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", "ИВТ-21-1");
    unsigned int id = student->getId();
    journal->addStudent(std::move(student));
    
    EXPECT_TRUE(journal->isStudentEmailUnique("ivan@mail.ru", id));
}

TEST_F(JournalTest, UpdateStudent) {
    auto student = std::make_unique<Student>("Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", "ИВТ-21-1");
    unsigned int id = student->getId();
    journal->addStudent(std::move(student));
    
    journal->updateStudent(id, "Пётр", "Петров", "", "+7999123457", "petr@mail.ru", "ИВТ-21-1");
    
    Student* updated = journal->findStudentById(id);
    ASSERT_NE(updated, nullptr);
    EXPECT_EQ(updated->getFirstName(), "Пётр");
    EXPECT_EQ(updated->getEmail(), "petr@mail.ru");
}

TEST_F(JournalTest, AddAndFindTeacher) {
    auto teacher = std::make_unique<Teacher>("Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", "Кафедра", "к. т. н.", "доцент");
    unsigned int id = teacher->getId();
    
    journal->addTeacher(std::move(teacher));
    
    Teacher* found = journal->findTeacherById(id);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->getFirstName(), "Иван");
}

TEST_F(JournalTest, RemoveTeacher) {
    auto teacher = std::make_unique<Teacher>("Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", "Кафедра", "к. т. н.", "доцент");
    unsigned int id = teacher->getId();
    
    journal->addTeacher(std::move(teacher));
    journal->removeTeacher(id);
    
    Teacher* found = journal->findTeacherById(id);
    EXPECT_EQ(found, nullptr);
}

TEST_F(JournalTest, UpdateTeacher) {
    auto teacher = std::make_unique<Teacher>("Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", "Кафедра", "к. т. н.", "доцент");
    unsigned int id = teacher->getId();
    journal->addTeacher(std::move(teacher));
    
    journal->updateTeacher(id, "Пётр", "Петров", "", "+7999123457", "petr@mail.ru", "Новая кафедра", "д. т. н.", "профессор");
    
    Teacher* updated = journal->findTeacherById(id);
    ASSERT_NE(updated, nullptr);
    EXPECT_EQ(updated->getFirstName(), "Пётр");
    EXPECT_EQ(updated->getDepartment(), "Новая кафедра");
    EXPECT_EQ(updated->getAcademicDegree(), "д. т. н.");
    EXPECT_EQ(updated->getAcademicTitle(), "профессор");
}

TEST_F(JournalTest, AddAndFindSubject) {
    auto subject = std::make_unique<Subject>("Математика", GradeType::EXAM, 100);
    unsigned int id = subject->getId();
    
    journal->addSubject(std::move(subject));
    
    Subject* found = journal->findSubjectById(id);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->getName(), "Математика");
}

TEST_F(JournalTest, RemoveSubject) {
    auto subject = std::make_unique<Subject>("Математика", GradeType::EXAM, 100);
    unsigned int id = subject->getId();
    
    journal->addSubject(std::move(subject));
    journal->removeSubject(id);
    
    Subject* found = journal->findSubjectById(id);
    EXPECT_EQ(found, nullptr);
}

TEST_F(JournalTest, UpdateSubject) {
    auto teacher = std::make_unique<Teacher>("Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", "Кафедра", "к. т. н.", "доцент");
    unsigned int teacherId = teacher->getId();
    journal->addTeacher(std::move(teacher));
    
    auto subject = std::make_unique<Subject>("Математика", GradeType::EXAM, 100);
    unsigned int subjectId = subject->getId();
    journal->addSubject(std::move(subject));
    
    journal->updateSubject(subjectId, "Физика", GradeType::TEST, 50, teacherId);
    
    Subject* updated = journal->findSubjectById(subjectId);
    ASSERT_NE(updated, nullptr);
    EXPECT_EQ(updated->getName(), "Физика");
    EXPECT_EQ(updated->getGradeType(), GradeType::TEST);
    EXPECT_EQ(updated->getHours(), 50u);
    EXPECT_NE(updated->getLector(), nullptr);
}


TEST_F(JournalTest, AddAndFindGroup) {
    auto group = std::make_unique<Group>("ИВТ-21-1", "Информатика", 3);
    journal->addGroup(std::move(group));
    
    Group* found = journal->findGroupByNumber("ИВТ-21-1");
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->getFaculty(), "Информатика");
}

TEST_F(JournalTest, RemoveGroup) {
    auto group = std::make_unique<Group>("ИВТ-21-1", "Информатика", 3);
    journal->addGroup(std::move(group));
    journal->removeGroup("ИВТ-21-1");
    
    Group* found = journal->findGroupByNumber("ИВТ-21-1");
    EXPECT_EQ(found, nullptr);
}

TEST_F(JournalTest, AddGroupWithStudents) {
    journal->addStudent(std::make_unique<Student>("Иван", "Иванов", "", "+7999123456", "ivan1@mail.ru", "ИВТ-21-1"));
    journal->addStudent(std::make_unique<Student>("Пётр", "Петров", "", "+7999123457", "petr@mail.ru", "ИВТ-21-1"));
    
    auto group = std::make_unique<Group>("ИВТ-21-1", "Информатика", 3);
    journal->addGroupWithStudents(std::move(group));
    
    Group* g = journal->findGroupByNumber("ИВТ-21-1");
    ASSERT_NE(g, nullptr);
    EXPECT_EQ(g->getSize(), 2u);
}

TEST_F(JournalTest, UpdateGroup) {
    auto group = std::make_unique<Group>("ИВТ-21-1", "Информатика", 3);
    journal->addGroup(std::move(group));
    
    journal->updateGroup("ИВТ-21-1", "Математика", 5);
    
    Group* updated = journal->findGroupByNumber("ИВТ-21-1");
    ASSERT_NE(updated, nullptr);
    EXPECT_EQ(updated->getFaculty(), "Математика");
    EXPECT_EQ(updated->getSemNumber(), 5u);
}


TEST_F(JournalTest, AddAndGetGrades) {
    auto student = std::make_unique<Student>("Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", "ИВТ-21-1");
    unsigned int studentId = student->getId();
    journal->addStudent(std::move(student));
    
    auto subject = std::make_unique<Subject>("Математика", GradeType::EXAM, 100);
    unsigned int subjectId = subject->getId();
    journal->addSubject(std::move(subject));
    
    auto grade = std::make_unique<ExamGrade>(studentId, subjectId, std::time(nullptr), "Отлично", 5.0, true);
    journal->addGrade(studentId, subjectId, std::move(grade));
    
    auto grades = journal->getStudentGrades(studentId, subjectId);
    EXPECT_EQ(grades.size(), 1u);
    EXPECT_DOUBLE_EQ(grades[0]->getNumericValue(), 5.0);
}

TEST_F(JournalTest, CalculateStudentAverage) {
    auto student = std::make_unique<Student>("Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", "ИВТ-21-1");
    unsigned int studentId = student->getId();
    journal->addStudent(std::move(student));
    
    auto subject = std::make_unique<Subject>("Математика", GradeType::EXAM, 100);
    unsigned int subjectId = subject->getId();
    journal->addSubject(std::move(subject));
    
    std::time_t date1 = std::time(nullptr);
    std::time_t date2 = date1 + 86400;
    
    journal->addGrade(studentId, subjectId, 
        std::make_unique<ExamGrade>(studentId, subjectId, date1, "", 4.0, true));
    journal->addGrade(studentId, subjectId, 
        std::make_unique<ExamGrade>(studentId, subjectId, date2, "", 5.0, true));
    
    double avg = journal->calculateStudentAverage(studentId, subjectId);
    EXPECT_DOUBLE_EQ(avg, 4.5);
}

TEST_F(JournalTest, RemoveGrade) {
    auto student = std::make_unique<Student>("Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", "ИВТ-21-1");
    unsigned int studentId = student->getId();
    journal->addStudent(std::move(student));
    
    auto subject = std::make_unique<Subject>("Математика", GradeType::EXAM, 100);
    unsigned int subjectId = subject->getId();
    journal->addSubject(std::move(subject));
    
    std::time_t date1 = std::time(nullptr);
    std::time_t date2 = date1 + 86400;
    
    journal->addGrade(studentId, subjectId, 
        std::make_unique<ExamGrade>(studentId, subjectId, date1, "", 5.0, true));
    journal->addGrade(studentId, subjectId, 
        std::make_unique<ExamGrade>(studentId, subjectId, date2, "", 4.0, true));
    
    journal->removeGrade(subjectId, 0);
    
    auto grades = journal->getStudentGrades(studentId, subjectId);
    EXPECT_EQ(grades.size(), 1u);
}