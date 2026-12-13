#include <gtest/gtest.h>
#include "lib/group.h"
#include "lib/student.h"

TEST(GroupTest, AddStudentIncreasesSize) {
    Group g("ИВТ-21-1", "Информатика", 3);
    Student s("Иван", "Иванов", "", "+7999123456", "i@m.ru", "ИВТ-21-1");

    EXPECT_EQ(g.getSize(), 0u);
    g.addStudent(&s);
    EXPECT_EQ(g.getSize(), 1u);
}

TEST(GroupTest, RemoveStudentDecreasesSize) {
    Group g("ИВТ-21-1", "Информатика", 3);
    Student s("Иван", "Иванов", "", "+7999123456", "i@m.ru", "ИВТ-21-1");

    g.addStudent(&s);
    g.removeStudent(&s);
    EXPECT_EQ(g.getSize(), 0u);
}