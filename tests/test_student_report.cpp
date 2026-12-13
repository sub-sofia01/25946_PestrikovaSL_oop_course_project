#include <gtest/gtest.h>
#include "lib/report_service.h"
#include "lib/grade_service.h"
#include "lib/data_storage.h"
#include "lib/student.h"
#include "lib/subject.h"
#include "lib/group.h"
#include "lib/grade.h"
#include "lib/exam_grade.h"
#include "lib/student_report.h"
#include "lib/enums.h"
#include "lib/my_exception.h"

#include <ctime>

class StudentReportTest : public ::testing::Test {
protected:
    std::unique_ptr<DataStorage> storage;
    std::unique_ptr<ReportService> reportService;
    std::unique_ptr<GradeService> gradeService;
    unsigned int studentId;
    unsigned int subjectId;

    void SetUp() override {
        storage = std::make_unique<DataStorage>();
        reportService = std::make_unique<ReportService>(storage.get());
        gradeService = std::make_unique<GradeService>(storage.get());
        
        std::unique_ptr<Student> student = std::make_unique<Student>(
            "John", "Doe", "", "+7999123456", "john@mail.ru", "IVT-21-1"
        );
        studentId = student->getId();
        storage->addStudent(std::move(student));
        
        std::unique_ptr<Group> group = std::make_unique<Group>(
            "IVT-21-1", "Computer Science", 3
        );
        storage->addGroup(std::move(group));
        
        std::unique_ptr<Subject> subject = std::make_unique<Subject>(
            "Math", GradeType::EXAM, 100
        );
        subjectId = subject->getId();
        storage->addSubject(std::move(subject));
    }

    void TearDown() override {
        gradeService.reset();
        reportService.reset();
        storage.reset();
    }
};

TEST_F(StudentReportTest, ReportWithoutGrades) {
    std::unique_ptr<StudentReport> report = reportService->createStudentReport(studentId);
    ASSERT_NE(report, nullptr);
    
    report->generate();
    QString text = report->getReportText();
    
    EXPECT_FALSE(text.isEmpty());
    EXPECT_GT(text.length(), 0);
}

TEST_F(StudentReportTest, ReportWithSingleGrade) {
    std::unique_ptr<Grade> grade = std::make_unique<ExamGrade>(
        studentId, subjectId, std::time(nullptr), "Excellent", 5.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade));
    
    std::unique_ptr<StudentReport> report = reportService->createStudentReport(studentId);
    report->generate();
    QString text = report->getReportText();
    
    EXPECT_FALSE(text.isEmpty());
    EXPECT_GT(text.length(), 10);
}

TEST_F(StudentReportTest, ReportWithMultipleGrades) {
    std::time_t date1 = std::time(nullptr);
    std::time_t date2 = date1 + 86400;
    std::time_t date3 = date1 + 172800;
    
    std::unique_ptr<Grade> grade1 = std::make_unique<ExamGrade>(
        studentId, subjectId, date1, "", 5.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade1));
    
    std::unique_ptr<Grade> grade2 = std::make_unique<ExamGrade>(
        studentId, subjectId, date2, "", 4.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade2));
    
    std::unique_ptr<Grade> grade3 = std::make_unique<ExamGrade>(
        studentId, subjectId, date3, "", 3.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade3));
    
    std::unique_ptr<StudentReport> report = reportService->createStudentReport(studentId);
    report->generate();
    QString text = report->getReportText();
    
    EXPECT_FALSE(text.isEmpty());
    EXPECT_GT(text.length(), 20);
}

TEST_F(StudentReportTest, InvalidStudentIdThrows) {
    EXPECT_THROW(
        reportService->createStudentReport(999),
        MyException
    );
}