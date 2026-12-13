#include "database_manager.h"
#include "student.h"
#include "teacher.h"
#include "group.h"
#include "subject.h"
#include "grade.h"
#include "exam_grade.h"
#include "test_grade.h"
#include "lab_grade.h"
#include "coursework_grade.h"
#include "grade_factory.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

DatabaseManager::DatabaseManager(const QString& dbPath) : dbPath(dbPath), connectionName("journal_connection") {
    openDatabase();
}

DatabaseManager::~DatabaseManager() {
    if (db.isOpen()) {
        db.close();
    }
}

void DatabaseManager::openDatabase() {
    if (QSqlDatabase::contains(connectionName)) {
        db = QSqlDatabase::database(connectionName);
    }
    else {
        db = QSqlDatabase::addDatabase("QSQLITE", connectionName);
    }

    db.setDatabaseName(dbPath);

    if (!db.open()) {
        throw MyException("Ошибка открытия базы данных: " + db.lastError().text().toStdString());
    }

    execQuery("PRAGMA foreign_keys = ON;");
}

void DatabaseManager::initialize() {
    if (!db.isOpen()) {
        openDatabase();
    }

    createTables();
}

bool DatabaseManager::isOpen() const {
    return db.isOpen();
}

void DatabaseManager::execQuery(const QString& sql) {
    QSqlQuery query(db);

    if (!query.exec(sql)) {
        throw MyException("Ошибка SQL-запроса: " + query.lastError().text().toStdString() +
            "\nЗапрос: " + sql.toStdString());
    }
}

void DatabaseManager::createTables() {
    execQuery(
        "CREATE TABLE IF NOT EXISTS students ("
        "id INTEGER PRIMARY KEY,"
        "first_name TEXT NOT NULL,"
        "last_name TEXT NOT NULL,"
        "middle_name TEXT,"
        "phone TEXT NOT NULL,"
        "email TEXT NOT NULL,"
        "group_number TEXT NOT NULL"
        ");"
        );

    execQuery(
        "CREATE TABLE IF NOT EXISTS teachers ("
        "id INTEGER PRIMARY KEY,"
        "first_name TEXT NOT NULL,"
        "last_name TEXT NOT NULL,"
        "middle_name TEXT,"
        "phone TEXT NOT NULL,"
        "email TEXT NOT NULL,"
        "department TEXT NOT NULL,"
        "academic_degree TEXT NOT NULL,"
        "academic_title TEXT NOT NULL"
        ");"
        );

    execQuery(
        "CREATE TABLE IF NOT EXISTS groups_table ("
        "number TEXT PRIMARY KEY,"
        "faculty TEXT NOT NULL,"
        "sem_number INTEGER NOT NULL"
        ");"
        );

    execQuery(
        "CREATE TABLE IF NOT EXISTS subjects ("
        "id INTEGER PRIMARY KEY,"
        "name TEXT NOT NULL,"
        "grade_type INTEGER NOT NULL,"
        "hours INTEGER NOT NULL,"
        "lector_id INTEGER,"
        "FOREIGN KEY (lector_id) REFERENCES teachers(id)"
        ");"
        );

    execQuery(
        "CREATE TABLE IF NOT EXISTS grades ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "student_id INTEGER NOT NULL,"
        "subject_id INTEGER NOT NULL,"
        "date INTEGER NOT NULL,"
        "comment TEXT,"
        "type INTEGER NOT NULL,"
        "value REAL,"
        "passed INTEGER,"
        "lab_number INTEGER,"
        "topic TEXT,"
        "FOREIGN KEY (student_id) REFERENCES students(id),"
        "FOREIGN KEY (subject_id) REFERENCES subjects(id)"
        ");"
        );

    execQuery(
        "CREATE TABLE IF NOT EXISTS group_students ("
        "group_number TEXT NOT NULL,"
        "student_id INTEGER NOT NULL,"
        "PRIMARY KEY (group_number, student_id),"
        "FOREIGN KEY (group_number) REFERENCES groups_table(number),"
        "FOREIGN KEY (student_id) REFERENCES students(id)"
        ");"
        );
}

// Студенты
void DatabaseManager::saveStudents(const std::vector<Student*>& students) {
    QSqlQuery query(db);
    query.prepare(
        "INSERT INTO students (id, first_name, last_name, middle_name, phone, email, group_number) "
        "VALUES (:id, :first_name, :last_name, :middle_name, :phone, :email, :group_number)"
    );

    for (const Student* student : students) {
        query.bindValue(":id", static_cast<int>(student->getId()));
        query.bindValue(":first_name", QString::fromStdString(student->getFirstName()));
        query.bindValue(":last_name", QString::fromStdString(student->getLastName()));
        query.bindValue(":middle_name", QString::fromStdString(student->getMiddleName()));
        query.bindValue(":phone", QString::fromStdString(student->getPhoneNumber()));
        query.bindValue(":email", QString::fromStdString(student->getEmail()));
        query.bindValue(":group_number", QString::fromStdString(student->getGroupNumber()));

        if (!query.exec()) {
            throw MyException("Ошибка сохранения студента: " + query.lastError().text().toStdString());
        }
    }
}
std::vector<std::unique_ptr<Student>> DatabaseManager::loadStudents() {
    std::vector<std::unique_ptr<Student>> students;

    QSqlQuery query(db);
    if (!query.exec("SELECT id, first_name, last_name, middle_name, phone, email, group_number FROM students")) {
        throw MyException("Ошибка загрузки студентов: " + query.lastError().text().toStdString());
    }

    while (query.next()) {
        auto student = std::make_unique<Student>(
            query.value("first_name").toString().toStdString(),
            query.value("last_name").toString().toStdString(),
            query.value("middle_name").toString().toStdString(),
            query.value("phone").toString().toStdString(),
            query.value("email").toString().toStdString(),
            query.value("group_number").toString().toStdString()
        );

        unsigned int id = static_cast<unsigned int>(query.value("id").toUInt());
        student->setId(id);

        students.push_back(std::move(student));
    }

    return students;
}

// Преподаватели
void DatabaseManager::saveTeachers(const std::vector<Teacher*>& teachers) {
    QSqlQuery query(db);
    query.prepare(
        "INSERT INTO teachers (id, first_name, last_name, middle_name, phone, email, "
        "department, academic_degree, academic_title) "
        "VALUES (:id, :first_name, :last_name, :middle_name, :phone, :email, "
        ":department, :academic_degree, :academic_title)"
    );

    for (const Teacher* teacher : teachers) {
        query.bindValue(":id", static_cast<int>(teacher->getId()));
        query.bindValue(":first_name", QString::fromStdString(teacher->getFirstName()));
        query.bindValue(":last_name", QString::fromStdString(teacher->getLastName()));
        query.bindValue(":middle_name", QString::fromStdString(teacher->getMiddleName()));
        query.bindValue(":phone", QString::fromStdString(teacher->getPhoneNumber()));
        query.bindValue(":email", QString::fromStdString(teacher->getEmail()));
        query.bindValue(":department", QString::fromStdString(teacher->getDepartment()));
        query.bindValue(":academic_degree", QString::fromStdString(teacher->getAcademicDegree()));
        query.bindValue(":academic_title", QString::fromStdString(teacher->getAcademicTitle()));

        if (!query.exec()) {
            throw MyException("Ошибка сохранения преподавателя: " + query.lastError().text().toStdString());
        }
    }
}
std::vector<std::unique_ptr<Teacher>> DatabaseManager::loadTeachers() {
    std::vector<std::unique_ptr<Teacher>> teachers;

    QSqlQuery query(db);
    if (!query.exec("SELECT id, first_name, last_name, middle_name, phone, email, "
                    "department, academic_degree, academic_title FROM teachers")) {
        throw MyException("Ошибка загрузки преподавателей: " + query.lastError().text().toStdString());
    }

    while (query.next()) {
        auto teacher = std::make_unique<Teacher>(
            query.value("first_name").toString().toStdString(),
            query.value("last_name").toString().toStdString(),
            query.value("middle_name").toString().toStdString(),
            query.value("phone").toString().toStdString(),
            query.value("email").toString().toStdString(),
            query.value("department").toString().toStdString(),
            query.value("academic_degree").toString().toStdString(),
            query.value("academic_title").toString().toStdString()
        );

        unsigned int id = static_cast<unsigned int>(query.value("id").toUInt());
        teacher->setId(id);

        teachers.push_back(std::move(teacher));
    }

    return teachers;
}

// Группы
void DatabaseManager::saveGroups(const std::vector<Group*>& groups) {
    QSqlQuery queryGroup(db);
    queryGroup.prepare(
        "INSERT INTO groups_table (number, faculty, sem_number) "
        "VALUES (:number, :faculty, :sem_number)"
    );

    QSqlQuery queryLink(db);
    queryLink.prepare(
        "INSERT INTO group_students (group_number, student_id) "
        "VALUES (:group_number, :student_id)"
    );

    for (const Group* group : groups) {
        queryGroup.bindValue(":number", QString::fromStdString(group->getNumber()));
        queryGroup.bindValue(":faculty", QString::fromStdString(group->getFaculty()));
        queryGroup.bindValue(":sem_number", static_cast<int>(group->getSemNumber()));

        if (!queryGroup.exec()) {
            throw MyException("Ошибка сохранения группы: " + queryGroup.lastError().text().toStdString());
        }

        for (const Student* student : group->getStudents()) {
            queryLink.bindValue(":group_number", QString::fromStdString(group->getNumber()));
            queryLink.bindValue(":student_id", static_cast<int>(student->getId()));

            if (!queryLink.exec()) {
                throw MyException("Ошибка сохранения связи группа-студент: "
                    + queryLink.lastError().text().toStdString());
            }
        }
    }

}
std::vector<std::unique_ptr<Group>> DatabaseManager::loadGroups(const std::vector<Student*>& students) {
    std::vector<std::unique_ptr<Group>> groups;

    QSqlQuery queryGroup(db);
    if (!queryGroup.exec("SELECT number, faculty, sem_number FROM groups_table")) {
        throw MyException("Ошибка загрузки групп: " + queryGroup.lastError().text().toStdString());
    }

    while (queryGroup.next()) {
        auto group = std::make_unique<Group>(
            queryGroup.value("number").toString().toStdString(),
            queryGroup.value("faculty").toString().toStdString(),
            static_cast<unsigned int>(queryGroup.value("sem_number").toUInt())
        );

        groups.push_back(std::move(group));
    }

    QSqlQuery queryLink(db);
    if (!queryLink.exec("SELECT group_number, student_id FROM group_students")) {
        throw MyException("Ошибка загрузки связей группа-студент: " +
            queryLink.lastError().text().toStdString());
    }

    while (queryLink.next()) {
        std::string groupNumber = queryLink.value("group_number").toString().toStdString();
        unsigned int studentId = static_cast<unsigned int>(queryLink.value("student_id").toUInt());

        Group* group = nullptr;
        for (const auto& g : groups) {
            if (g->getNumber() == groupNumber) {
                group = g.get();
                break;
            }
        }
        Student* student = nullptr;
        for (Student* s : students) {
            if (s->getId() == studentId) {
                student = s;
                break;
            }
        }
        if (group && student) {
            group->addStudent(student);
        }
    }

    return groups;
}

// Пердметы
void DatabaseManager::saveSubjects(const std::vector<Subject*>& subjects) {
    QSqlQuery querySubject(db);
    querySubject.prepare(
        "INSERT INTO subjects (id, name, grade_type, hours, lector_id) "
        "VALUES (:id, :name, :grade_type, :hours, :lector_id)"
    );

    for (const Subject* subject : subjects) {
        querySubject.bindValue(":id", static_cast<int>(subject->getId()));
        querySubject.bindValue(":name", QString::fromStdString(subject->getName()));
        querySubject.bindValue(":grade_type", static_cast<int>(subject->getGradeType()));
        querySubject.bindValue(":hours", static_cast<int>(subject->getHours()));

        if (subject->getLector() != nullptr) {
            querySubject.bindValue(":lector_id", static_cast<int>(subject->getLector()->getId()));
        }
        else {
            querySubject.bindValue(":lector_id", QVariant());
        }

        if (!querySubject.exec()) {
            throw MyException("Ошибка сохранения предмета: " + querySubject.lastError().text().toStdString());
        }
    }

}
std::vector<std::unique_ptr<Subject>> DatabaseManager::loadSubjects(const std::vector<Teacher*>& teachers) {
    std::vector<std::unique_ptr<Subject>> subjects;

    QSqlQuery querySubject(db);
    if (!querySubject.exec("SELECT id, name, grade_type, hours, lector_id FROM subjects")) {
        throw MyException("Ошибка загрузки предметов: " + querySubject.lastError().text().toStdString());
    }

    while (querySubject.next()) {
        unsigned int id = static_cast<unsigned int>(querySubject.value("id").toUInt());
        std::string name = querySubject.value("name").toString().toStdString();
        GradeType gradeType = static_cast<GradeType>(querySubject.value("grade_type").toInt());
        unsigned int hours = static_cast<unsigned int>(querySubject.value("hours").toUInt());

        auto subject = std::make_unique<Subject>(name, gradeType, hours);
        subject->setId(id);

        if (!querySubject.value("lector_id").isNull()) {
            unsigned int lectorId = static_cast<unsigned int>(querySubject.value("lector_id").toUInt());

            for (Teacher* teacher : teachers) {
                if (teacher->getId() == lectorId) {
                    subject->setLector(teacher);
                    break;
                }
            }
        }

        subjects.push_back(std::move(subject));
    }

    return subjects;
}

// Оценки
void DatabaseManager::saveGrades(const std::vector<Subject*>& subjects) {
    execQuery("DELETE FROM grades;");

    QSqlQuery query(db);
    query.prepare(
        "INSERT INTO grades (student_id, subject_id, date, comment, type, "
        "value, passed, lab_number, topic) "
        "VALUES (:student_id, :subject_id, :date, :comment, :type, "
        ":value, :passed, :lab_number, :topic)"
    );

    int count = 0;

    for (const Subject* subject : subjects) {
        for (const auto& gradePtr : subject->getGrades()) {
            const Grade* grade = gradePtr.get();

            query.bindValue(":student_id", static_cast<int>(grade->getStudentId()));
            query.bindValue(":subject_id", static_cast<int>(grade->getSubjectId()));
            query.bindValue(":date", static_cast<qlonglong>(grade->getDate()));
            query.bindValue(":comment", QString::fromStdString(grade->getComment()));
            query.bindValue(":type", static_cast<int>(grade->getType()));

            double value = 0.0;
            bool passed = false;
            unsigned int labNumber = 0;
            std::string topic = "";

            switch (grade->getType()) {
                case GradeType::EXAM: {
                    const ExamGrade* exam = dynamic_cast<const ExamGrade*>(grade);
                    value = exam->getValue();
                    passed = exam->isPassed();
                    break;
                }
                case GradeType::TEST: {
                    const TestGrade* test = dynamic_cast<const TestGrade*>(grade);
                    passed = test->isPassed();
                    break;
                }
                case GradeType::LAB: {
                    const LabGrade* lab = dynamic_cast<const LabGrade*>(grade);
                    value = lab->getValue();
                    passed = lab->isPassed();
                    labNumber = lab->getLabNumber();
                    break;
                }
                case GradeType::COURSEWORK: {
                    const CourseworkGrade* cw = dynamic_cast<const CourseworkGrade*>(grade);
                    value = cw->getValue();
                    passed = cw->isPassed();
                    topic = cw->getTopic();
                    break;
                }
            }

            if (grade->getType() == GradeType::TEST) {
                query.bindValue(":value", QVariant());
                query.bindValue(":lab_number", QVariant());
            }
            else {
                query.bindValue(":value", value);
                query.bindValue(":lab_number", static_cast<int>(labNumber));
            }

            query.bindValue(":passed", passed ? 1 : 0);

            if (grade->getType() == GradeType::COURSEWORK) {
                query.bindValue(":topic", QString::fromStdString(topic));
            }
            else {
                query.bindValue(":topic", QVariant());
            }

            if (!query.exec()) {
                throw MyException("Ошибка сохранения оценки: " + query.lastError().text().toStdString());
            }

            count++;
        }
    }

}
void DatabaseManager::loadGrades(const std::vector<Subject*>& subjects) {
    QSqlQuery query(db);
    if (!query.exec("SELECT student_id, subject_id, date, comment, type, "
                    "value, passed, lab_number, topic FROM grades")) {
        throw MyException("Ошибка загрузки оценок: " + query.lastError().text().toStdString());
    }

    int count = 0;

    while (query.next()) {
        unsigned int studentId = static_cast<unsigned int>(query.value("student_id").toUInt());
        unsigned int subjectId = static_cast<unsigned int>(query.value("subject_id").toUInt());
        std::time_t date = static_cast<std::time_t>(query.value("date").toLongLong());
        std::string comment = query.value("comment").toString().toStdString();
        GradeType type = static_cast<GradeType>(query.value("type").toInt());

        double value = query.value("value").isNull() ? 0.0 : query.value("value").toDouble();
        bool passed = query.value("passed").toInt() != 0;
        unsigned int labNumber = query.value("lab_number").isNull() ? 0 :
                                  static_cast<unsigned int>(query.value("lab_number").toUInt());
        std::string topic = query.value("topic").toString().toStdString();

        auto grade = GradeFactory::createGrade(type, studentId, subjectId,
            date, comment, value, passed, labNumber, topic);

        for (Subject* subject : subjects) {
            if (subject->getId() == subjectId) {
                subject->addGrade(std::move(grade));
                count++;
                break;
            }
        }
    }
}

void DatabaseManager::clearAll() {
    execQuery("DELETE FROM grades;");
    execQuery("DELETE FROM group_students;");
    execQuery("DELETE FROM subjects;");
    execQuery("DELETE FROM students;");
    execQuery("DELETE FROM teachers;");
    execQuery("DELETE FROM groups_table;");
}