#include <gtest/gtest.h>
#include "lib/grade.h"
#include "lib/exam_grade.h"
#include "lib/test_grade.h"
#include "lib/lab_grade.h"
#include "lib/coursework_grade.h"
#include "lib/grade_factory.h"
#include "lib/enums.h"
#include "lib/my_exception.h"

TEST(ExamGradeTest, CreateValidExam) {
    ExamGrade exam(1, 1, std::time(nullptr), "Хорошо", 5.0, true);
    EXPECT_DOUBLE_EQ(exam.getNumericValue(), 5.0);
    EXPECT_TRUE(exam.isPassed());
    EXPECT_EQ(exam.getType(), GradeType::EXAM);
    EXPECT_DOUBLE_EQ(exam.getValue(), 5.0);
}

TEST(ExamGradeTest, FailedExam) {
    ExamGrade exam(1, 1, std::time(nullptr), "Не сдал", 2.0, false);
    EXPECT_DOUBLE_EQ(exam.getNumericValue(), 2.0);
    EXPECT_FALSE(exam.isPassed());
}

TEST(ExamGradeTest, InvalidValueTooLow) {
    EXPECT_THROW({
        ExamGrade exam(1, 1, std::time(nullptr), "", 1.0, false);
    }, MyException);
}

TEST(ExamGradeTest, InvalidValueTooHigh) {
    EXPECT_THROW({
        ExamGrade exam(1, 1, std::time(nullptr), "", 6.0, true);
    }, MyException);
}

TEST(ExamGradeTest, SetNumericValue) {
    ExamGrade exam(1, 1, std::time(nullptr), "", 4.0, true);
    exam.setNumericValue(3.0);
    EXPECT_DOUBLE_EQ(exam.getValue(), 3.0);
    EXPECT_DOUBLE_EQ(exam.getNumericValue(), 3.0);
}

TEST(ExamGradeTest, SetNumericValueInvalid) {
    ExamGrade exam(1, 1, std::time(nullptr), "", 4.0, true);
    EXPECT_THROW(exam.setNumericValue(1.5), MyException);
}

TEST(ExamGradeTest, SetPassed) {
    ExamGrade exam(1, 1, std::time(nullptr), "", 5.0, true);
    exam.setPassed(false);
    EXPECT_FALSE(exam.isPassed());
}

TEST(TestGradeTest, PassedTest) {
    TestGrade test(1, 1, std::time(nullptr), "Сдал", true);
    EXPECT_TRUE(test.isPassed());
    EXPECT_EQ(test.getType(), GradeType::TEST);
    EXPECT_DOUBLE_EQ(test.getNumericValue(), 5.0);
}

TEST(TestGradeTest, FailedTest) {
    TestGrade test(1, 1, std::time(nullptr), "Не сдал", false);
    EXPECT_FALSE(test.isPassed());
    EXPECT_DOUBLE_EQ(test.getNumericValue(), 2.0);
}

TEST(TestGradeTest, SetPassed) {
    TestGrade test(1, 1, std::time(nullptr), "", true);
    test.setPassed(false);
    EXPECT_FALSE(test.isPassed());
    EXPECT_DOUBLE_EQ(test.getNumericValue(), 2.0);
}

TEST(LabGradeTest, CreateValidLab) {
    LabGrade lab(1, 1, std::time(nullptr), "Отлично", 1, 10.0, true);
    EXPECT_EQ(lab.getLabNumber(), 1u);
    EXPECT_DOUBLE_EQ(lab.getValue(), 10.0);
    EXPECT_TRUE(lab.isPassed());
    EXPECT_EQ(lab.getType(), GradeType::LAB);
    EXPECT_DOUBLE_EQ(lab.getNumericValue(), 5.0);
}

TEST(LabGradeTest, FailedLab) {
    LabGrade lab(1, 1, std::time(nullptr), "Не сдал", 2, 0.0, false);
    EXPECT_FALSE(lab.isPassed());
    EXPECT_DOUBLE_EQ(lab.getNumericValue(), 0.0);
}

TEST(LabGradeTest, InvalidValueTooHigh) {
    EXPECT_THROW({
        LabGrade lab(1, 1, std::time(nullptr), "", 1, 11.0, true);
    }, MyException);
}

TEST(LabGradeTest, SetLabNumber) {
    LabGrade lab(1, 1, std::time(nullptr), "", 1, 8.0, true);
    lab.setLabNumber(5);
    EXPECT_EQ(lab.getLabNumber(), 5u);
}

TEST(LabGradeTest, SetNumericValue) {
    LabGrade lab(1, 1, std::time(nullptr), "", 1, 8.0, true);
    lab.setNumericValue(6.0);
    EXPECT_DOUBLE_EQ(lab.getValue(), 6.0);
    EXPECT_DOUBLE_EQ(lab.getNumericValue(), 3.0);
}


TEST(CourseworkGradeTest, CreateValidCoursework) {
    CourseworkGrade cw(1, 1, std::time(nullptr), "Хорошо", "Тема работы", 4.0, true);
    EXPECT_EQ(cw.getTopic(), "Тема работы");
    EXPECT_DOUBLE_EQ(cw.getValue(), 4.0);
    EXPECT_TRUE(cw.isPassed());
    EXPECT_EQ(cw.getType(), GradeType::COURSEWORK);
    EXPECT_DOUBLE_EQ(cw.getNumericValue(), 4.0);
}

TEST(CourseworkGradeTest, FailedCoursework) {
    CourseworkGrade cw(1, 1, std::time(nullptr), "Не сдал", "Тема", 2.0, false);
    EXPECT_FALSE(cw.isPassed());
    EXPECT_DOUBLE_EQ(cw.getNumericValue(), 2.0);
}

TEST(CourseworkGradeTest, EmptyTopicThrows) {
    EXPECT_THROW({
        CourseworkGrade cw(1, 1, std::time(nullptr), "", "", 4.0, true);
    }, MyException);
}

TEST(CourseworkGradeTest, SetTopic) {
    CourseworkGrade cw(1, 1, std::time(nullptr), "", "Старая тема", 4.0, true);
    cw.setTopic("Новая тема");
    EXPECT_EQ(cw.getTopic(), "Новая тема");
}

TEST(CourseworkGradeTest, SetTopicEmptyThrows) {
    CourseworkGrade cw(1, 1, std::time(nullptr), "", "Тема", 4.0, true);
    EXPECT_THROW(cw.setTopic(""), MyException);
}

TEST(GradeFactoryTest, CreateExam) {
    std::unique_ptr<Grade> grade = GradeFactory::createGrade(
        GradeType::EXAM, 1, 1, std::time(nullptr), "", 5.0, true, 0, ""
    );
    ASSERT_NE(grade, nullptr);
    EXPECT_EQ(grade->getType(), GradeType::EXAM);
    EXPECT_DOUBLE_EQ(grade->getNumericValue(), 5.0);
}

TEST(GradeFactoryTest, CreateTest) {
    std::unique_ptr<Grade> grade = GradeFactory::createGrade(
        GradeType::TEST, 1, 1, std::time(nullptr), "", 0, true, 0, ""
    );
    ASSERT_NE(grade, nullptr);
    EXPECT_EQ(grade->getType(), GradeType::TEST);
    EXPECT_TRUE(grade->isPassed());
}

TEST(GradeFactoryTest, CreateLab) {
    std::unique_ptr<Grade> grade = GradeFactory::createGrade(
        GradeType::LAB, 1, 1, std::time(nullptr), "", 8.0, true, 3, ""
    );
    ASSERT_NE(grade, nullptr);
    EXPECT_EQ(grade->getType(), GradeType::LAB);
}

TEST(GradeFactoryTest, CreateCoursework) {
    std::unique_ptr<Grade> grade = GradeFactory::createGrade(
        GradeType::COURSEWORK, 1, 1, std::time(nullptr), "", 4.0, true, 0, "Тема"
    );
    ASSERT_NE(grade, nullptr);
    EXPECT_EQ(grade->getType(), GradeType::COURSEWORK);
}

TEST(GradePolymorphismTest, BasePointer) {
    Grade* exam = new ExamGrade(1, 1, std::time(nullptr), "", 5.0, true);
    Grade* test = new TestGrade(1, 1, std::time(nullptr), "", false);
    Grade* lab = new LabGrade(1, 1, std::time(nullptr), "", 1, 10.0, true);
    Grade* cw = new CourseworkGrade(1, 1, std::time(nullptr), "", "Тема", 4.0, true);

    EXPECT_EQ(exam->getType(), GradeType::EXAM);
    EXPECT_EQ(test->getType(), GradeType::TEST);
    EXPECT_EQ(lab->getType(), GradeType::LAB);
    EXPECT_EQ(cw->getType(), GradeType::COURSEWORK);

    EXPECT_TRUE(exam->isPassed());
    EXPECT_FALSE(test->isPassed());
    EXPECT_TRUE(lab->isPassed());
    EXPECT_TRUE(cw->isPassed());

    delete exam;
    delete test;
    delete lab;
    delete cw;
}