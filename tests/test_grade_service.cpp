#include <gtest/gtest.h>
#include "lib/grade_service.h"
#include "lib/data_storage.h"
#include "lib/student.h"
#include "lib/subject.h"
#include "lib/grade.h"
#include "lib/exam_grade.h"
#include "lib/test_grade.h"
#include "lib/lab_grade.h"
#include "lib/coursework_grade.h"
#include "lib/enums.h"
#include "lib/my_exception.h"

#include <filesystem>

class GradeServiceTest : public ::testing::Test {
protected:
    std::unique_ptr<DataStorage> storage;
    std::unique_ptr<GradeService> gradeService;
    unsigned int studentId;
    unsigned int subjectId;

    void SetUp() override {
        storage = std::make_unique<DataStorage>();
        
        gradeService = std::make_unique<GradeService>(storage.get());
        
        std::unique_ptr<Student> student = std::make_unique<Student>(
            "Иван", "Иванов", "", "+7999123456", "ivan@mail.ru", "ИВТ-21-1");
        studentId = student->getId();
        storage->addStudent(std::move(student));
        
        std::unique_ptr<Subject> subject = std::make_unique<Subject>(
            "Математика", GradeType::EXAM, 100);
        subjectId = subject->getId();
        storage->addSubject(std::move(subject));
    }

    void TearDown() override {
        gradeService.reset();
        storage.reset();
    }
};


TEST_F(GradeServiceTest, AddGradeSuccessfully) {
    std::unique_ptr<Grade> grade = std::make_unique<ExamGrade>(
        studentId, subjectId, std::time(nullptr), "Отлично", 5.0, true
    );
    
    EXPECT_NO_THROW(gradeService->addGrade(studentId, subjectId, std::move(grade)));
    
    std::vector<Grade*> grades = gradeService->getStudentGrades(studentId, subjectId);
    EXPECT_EQ(grades.size(), 1u);
    EXPECT_DOUBLE_EQ(grades[0]->getNumericValue(), 5.0);
}

TEST_F(GradeServiceTest, AddGradeDuplicateThrows) {
    std::time_t date = std::time(nullptr);
    
    std::unique_ptr<Grade> grade1 = std::make_unique<ExamGrade>(
        studentId, subjectId, date, "Первая оценка", 5.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade1));
    
    std::unique_ptr<Grade> grade2 = std::make_unique<ExamGrade>(
        studentId, subjectId, date, "Дубликат", 4.0, true
    );
    
    EXPECT_THROW(
        gradeService->addGrade(studentId, subjectId, std::move(grade2)),
        MyException
    );
}

TEST_F(GradeServiceTest, AddGradeInvalidSubjectIdThrows) {
    unsigned int invalidSubjectId = 999;
    
    std::unique_ptr<Grade> grade = std::make_unique<ExamGrade>(
        studentId, invalidSubjectId, std::time(nullptr), "", 5.0, true
    );
    
    EXPECT_THROW(
        gradeService->addGrade(studentId, invalidSubjectId, std::move(grade)),
        MyException
    );
}

TEST_F(GradeServiceTest, AddGradeNullPointerThrows) {
    std::unique_ptr<Grade> nullGrade = nullptr;
    
    EXPECT_THROW(
        gradeService->addGrade(studentId, subjectId, std::move(nullGrade)),
        MyException
    );
}


TEST_F(GradeServiceTest, RemoveGradeSuccessfully) {
    std::unique_ptr<Grade> grade = std::make_unique<ExamGrade>(
        studentId, subjectId, std::time(nullptr), "", 5.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade));
    
    EXPECT_NO_THROW(gradeService->removeGrade(subjectId, 0));
    
    std::vector<Grade*> grades = gradeService->getStudentGrades(studentId, subjectId);
    EXPECT_EQ(grades.size(), 0u);
}

TEST_F(GradeServiceTest, RemoveGradeInvalidIndexThrows) {
    EXPECT_THROW(
        gradeService->removeGrade(subjectId, 999),
        MyException
    );
}

TEST_F(GradeServiceTest, RemoveGradeInvalidSubjectIdThrows) {
    unsigned int invalidSubjectId = 999;
    
    EXPECT_THROW(
        gradeService->removeGrade(invalidSubjectId, 0),
        MyException
    );
}


TEST_F(GradeServiceTest, GetStudentGradesEmpty) {
    std::vector<Grade*> grades = gradeService->getStudentGrades(studentId, subjectId);
    EXPECT_EQ(grades.size(), 0u);
}

TEST_F(GradeServiceTest, GetStudentGradesMultiple) {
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
    
    std::vector<Grade*> grades = gradeService->getStudentGrades(studentId, subjectId);
    EXPECT_EQ(grades.size(), 3u);
}

TEST_F(GradeServiceTest, GetStudentGradesInvalidStudentIdThrows) {
    unsigned int invalidStudentId = 999;
    
    EXPECT_THROW(
        gradeService->getStudentGrades(invalidStudentId, subjectId),
        MyException
    );
}

TEST_F(GradeServiceTest, GetStudentGradesInvalidSubjectIdThrows) {
    unsigned int invalidSubjectId = 999;
    
    EXPECT_THROW(
        gradeService->getStudentGrades(studentId, invalidSubjectId),
        MyException
    );
}

TEST_F(GradeServiceTest, CalculateStudentAverageNoGrades) {
    double avg = gradeService->calculateStudentAverage(studentId, subjectId);
    EXPECT_DOUBLE_EQ(avg, 0.0);
}

TEST_F(GradeServiceTest, CalculateStudentAverageSingleGrade) {
    std::unique_ptr<Grade> grade = std::make_unique<ExamGrade>(
        studentId, subjectId, std::time(nullptr), "", 5.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade));
    
    double avg = gradeService->calculateStudentAverage(studentId, subjectId);
    EXPECT_DOUBLE_EQ(avg, 5.0);
}

TEST_F(GradeServiceTest, CalculateStudentAverageMultipleGrades) {
    std::time_t date1 = std::time(nullptr);
    std::time_t date2 = date1 + 86400;
    
    std::unique_ptr<Grade> grade1 = std::make_unique<ExamGrade>(
        studentId, subjectId, date1, "", 4.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade1));
    
    std::unique_ptr<Grade> grade2 = std::make_unique<ExamGrade>(
        studentId, subjectId, date2, "", 5.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade2));
    
    double avg = gradeService->calculateStudentAverage(studentId, subjectId);
    EXPECT_DOUBLE_EQ(avg, 4.5);
}

TEST_F(GradeServiceTest, CalculateStudentAverageInvalidStudentIdThrows) {
    unsigned int invalidStudentId = 999;
    
    EXPECT_THROW(
        gradeService->calculateStudentAverage(invalidStudentId, subjectId),
        MyException
    );
}

TEST_F(GradeServiceTest, CalculateStudentAverageInvalidSubjectIdThrows) {
    unsigned int invalidSubjectId = 999;
    
    EXPECT_THROW(
        gradeService->calculateStudentAverage(studentId, invalidSubjectId),
        MyException
    );
}

TEST_F(GradeServiceTest, CalculateStudentGPANoGrades) {
    double gpa = gradeService->calculateStudentGPA(studentId);
    EXPECT_DOUBLE_EQ(gpa, 0.0);
}

TEST_F(GradeServiceTest, CalculateStudentGPASingleSubject) {
    std::time_t date1 = std::time(nullptr);
    std::time_t date2 = date1 + 86400;
    
    std::unique_ptr<Grade> grade1 = std::make_unique<ExamGrade>(
        studentId, subjectId, date1, "", 4.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade1));
    
    std::unique_ptr<Grade> grade2 = std::make_unique<ExamGrade>(
        studentId, subjectId, date2, "", 5.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade2));
    
    double gpa = gradeService->calculateStudentGPA(studentId);
    EXPECT_DOUBLE_EQ(gpa, 4.5);
}

TEST_F(GradeServiceTest, CalculateStudentGPAMultipleSubjects) {
    std::unique_ptr<Subject> subject2 = std::make_unique<Subject>(
        "Физика", GradeType::EXAM, 100
    );
    unsigned int subjectId2 = subject2->getId();
    storage->addSubject(std::move(subject2));
    
    std::time_t date1 = std::time(nullptr);
    std::time_t date2 = date1 + 86400;
    
    std::unique_ptr<Grade> grade1 = std::make_unique<ExamGrade>(
        studentId, subjectId, date1, "", 4.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade1));
    
    std::unique_ptr<Grade> grade2 = std::make_unique<ExamGrade>(
        studentId, subjectId, date2, "", 5.0, true
    );
    gradeService->addGrade(studentId, subjectId, std::move(grade2));
    
    std::unique_ptr<Grade> grade3 = std::make_unique<ExamGrade>(
        studentId, subjectId2, date1, "", 3.0, true
    );
    gradeService->addGrade(studentId, subjectId2, std::move(grade3));
    
    double gpa = gradeService->calculateStudentGPA(studentId);
    EXPECT_DOUBLE_EQ(gpa, 3.75);
}

TEST_F(GradeServiceTest, CalculateStudentGPAInvalidStudentIdThrows) {
    unsigned int invalidStudentId = 999;
    
    EXPECT_THROW(
        gradeService->calculateStudentGPA(invalidStudentId),
        MyException
    );
}