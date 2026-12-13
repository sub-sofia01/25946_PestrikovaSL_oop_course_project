#include <gtest/gtest.h>
#include "lib/report_service.h"
#include "lib/grade_service.h"
#include "lib/data_storage.h"
#include "lib/student.h"
#include "lib/teacher.h"
#include "lib/subject.h"
#include "lib/group.h"
#include "lib/grade.h"
#include "lib/exam_grade.h"
#include "lib/subject_report.h"
#include "lib/enums.h"
#include "lib/my_exception.h"

#include <ctime>

class SubjectReportTest : public ::testing::Test {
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
        
        std::unique_ptr<Teacher> teacher = std::make_unique<Teacher>(
            "John", "Doe", "", "+7999123456", "john@mail.ru", 
            "Department", "PhD", "Professor"
        );
        storage->addTeacher(std::move(teacher));
        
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

TEST_F(SubjectReportTest, ReportWithoutGrades) {
    std::unique_ptr<SubjectReport> report = reportService->createSubjectReport(subjectId);
    ASSERT_NE(report, nullptr);
    
    report->generate();
    QString text = report->getReportText();
    
    EXPECT_FALSE(text.isEmpty());
    EXPECT_GT(text.length(), 0);
}

TEST_F(SubjectReportTest, ReportWithGrades) {
    std::time_t date = std::time(nullptr);
    
    std::unique_ptr<Grade> grade = std::make_unique<ExamGrade>(
        studentId, subjectId, date, "", 5.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade));
    
    std::unique_ptr<SubjectReport> report = reportService->createSubjectReport(subjectId);
    report->generate();
    QString text = report->getReportText();
    
    EXPECT_FALSE(text.isEmpty());
    EXPECT_GT(text.length(), 10);
}

TEST_F(SubjectReportTest, ReportWithMultipleGroups) {
    std::unique_ptr<Group> group2 = std::make_unique<Group>(
        "IVT-21-2", "Computer Science", 3
    );
    storage->addGroup(std::move(group2));
    
    std::unique_ptr<SubjectReport> report = reportService->createSubjectReport(subjectId);
    report->generate();
    QString text = report->getReportText();
    
    EXPECT_FALSE(text.isEmpty());
    EXPECT_GT(text.length(), 10);
}

TEST_F(SubjectReportTest, InvalidSubjectIdThrows) {
    EXPECT_THROW(
        reportService->createSubjectReport(999),
        MyException
    );
}