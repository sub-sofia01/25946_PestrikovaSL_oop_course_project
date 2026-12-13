#include <gtest/gtest.h>
#include "lib/student.h"
#include "lib/my_exception.h"

TEST(StudentTest, CreateValidStudent) {
    EXPECT_NO_THROW({
        Student s("Иван", "Иванов", "Иванович",
                  "+79991234567", "ivan@mail.ru", "ИВТ-21-1");
        EXPECT_EQ(s.getFirstName(), "Иван");
        EXPECT_EQ(s.getEmail(), "ivan@mail.ru");
    });
}

TEST(StudentTest, EmptyEmailThrows) {
    EXPECT_THROW({
        Student s("Иван", "Иванов", "",
                  "+79991234567", "", "ИВТ-21-1");
    }, MyException);
}

TEST(StudentTest, InvalidEmailThrows) {
    EXPECT_THROW({
        Student s("Иван", "Иванов", "",
                  "+79991234567", "invalid-email", "ИВТ-21-1");
    }, MyException);
}

TEST(StudentTest, InvalidPhoneThrows) {
    EXPECT_THROW({
        Student s("Иван", "Иванов", "",
                  "abcdef", "ivan@mail.ru", "ИВТ-21-1");
    }, MyException);
}