#include <gtest/gtest.h>
#include "lib/report_service.h"
#include "lib/grade_service.h"
#include "lib/data_storage.h"
#include "lib/student.h"
#include "lib/subject.h"
#include "lib/group.h"
#include "lib/grade.h"
#include "lib/exam_grade.h"
#include "lib/group_report.h"
#include "lib/enums.h"
#include "lib/my_exception.h"

#include <ctime>

class GroupReportTest : public ::testing::Test {
protected:
    std::unique_ptr<DataStorage> storage;
    std::unique_ptr<ReportService> reportService;
    std::unique_ptr<GradeService> gradeService;
    unsigned int student1Id;
    unsigned int student2Id;
    unsigned int subjectId;

    void SetUp() override {
        storage = std::make_unique<DataStorage>();
        reportService = std::make_unique<ReportService>(storage.get());
        gradeService = std::make_unique<GradeService>(storage.get());
        
        std::unique_ptr<Group> group = std::make_unique<Group>(
            "IVT-21-1", "Computer Science", 3
        );
        storage->addGroup(std::move(group));
        
        std::unique_ptr<Student> student1 = std::make_unique<Student>(
            "John", "Doe", "", "+7999123456", "john@mail.ru", "IVT-21-1"
        );
        student1Id = student1->getId();
        storage->addStudent(std::move(student1));
        
        std::unique_ptr<Student> student2 = std::make_unique<Student>(
            "Jane", "Smith", "", "+7999123457", "jane@mail.ru", "IVT-21-1"
        );
        student2Id = student2->getId();
        storage->addStudent(std::move(student2));
        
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

TEST_F(GroupReportTest, ReportWithoutGrades) {
    std::unique_ptr<GroupReport> report = reportService->createGroupReport("IVT-21-1");
    ASSERT_NE(report, nullptr);
    
    report->generate();
    QString text = report->getReportText();
    
    EXPECT_FALSE(text.isEmpty());
    EXPECT_GT(text.length(), 0);
}

TEST_F(GroupReportTest, ReportWithGrades) {
    std::time_t date = std::time(nullptr);
    
    std::unique_ptr<Grade> grade1 = std::make_unique<ExamGrade>(
        student1Id, subjectId, date, "", 5.0, true
    );
    gradeService->addGrade(student1Id, subjectId, std::move(grade1));
    
    std::unique_ptr<Grade> grade2 = std::make_unique<ExamGrade>(
        student2Id, subjectId, date, "", 4.0, true
    );
    gradeService->addGrade(student2Id, subjectId, std::move(grade2));
    
    std::unique_ptr<GroupReport> report = reportService->createGroupReport("IVT-21-1");
    report->generate();
    QString text = report->getReportText();
    
    EXPECT_FALSE(text.isEmpty());
    EXPECT_GT(text.length(), 10);
}

TEST_F(GroupReportTest, ReportWithDebtors) {
    std::time_t date = std::time(nullptr);
    
    std::unique_ptr<Grade> grade1 = std::make_unique<ExamGrade>(
        student1Id, subjectId, date, "", 5.0, true
    );
    gradeService->addGrade(student1Id, subjectId, std::move(grade1));
    
    std::unique_ptr<Grade> grade2 = std::make_unique<ExamGrade>(
        student2Id, subjectId, date, "", 2.0, false
    );
    gradeService->addGrade(student2Id, subjectId, std::move(grade2));
    
    std::unique_ptr<GroupReport> report = reportService->createGroupReport("IVT-21-1");
    report->generate();
    QString text = report->getReportText();
    
    EXPECT_FALSE(text.isEmpty());
    EXPECT_GT(text.length(), 10);
}

TEST_F(GroupReportTest, InvalidGroupNumberThrows) {
    EXPECT_THROW(
        reportService->createGroupReport("INVALID-99-9"),
        MyException
    );
}