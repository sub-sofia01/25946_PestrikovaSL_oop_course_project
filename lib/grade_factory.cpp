#include "grade_factory.h"
#include "grade.h"
#include "exam_grade.h"
#include "test_grade.h"
#include "lab_grade.h"
#include "coursework_grade.h"
#include "my_exception.h"

std::unique_ptr<Grade> GradeFactory::createGrade(GradeType type, unsigned int studentId,
        unsigned int subjectId, std::time_t date, const std::string& comment, double value,
        bool passed, unsigned int labNumber, const std::string& topic) {
    switch (type) {
        case GradeType::EXAM:
            return std::make_unique<ExamGrade>(studentId, subjectId, date, comment, value, passed);

        case GradeType::TEST:
            return std::make_unique<TestGrade>(studentId, subjectId, date, comment, passed);

        case GradeType::LAB:
            return std::make_unique<LabGrade>(studentId, subjectId, date, comment, labNumber, value, passed);

        case GradeType::COURSEWORK:
            return std::make_unique<CourseworkGrade>(studentId, subjectId, date, comment, topic, value, passed);

        default:
            throw MyException("Неизвестный тип оценки");
    }
}