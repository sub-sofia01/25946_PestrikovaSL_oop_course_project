#include <gtest/gtest.h>
#include "lib/report_service.h"
#include "lib/data_storage.h"
#include "lib/student.h"
#include "lib/teacher.h"
#include "lib/subject.h"
#include "lib/group.h"
#include "lib/grade.h"
#include "lib/exam_grade.h"
#include "lib/test_grade.h"
#include "lib/lab_grade.h"
#include "lib/coursework_grade.h"
#include "lib/grade_service.h"
#include "lib/student_report.h"
#include "lib/group_report.h"
#include "lib/subject_report.h"
#include "lib/enums.h"
#include "lib/my_exception.h"

#include <ctime>

class ReportServiceTest : public ::testing::Test {
protected:
    std::unique_ptr<DataStorage> storage;
    std::unique_ptr<ReportService> reportService;
    unsigned int studentId;
    unsigned int subjectId;

    void SetUp() override {
        storage = std::make_unique<DataStorage>();
        
        reportService = std::make_unique<ReportService>(storage.get());
        
        std::unique_ptr<Teacher> teacher = std::make_unique<Teacher>(
            "Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", 
            "Кафедра", "к. т. н.", "доцент"
        );
        storage->addTeacher(std::move(teacher));
        
        std::unique_ptr<Student> student = std::make_unique<Student>(
            "Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", "ИВТ-21-1"
        );
        studentId = student->getId();
        storage->addStudent(std::move(student));
        
        std::unique_ptr<Group> group = std::make_unique<Group>(
            "ИВТ-21-1", "Информатика", 3
        );
        storage->addGroup(std::move(group));
        
        std::unique_ptr<Subject> subject = std::make_unique<Subject>(
            "Математика", GradeType::EXAM, 100
        );
        subjectId = subject->getId();
        storage->addSubject(std::move(subject));
    }

    void TearDown() override {
        reportService.reset();
        storage.reset();
    }
};

TEST_F(ReportServiceTest, CreateStudentReportSuccessfully) {
    std::unique_ptr<StudentReport> report = reportService->createStudentReport(studentId);
    
    ASSERT_NE(report, nullptr);
    EXPECT_NO_THROW(report->generate());
}

TEST_F(ReportServiceTest, CreateStudentReportInvalidIdThrows) {
    unsigned int invalidStudentId = 999;
    
    EXPECT_THROW(
        reportService->createStudentReport(invalidStudentId),
        MyException
    );
}

TEST_F(ReportServiceTest, CreateStudentReportNoSubjectsThrows) {
    std::unique_ptr<DataStorage> emptyStorage = std::make_unique<DataStorage>();
    std::unique_ptr<ReportService> emptyService = std::make_unique<ReportService>(emptyStorage.get());
    
    std::unique_ptr<Student> student = std::make_unique<Student>(
        "Пётр", "Петров", "", "+7999123457", "petr@mail.ru", "ИВТ-21-2"
    );
    unsigned int newStudentId = student->getId();
    emptyStorage->addStudent(std::move(student));
    
    EXPECT_THROW(
        emptyService->createStudentReport(newStudentId),
        MyException
    );
}

TEST_F(ReportServiceTest, CreateGroupReportSuccessfully) {
    std::unique_ptr<GroupReport> report = reportService->createGroupReport("ИВТ-21-1");
    
    ASSERT_NE(report, nullptr);
    EXPECT_NO_THROW(report->generate());
}

TEST_F(ReportServiceTest, CreateGroupReportInvalidNumberThrows) {
    std::string invalidGroupNumber = "НЕСУЩ-99-9";
    
    EXPECT_THROW(
        reportService->createGroupReport(invalidGroupNumber),
        MyException
    );
}

TEST_F(ReportServiceTest, CreateGroupReportNoSubjectsThrows) {
    std::unique_ptr<DataStorage> emptyStorage = std::make_unique<DataStorage>();
    std::unique_ptr<ReportService> emptyService = std::make_unique<ReportService>(emptyStorage.get());
    
    std::unique_ptr<Group> group = std::make_unique<Group>(
        "ИВТ-21-2", "Информатика", 3
    );
    emptyStorage->addGroup(std::move(group));
    
    EXPECT_THROW(
        emptyService->createGroupReport("ИВТ-21-2"),
        MyException
    );
}

TEST_F(ReportServiceTest, CreateSubjectReportSuccessfully) {
    std::unique_ptr<SubjectReport> report = reportService->createSubjectReport(subjectId);
    
    ASSERT_NE(report, nullptr);
    EXPECT_NO_THROW(report->generate());
}

TEST_F(ReportServiceTest, CreateSubjectReportInvalidIdThrows) {
    unsigned int invalidSubjectId = 999;
    
    EXPECT_THROW(
        reportService->createSubjectReport(invalidSubjectId),
        MyException
    );
}

TEST_F(ReportServiceTest, CreateSubjectReportNoGroupsThrows) {
    std::unique_ptr<DataStorage> emptyStorage = std::make_unique<DataStorage>();
    std::unique_ptr<ReportService> emptyService = std::make_unique<ReportService>(emptyStorage.get());
    
    std::unique_ptr<Subject> subject = std::make_unique<Subject>(
        "Физика", GradeType::EXAM, 100
    );
    unsigned int newSubjectId = subject->getId();
    emptyStorage->addSubject(std::move(subject));
    
    EXPECT_THROW(
        emptyService->createSubjectReport(newSubjectId),
        MyException
    );
}

TEST_F(ReportServiceTest, StudentReportWithGrades) {
    std::unique_ptr<GradeService> gradeService = std::make_unique<GradeService>(storage.get());
    
    std::time_t date1 = std::time(nullptr);
    std::time_t date2 = date1 + 86400;
    
    std::unique_ptr<Grade> grade1 = std::make_unique<ExamGrade>(
        studentId, subjectId, date1, "Хорошо", 4.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade1));
    
    std::unique_ptr<Grade> grade2 = std::make_unique<ExamGrade>(
        studentId, subjectId, date2, "Отлично", 5.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade2));
    
    std::unique_ptr<StudentReport> report = reportService->createStudentReport(studentId);
    ASSERT_NE(report, nullptr);
    
    EXPECT_NO_THROW(report->generate());
}

TEST_F(ReportServiceTest, GroupReportWithMultipleStudents) {
    std::unique_ptr<Student> student2 = std::make_unique<Student>(
        "Пётр", "Петров", "", "+7999123457", "petr@mail.ru", "ИВТ-21-1"
    );
    unsigned int student2Id = student2->getId();
    storage->addStudent(std::move(student2));
    
    std::unique_ptr<GroupReport> report = reportService->createGroupReport("ИВТ-21-1");
    ASSERT_NE(report, nullptr);
    
    EXPECT_NO_THROW(report->generate());
}

TEST_F(ReportServiceTest, SubjectReportWithMultipleGroups) {
    std::unique_ptr<Group> group2 = std::make_unique<Group>(
        "ИВТ-21-2", "Информатика", 3
    );
    storage->addGroup(std::move(group2));
    
    std::unique_ptr<SubjectReport> report = reportService->createSubjectReport(subjectId);
    ASSERT_NE(report, nullptr);
    
    EXPECT_NO_THROW(report->generate());
}