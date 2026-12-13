#include <gtest/gtest.h>
#include "lib/subject.h"
#include "lib/teacher.h"
#include "lib/enums.h"

TEST(SubjectTest, CreateValidSubject) {
    Subject s("Математика", GradeType::EXAM, 100);
    EXPECT_EQ(s.getName(), "Математика");
    EXPECT_EQ(s.getGradeType(), GradeType::EXAM);
    EXPECT_EQ(s.getHours(), 100u);
    EXPECT_EQ(s.getLector(), nullptr);
}

TEST(SubjectTest, SetLector) {
    Subject s("Математика", GradeType::EXAM, 100);
    Teacher t("Иван", "Иванов", "", "+7999123456", "i@m.ru", "Кафедра", "к. т. н.", "доцент");

    EXPECT_EQ(s.getLector(), nullptr);
    s.setLector(&t);
    EXPECT_EQ(s.getLector(), &t);
    EXPECT_EQ(s.getLector()->getFullName(), "Иван Иванов");
}

TEST(SubjectTest, ChangeGradeType) {
    Subject s("Математика", GradeType::EXAM, 100);
    s.setGradeType(GradeType::TEST);
    EXPECT_EQ(s.getGradeType(), GradeType::TEST);
}

TEST(SubjectTest, ZeroHours) {
    EXPECT_THROW(Subject s("Математика", GradeType::EXAM, 0), MyException);
}