#include "mainwindow.h"
#include "lib/journal.h"
#include "lib/student_report.h"
#include "lib/group_report.h"
#include "lib/subject_report.h"
#include "lib/student.h"
#include "lib/teacher.h"
#include "lib/group.h"
#include "lib/subject.h"
#include "lib/grade.h"
#include "lib/lab_grade.h"
#include "lib/exam_grade.h"
#include "lib/test_grade.h"
#include "lib/coursework_grade.h"
#include "lib/add_student_dialog.h"
#include "lib/add_teacher_dialog.h"
#include "lib/add_group_dialog.h"
#include "lib/add_subject_dialog.h"
#include "lib/add_grade_dialog.h"
#include "lib/edit_student_dialog.h"
#include "lib/edit_subject_dialog.h"
#include "lib/edit_teacher_dialog.h"
#include "lib/edit_group_dialog.h"

#include <QStatusBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include <QDebug>
#include <QHeaderView>
#include <QCloseEvent>
#include <QFileDialog>
#include <QTextStream>
#include <ctime>

MainWindow::MainWindow(Journal* journal, QWidget* parent) : QMainWindow(parent), journal(journal) {
    if (journal == nullptr) {
        throw std::runtime_error("Journal не может быть пустым");
    }

    setWindowTitle("Электронный журнал успеваемости");
    resize(1000, 700);
    createMenuBar();

    tabWidget = new QTabWidget(this);
    tabWidget->addTab(createStudentsTab(), "Студенты");
    tabWidget->addTab(createTeachersTab(), "Преподаватели");
    tabWidget->addTab(createGroupsTab(), "Группы");
    tabWidget->addTab(createSubjectsTab(), "Предметы");
    tabWidget->addTab(createGradesTab(), "Оценки");
    tabWidget->addTab(createReportsTab(), "Отчёты");

    setCentralWidget(tabWidget);
    statusBar()->showMessage(QString("Загружено: %1 студентов, %2 групп, %3 предметов").arg(journal->getAllStudents().size())
                                 .arg(journal->getAllGroups().size()).arg(journal->getAllSubjects().size()));
}

// Меню
void MainWindow::createMenuBar() {
    QMenu* fileMenu = menuBar()->addMenu("Файл");

    QAction* saveAction = fileMenu->addAction("Сохранить в БД");
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSaveToDatabase);

    QAction* loadAction = fileMenu->addAction("Загрузить из БД");
    connect(loadAction, &QAction::triggered, this, &MainWindow::onLoadFromDatabase);

    fileMenu->addSeparator();

    QAction* exitAction = fileMenu->addAction("Выход");
    connect(exitAction, &QAction::triggered, this, &QMainWindow::close);
}

void MainWindow::onSaveToDatabase() {
    try {
        journal->saveToDatabase();
        statusBar()->showMessage("Данные сохранены в БД", 3000);
        QMessageBox::information(this, "Успех", "Данные успешно сохранены в базу данных!");
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка сохранения", e.what());
    }
}

void MainWindow::onLoadFromDatabase() {
    try {
        journal->loadFromDatabase();
        refreshStudentsTable();
        populateTeachersTable();
        populateGroupsTable();
        populateSubjectsTable();
        updateGradeCombos();
        populateGradesTable();
        updateReportEntityCombo();

        statusBar()->showMessage(QString("Загружено: %1 студентов, %2 групп, %3 предметов").arg(journal->getAllStudents().size())
                                     .arg(journal->getAllGroups().size()).arg(journal->getAllSubjects().size()), 3000);
        QMessageBox::information(this, "Успех", "Данные загружены из БД!");
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка загрузки", e.what());
    }
}

// Студенты
QWidget* MainWindow::createStudentsTab() {
    QWidget* tab = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(tab);

    QLabel* title = new QLabel("Список студентов");
    title->setStyleSheet("font-size: 18px; font-weight: bold;");
    layout->addWidget(title);

    studentsTable = new QTableWidget();
    studentsTable->setColumnCount(5);
    studentsTable->setHorizontalHeaderLabels({"ID", "ФИО", "Телефон", "Email", "Группа"});
    studentsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    studentsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    studentsTable->horizontalHeader()->setStretchLastSection(true);
    layout->addWidget(studentsTable);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QPushButton* addBtn = new QPushButton("Добавить студента");
    QPushButton* removeBtn = new QPushButton("Удалить студента");
    QPushButton* editBtn = new QPushButton("Редактировать");

    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddStudent);
    connect(removeBtn, &QPushButton::clicked, this, &MainWindow::onRemoveStudent);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::onEditStudent);

    buttonLayout->addWidget(addBtn);
    buttonLayout->addWidget(removeBtn);
    buttonLayout->addWidget(editBtn);
    buttonLayout->addStretch();
    layout->addLayout(buttonLayout);

    populateStudentsTable();

    return tab;
}

void MainWindow::populateStudentsTable() {
    studentsTable->setRowCount(0);
    std::vector<Student*> students = journal->getAllStudents();
    studentsTable->setRowCount(students.size());
    for (size_t i = 0; i < students.size(); ++i) {
        Student* student = students[i];
        studentsTable->setItem(i, 0, new QTableWidgetItem(QString::number(student->getId())));
        studentsTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(student->getFullName())));
        studentsTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(student->getPhoneNumber())));
        studentsTable->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(student->getEmail())));
        studentsTable->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(student->getGroupNumber())));
    }

    studentsTable->resizeColumnsToContents();
}

void MainWindow::refreshStudentsTable() {
    populateStudentsTable();
    statusBar()->showMessage(QString("Студентов: %1").arg(journal->getAllStudents().size()), 3000);
}

void MainWindow::onAddStudent() {
    AddStudentDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        try {
            if (dialog.getFirstName().isEmpty() || dialog.getLastName().isEmpty() ||
                dialog.getPhone().isEmpty() || dialog.getEmail().isEmpty() ||
                dialog.getGroupNumber().isEmpty()) {
                QMessageBox::warning(this, "Внимание", "Все поля кроме отчества обязательны");
                return;
            }
            if (!journal->isStudentEmailUnique(dialog.getEmail().toStdString())) {
                QMessageBox::warning(this, "Ошибка", "Студент с таким email уже существует");
                return;
            }

            auto student = std::make_unique<Student>(
                dialog.getFirstName().toStdString(),
                dialog.getLastName().toStdString(),
                dialog.getMiddleName().toStdString(),
                dialog.getPhone().toStdString(),
                dialog.getEmail().toStdString(),
                dialog.getGroupNumber().toStdString()
                );

            Student* studentPtr = student.get();
            std::string groupNumber = dialog.getGroupNumber().toStdString();

            journal->addStudent(std::move(student));

            Group* group = journal->findGroupByNumber(groupNumber);
            if (group != nullptr) {
                group->addStudent(studentPtr);
            }
            refreshStudentsTable();
            populateGroupsTable();
            updateReportEntityCombo();
            updateGradeCombos();
            statusBar()->showMessage("Студент добавлен", 3000);
        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Ошибка добавления", e.what());
        }
    }
}

void MainWindow::onRemoveStudent() {
    int row = studentsTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите студента для удаления");
        return;
    }

    unsigned int studentId = studentsTable->item(row, 0)->text().toUInt();

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Подтверждение",
        QString("Удалить студента с ID %1?").arg(studentId), QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        try {
            journal->removeStudentWithGroup(studentId);
            refreshStudentsTable();
            populateGroupsTable();
            updateReportEntityCombo();
            updateGradeCombos();
            statusBar()->showMessage("Студент удалён", 3000);
        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Ошибка удаления", e.what());
        }
    }
}

void MainWindow::onEditStudent() {
    int row = studentsTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите студента для редактирования");
        return;
    }

    unsigned int studentId = studentsTable->item(row, 0)->text().toUInt();
    Student* student = journal->findStudentById(studentId);

    if (student == nullptr) {
        QMessageBox::critical(this, "Ошибка", "Студент не найден");
        return;
    }

    EditStudentDialog dialog(student, this);

    if (dialog.exec() == QDialog::Accepted) {
        try {
            if (dialog.getFirstName().isEmpty() || dialog.getLastName().isEmpty() ||
                dialog.getPhone().isEmpty() || dialog.getEmail().isEmpty() ||
                dialog.getGroupNumber().isEmpty()) {
                QMessageBox::warning(this, "Внимание", "Все поля кроме отчества обязательны");
                return;
            }
            journal->updateStudent(
                studentId,
                dialog.getFirstName().toStdString(),
                dialog.getLastName().toStdString(),
                dialog.getMiddleName().toStdString(),
                dialog.getPhone().toStdString(),
                dialog.getEmail().toStdString(),
                dialog.getGroupNumber().toStdString()
                );
            refreshStudentsTable();
            populateGroupsTable();
            updateReportEntityCombo();
            statusBar()->showMessage("Студент обновлён", 3000);

        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Ошибка редактирования", e.what());
        }
    }
}

// Преподаватели
QWidget* MainWindow::createTeachersTab() {
    QWidget* tab = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(tab);

    QLabel* title = new QLabel("Список преподавателей");
    title->setStyleSheet("font-size: 18px; font-weight: bold;");
    layout->addWidget(title);

    teachersTable = new QTableWidget();
    teachersTable->setColumnCount(6);
    teachersTable->setHorizontalHeaderLabels({"ID", "ФИО", "Телефон", "Email", "Кафедра", "Степень/Звание"});
    teachersTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    teachersTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    teachersTable->horizontalHeader()->setStretchLastSection(true);
    layout->addWidget(teachersTable);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QPushButton* addBtn = new QPushButton("Добавить преподавателя");
    QPushButton* removeBtn = new QPushButton("Удалить");
    QPushButton* editBtn = new QPushButton("Редактировать");

    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddTeacher);
    connect(removeBtn, &QPushButton::clicked, this, &MainWindow::onRemoveTeacher);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::onEditTeacher);

    buttonLayout->addWidget(addBtn);
    buttonLayout->addWidget(removeBtn);
    buttonLayout->addWidget(editBtn);
    buttonLayout->addStretch();
    layout->addLayout(buttonLayout);

    populateTeachersTable();
    return tab;
}

void MainWindow::populateTeachersTable() {
    teachersTable->setRowCount(0);
    std::vector<Teacher*> teachers = journal->getAllTeachers();
    teachersTable->setRowCount(teachers.size());

    for (size_t i = 0; i < teachers.size(); ++i) {
        Teacher* t = teachers[i];
        teachersTable->setItem(i, 0, new QTableWidgetItem(QString::number(t->getId())));
        teachersTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(t->getFullName())));
        teachersTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(t->getPhoneNumber())));
        teachersTable->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(t->getEmail())));
        teachersTable->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(t->getDepartment())));
        teachersTable->setItem(i, 5, new QTableWidgetItem((QString::fromStdString(t->getAcademicDegree()) + " / " +
                                          QString::fromStdString(t->getAcademicTitle()))));
    }
    teachersTable->resizeColumnsToContents();
}

void MainWindow::onAddTeacher() {
    AddTeacherDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        try {
            if (dialog.getFirstName().isEmpty() || dialog.getLastName().isEmpty() ||
                dialog.getPhone().isEmpty() || dialog.getEmail().isEmpty() ||
                dialog.getDepartment().isEmpty()) {
                QMessageBox::warning(this, "Внимание", "Все поля кроме отчества, степени и звания обязательны");
                return;
            }

            auto teacher = std::make_unique<Teacher>(
                dialog.getFirstName().toStdString(),
                dialog.getLastName().toStdString(),
                dialog.getMiddleName().toStdString(),
                dialog.getPhone().toStdString(),
                dialog.getEmail().toStdString(),
                dialog.getDepartment().toStdString(),
                dialog.getAcademicDegree().toStdString(),
                dialog.getAcademicTitle().toStdString()
                );

            journal->addTeacher(std::move(teacher));
            populateTeachersTable();
            populateSubjectsTable();
            statusBar()->showMessage("Преподаватель добавлен", 3000);
        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Ошибка добавления", e.what());
        }
    }
}

void MainWindow::onRemoveTeacher() {
    int row = teachersTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите преподавателя для удаления");
        return;
    }
    unsigned int id = teachersTable->item(row, 0)->text().toUInt();
    auto reply = QMessageBox::question(this, "Подтверждение",
                    QString("Удалить преподавателя с ID %1?").arg(id), QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        try {
            journal->removeTeacher(id);
            populateTeachersTable();
            populateSubjectsTable();
            statusBar()->showMessage("Преподаватель удалён", 3000);
        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Ошибка", e.what());
        }
    }
}

void MainWindow::onEditTeacher() {
    int row = teachersTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "Внимание", "Выберите преподавателя"); return; }
    unsigned int id = teachersTable->item(row, 0)->text().toUInt();
    Teacher* t = journal->findTeacherById(id);
    if (!t) return;

    EditTeacherDialog dialog(t, this);
    if (dialog.exec() == QDialog::Accepted) {
        try {
            journal->updateTeacher(id,
                                   dialog.getFirstName().toStdString(), dialog.getLastName().toStdString(),
                                   dialog.getMiddleName().toStdString(), dialog.getPhone().toStdString(),
                                   dialog.getEmail().toStdString(), dialog.getDepartment().toStdString(),
                                   dialog.getDegree().toStdString(), dialog.getTitle().toStdString());
            populateTeachersTable();
            populateSubjectsTable();
            statusBar()->showMessage("Преподаватель обновлён", 3000);
        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Ошибка", e.what());
        }
    }
}

// Группы
QWidget* MainWindow::createGroupsTab() {
    QWidget* tab = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(tab);

    QLabel* title = new QLabel("Список групп");
    title->setStyleSheet("font-size: 18px; font-weight: bold;");
    layout->addWidget(title);

    groupsTable = new QTableWidget();
    groupsTable->setColumnCount(4);
    groupsTable->setHorizontalHeaderLabels({"Номер", "Факультет", "Семестр", "Кол-во студентов"});
    groupsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    groupsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    groupsTable->horizontalHeader()->setStretchLastSection(true);
    layout->addWidget(groupsTable);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QPushButton* addBtn = new QPushButton("Добавить группу");
    QPushButton* removeBtn = new QPushButton("Удалить");
    QPushButton* editBtn = new QPushButton("Редактировать");

    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddGroup);
    connect(removeBtn, &QPushButton::clicked, this, &MainWindow::onRemoveGroup);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::onEditGroup);

    buttonLayout->addWidget(addBtn);
    buttonLayout->addWidget(removeBtn);
    buttonLayout->addWidget(editBtn);
    buttonLayout->addStretch();
    layout->addLayout(buttonLayout);

    populateGroupsTable();
    return tab;
}

void MainWindow::populateGroupsTable() {
    groupsTable->setRowCount(0);
    std::vector<Group*> groups = journal->getAllGroups();
    groupsTable->setRowCount(groups.size());

    for (size_t i = 0; i < groups.size(); ++i) {
        Group* g = groups[i];
        groupsTable->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(g->getNumber())));
        groupsTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(g->getFaculty())));
        groupsTable->setItem(i, 2, new QTableWidgetItem(QString::number(g->getSemNumber())));
        groupsTable->setItem(i, 3, new QTableWidgetItem(QString::number(g->getSize())));
    }
    groupsTable->resizeColumnsToContents();
}

void MainWindow::onAddGroup() {
    AddGroupDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        try {
            if (dialog.getNumber().isEmpty() || dialog.getFaculty().isEmpty()) {
                QMessageBox::warning(this, "Внимание", "Номер группы и факультет обязательны");
                return;
            }
            auto group = std::make_unique<Group>(
                dialog.getNumber().toStdString(),
                dialog.getFaculty().toStdString(),
                dialog.getSemNumber()
                );

            journal->addGroupWithStudents(std::move(group));

            populateGroupsTable();
            refreshStudentsTable();
            updateReportEntityCombo();
            statusBar()->showMessage("Группа добавлена", 3000);
        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Ошибка", e.what());
        }
    }
}

void MainWindow::onRemoveGroup() {
    int row = groupsTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите группу");
        return;
    }
    std::string number = groupsTable->item(row, 0)->text().toStdString();
    auto reply = QMessageBox::question(this, "Подтверждение",
                                       QString("Удалить группу %1?").arg(QString::fromStdString(number)),
                                       QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        try {
            journal->removeGroup(number);
            populateGroupsTable();
            refreshStudentsTable();
            updateReportEntityCombo();
            statusBar()->showMessage("Группа удалена", 3000);
        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Ошибка", e.what());
        }
    }
}

void MainWindow::onEditGroup() {
    int row = groupsTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "Внимание", "Выберите группу"); return; }
    std::string number = groupsTable->item(row, 0)->text().toStdString();
    Group* g = journal->findGroupByNumber(number);
    if (!g) return;

    EditGroupDialog dialog(g, this);
    if (dialog.exec() == QDialog::Accepted) {
        try {
            journal->updateGroup(number, dialog.getFaculty().toStdString(), dialog.getSemNumber());
            populateGroupsTable();
            statusBar()->showMessage("Группа обновлена", 3000);
        } catch (const std::exception& e) {
            QMessageBox::critical(this, "Ошибка", e.what());
        }
    }
}

// Предметы
QWidget* MainWindow::createSubjectsTab() {
    QWidget* tab = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(tab);

    QLabel* title = new QLabel("Список предметов");
    title->setStyleSheet("font-size: 18px; font-weight: bold;");
    layout->addWidget(title);

    subjectsTable = new QTableWidget();
    subjectsTable->setColumnCount(5);
    subjectsTable->setHorizontalHeaderLabels({"ID", "Название", "Тип", "Часы", "Лектор"});
    subjectsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    subjectsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    subjectsTable->horizontalHeader()->setStretchLastSection(true);
    layout->addWidget(subjectsTable);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QPushButton* addBtn = new QPushButton("Добавить предмет");
    QPushButton* removeBtn = new QPushButton("Удалить");
    QPushButton* editBtn = new QPushButton("Редактировать");

    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddSubject);
    connect(removeBtn, &QPushButton::clicked, this, &MainWindow::onRemoveSubject);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::onEditSubject);

    buttonLayout->addWidget(addBtn);
    buttonLayout->addWidget(removeBtn);
    buttonLayout->addWidget(editBtn);
    buttonLayout->addStretch();
    layout->addLayout(buttonLayout);

    populateSubjectsTable();
    return tab;
}

void MainWindow::populateSubjectsTable() {
    subjectsTable->setRowCount(0);
    std::vector<Subject*> subjects = journal->getAllSubjects();
    subjectsTable->setRowCount(subjects.size());

    QStringList gradeTypes = {"Экзамен", "Зачёт", "Курсовая"};

    for (size_t i = 0; i < subjects.size(); ++i) {
        Subject* s = subjects[i];
        subjectsTable->setItem(i, 0, new QTableWidgetItem(QString::number(s->getId())));
        subjectsTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(s->getName())));
        subjectsTable->setItem(i, 2, new QTableWidgetItem(gradeTypes[static_cast<int>(s->getGradeType())]));
        subjectsTable->setItem(i, 3, new QTableWidgetItem(QString::number(s->getHours())));

        QString lectorName = "—";
        if (s->getLector() != nullptr) {
            lectorName = QString::fromStdString(s->getLector()->getFullName());
        }
        subjectsTable->setItem(i, 4, new QTableWidgetItem(lectorName));
    }
    subjectsTable->resizeColumnsToContents();
}

void MainWindow::onAddSubject() {
    AddSubjectDialog dialog(journal, this);
    if (dialog.exec() == QDialog::Accepted) {
        try {
            if (dialog.getName().isEmpty()) {
                QMessageBox::warning(this, "Внимание", "Название предмета обязательно");
                return;
            }

            GradeType gradeType = static_cast<GradeType>(dialog.getGradeType());

            auto subject = std::make_unique<Subject>(
                dialog.getName().toStdString(),
                gradeType,
                dialog.getHours()
                );

            unsigned int lectorId = dialog.getLectorId();
            if (lectorId != 0) {
                Teacher* lector = journal->findTeacherById(lectorId);
                if (lector != nullptr) {
                    subject->setLector(lector);
                }
            }

            journal->addSubject(std::move(subject));
            populateSubjectsTable();
            updateReportEntityCombo();
            updateGradeCombos();
            statusBar()->showMessage("Предмет добавлен", 3000);
        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Ошибка", e.what());
        }
    }
}

void MainWindow::onRemoveSubject() {
    int row = subjectsTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите предмет");
        return;
    }
    unsigned int id = subjectsTable->item(row, 0)->text().toUInt();
    auto reply = QMessageBox::question(this, "Подтверждение",
                            QString("Удалить предмет с ID %1?").arg(id), QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        try {
            journal->removeSubject(id);
            populateSubjectsTable();
            updateReportEntityCombo();
            updateGradeCombos();
            statusBar()->showMessage("Предмет удалён", 3000);
        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Ошибка", e.what());
        }
    }
}

void MainWindow::onEditSubject() {
    int row = subjectsTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите предмет для редактирования");
        return;
    }

    unsigned int subjectId = subjectsTable->item(row, 0)->text().toUInt();
    Subject* subject = journal->findSubjectById(subjectId);

    if (subject == nullptr) {
        QMessageBox::critical(this, "Ошибка", "Предмет не найден");
        return;
    }

    EditSubjectDialog dialog(journal, subject, this);

    if (dialog.exec() == QDialog::Accepted) {
        try {
            if (dialog.getName().isEmpty()) {
                QMessageBox::warning(this, "Внимание", "Название предмета обязательно");
                return;
            }

            GradeType gradeType = static_cast<GradeType>(dialog.getGradeType());

            journal->updateSubject(
                subjectId,
                dialog.getName().toStdString(),
                gradeType,
                dialog.getHours(),
                dialog.getLectorId()
                );

            populateSubjectsTable();
            updateReportEntityCombo();
            statusBar()->showMessage("Предмет обновлён", 3000);

        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Ошибка редактирования", e.what());
        }
    }
}

// Оценки
QWidget* MainWindow::createGradesTab() {
    QWidget* tab = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(tab);

    QLabel* title = new QLabel("Работа с оценками");
    title->setStyleSheet("font-size: 18px; font-weight: bold;");
    layout->addWidget(title);

    // Выбор студента и предмета
    QHBoxLayout* comboLayout = new QHBoxLayout();
    comboLayout->addWidget(new QLabel("Студент:"));
    gradeStudentCombo = new QComboBox();
    comboLayout->addWidget(gradeStudentCombo);

    comboLayout->addWidget(new QLabel("Предмет:"));
    gradeSubjectCombo = new QComboBox();
    comboLayout->addWidget(gradeSubjectCombo);
    comboLayout->addStretch();
    layout->addLayout(comboLayout);

    // Кнопки управления
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QPushButton* addBtn = new QPushButton("Добавить оценку");
    QPushButton* removeBtn = new QPushButton("Удалить оценку");
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddGrade);
    connect(removeBtn, &QPushButton::clicked, this, &MainWindow::onRemoveGrade);
    buttonLayout->addWidget(addBtn);
    buttonLayout->addWidget(removeBtn);
    buttonLayout->addStretch();
    layout->addLayout(buttonLayout);

    // Таблица оценок
    gradesTable = new QTableWidget();
    gradesTable->setColumnCount(6);
    gradesTable->setHorizontalHeaderLabels({"Тип", "Дата", "Значение", "Сдано", "Доп. инфо", "Комментарий"});
    gradesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    gradesTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    gradesTable->horizontalHeader()->setStretchLastSection(true);
    layout->addWidget(gradesTable);

    // Заполняем комбобоксы
    updateGradeCombos();
    connect(gradeStudentCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onGradeStudentChanged);
    connect(gradeSubjectCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onGradeSubjectChanged);

    // Заполняем таблицу
    populateGradesTable();

    return tab;
}

void MainWindow::updateGradeCombos() {
    gradeStudentCombo->clear();
    gradeSubjectCombo->clear();

    std::vector<Student*> students = journal->getAllStudents();
    for (Student* student : students) {
        QString display = QString::fromStdString(student->getFullName()) +
                          " (ID: " + QString::number(student->getId()) + ")";
        gradeStudentCombo->addItem(display, QVariant(student->getId()));
    }

    std::vector<Subject*> subjects = journal->getAllSubjects();
    for (Subject* subject : subjects) {
        QString display = QString::fromStdString(subject->getName()) +
                          " (ID: " + QString::number(subject->getId()) + ")";
        gradeSubjectCombo->addItem(display, QVariant(subject->getId()));
    }
}

void MainWindow::populateGradesTable() {
    gradesTable->setRowCount(0);

    if (gradeStudentCombo->count() == 0 || gradeSubjectCombo->count() == 0) {
        return;
    }

    unsigned int studentId = gradeStudentCombo->currentData().toUInt();
    unsigned int subjectId = gradeSubjectCombo->currentData().toUInt();

    std::vector<Grade*> grades = journal->getStudentGrades(studentId, subjectId);
    gradesTable->setRowCount(grades.size());

    QStringList gradeTypes = {"Экзамен", "Зачёт", "Лабораторная", "Курсовая"};

    for (size_t i = 0; i < grades.size(); ++i) {
        Grade* grade = grades[i];

        // Тип
        gradesTable->setItem(i, 0, new QTableWidgetItem(gradeTypes[static_cast<int>(grade->getType())]));

        // Дата
        std::time_t date = grade->getDate();
        std::tm* timeInfo = std::localtime(&date);
        char dateStr[20];
        std::strftime(dateStr, sizeof(dateStr), "%d.%m.%Y %H:%M", timeInfo);
        gradesTable->setItem(i, 1, new QTableWidgetItem(QString(dateStr)));

        // Значение
        double value = grade->getNumericValue();
        gradesTable->setItem(i, 2, new QTableWidgetItem(QString::number(value, 'f', 2)));

        // Сдано
        gradesTable->setItem(i, 3, new QTableWidgetItem(grade->isPassed() ? "Да" : "Нет"));

        // Доп. инфо
        QString extraInfo = "";
        if (grade->getType() == GradeType::LAB) {
            const LabGrade* lab = dynamic_cast<const LabGrade*>(grade);
            if (lab) {
                extraInfo = "Лаба №" + QString::number(lab->getLabNumber());
            }
        }
        else if (grade->getType() == GradeType::COURSEWORK) {
            const CourseworkGrade* cw = dynamic_cast<const CourseworkGrade*>(grade);
            if (cw) {
                extraInfo = QString::fromStdString(cw->getTopic());
            }
        }
        gradesTable->setItem(i, 4, new QTableWidgetItem(extraInfo));

        // Комментарий
        gradesTable->setItem(i, 5, new QTableWidgetItem(QString::fromStdString(grade->getComment())));
    }

    gradesTable->resizeColumnsToContents();
}

void MainWindow::onGradeStudentChanged() {
    populateGradesTable();
}

void MainWindow::onGradeSubjectChanged() {
    populateGradesTable();
}

void MainWindow::onAddGrade() {
    AddGradeDialog dialog(journal, this);
    if (dialog.exec() == QDialog::Accepted) {
        try {
            unsigned int studentId = dialog.getStudentId();
            unsigned int subjectId = dialog.getSubjectId();
            int gradeType = dialog.getGradeType();

            std::time_t now = std::time(nullptr);
            std::string comment = dialog.getComment().toStdString();

            std::unique_ptr<Grade> grade;

            if (gradeType == 0) {  // Exam
                grade = std::make_unique<ExamGrade>(
                    studentId, subjectId, now, comment,
                    dialog.getValue(), dialog.getPassed()
                    );
            }
            else if (gradeType == 1) {  // Test
                grade = std::make_unique<TestGrade>(
                    studentId, subjectId, now, comment,
                    dialog.getPassed()
                    );
            }
            else if (gradeType == 2) {  // Lab
                grade = std::make_unique<LabGrade>(
                    studentId, subjectId, now, comment,
                    dialog.getLabNumber(), dialog.getValue(), dialog.getPassed()
                    );
            }
            else if (gradeType == 3) {  // Coursework
                grade = std::make_unique<CourseworkGrade>(
                    studentId, subjectId, now, comment,
                    dialog.getTopic().toStdString(), dialog.getValue(), dialog.getPassed()
                    );
            }

            journal->addGrade(studentId, subjectId, std::move(grade));
            populateGradesTable();
            statusBar()->showMessage("Оценка добавлена", 3000);

        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Ошибка добавления", e.what());
        }
    }
}

void MainWindow::onRemoveGrade() {
    int row = gradesTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите оценку для удаления");
        return;
    }

    if (gradeSubjectCombo->count() == 0) {
        return;
    }

    unsigned int subjectId = gradeSubjectCombo->currentData().toUInt();

    auto reply = QMessageBox::question(this, "Подтверждение",
                                "Удалить выбранную оценку?", QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        try {
            journal->removeGrade(subjectId, row);
            populateGradesTable();
            statusBar()->showMessage("Оценка удалена", 3000);
        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Ошибка удаления", e.what());
        }
    }
}

// Отчёты
QWidget* MainWindow::createReportsTab() {
    QWidget* tab = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(tab);

    QLabel* title = new QLabel("Формирование отчётов");
    title->setStyleSheet("font-size: 18px; font-weight: bold;");
    layout->addWidget(title);

    // Выбор типа отчёта
    QHBoxLayout* typeLayout = new QHBoxLayout();
    typeLayout->addWidget(new QLabel("Тип отчёта:"));

    reportTypeCombo = new QComboBox();
    reportTypeCombo->addItem("По студенту");
    reportTypeCombo->addItem("По группе");
    reportTypeCombo->addItem("По предмету");
    typeLayout->addWidget(reportTypeCombo);
    typeLayout->addStretch();
    layout->addLayout(typeLayout);

    // Выбор сущности
    QHBoxLayout* entityLayout = new QHBoxLayout();
    entityLayout->addWidget(new QLabel("Выберите:"));

    reportEntityCombo = new QComboBox();
    entityLayout->addWidget(reportEntityCombo);
    entityLayout->addStretch();
    layout->addLayout(entityLayout);

    // Кнопки
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QPushButton* generateBtn = new QPushButton("Сформировать отчёт");
    saveReportBtn = new QPushButton("Сохранить отчёт в файл");
    saveReportBtn->setEnabled(false);

    connect(generateBtn, &QPushButton::clicked, this, &MainWindow::onGenerateReport);
    connect(saveReportBtn, &QPushButton::clicked, this, &MainWindow::onSaveReport);

    buttonLayout->addWidget(generateBtn);
    buttonLayout->addWidget(saveReportBtn);
    buttonLayout->addStretch();
    layout->addLayout(buttonLayout);

    // Область отображения отчёта
    reportTextEdit = new QTextEdit();
    reportTextEdit->setReadOnly(true);
    reportTextEdit->setFont(QFont("Consolas", 10));
    layout->addWidget(reportTextEdit);

    updateReportEntityCombo();
    connect(reportTypeCombo, &QComboBox::currentIndexChanged, this, &MainWindow::onReportTypeChanged);

    return tab;
}

void MainWindow::updateReportEntityCombo() {
    reportEntityCombo->clear();

    int reportType = reportTypeCombo->currentIndex();

    if (reportType == 0) {
        std::vector<Student*> students = journal->getAllStudents();
        for (Student* student : students) {
            QString display = QString::fromStdString(student->getFullName()) +
                              " (ID: " + QString::number(student->getId()) + ")";
            reportEntityCombo->addItem(display, QVariant(student->getId()));
        }
    }
    else if (reportType == 1) {
        std::vector<Group*> groups = journal->getAllGroups();
        for (Group* group : groups) {
            reportEntityCombo->addItem(QString::fromStdString(group->getNumber()));
        }
    }
    else if (reportType == 2) {
        std::vector<Subject*> subjects = journal->getAllSubjects();
        for (Subject* subject : subjects) {
            QString display = QString::fromStdString(subject->getName()) +
                              " (ID: " + QString::number(subject->getId()) + ")";
            reportEntityCombo->addItem(display, QVariant(subject->getId()));
        }
    }
}

void MainWindow::onReportTypeChanged() {
    updateReportEntityCombo();
    reportTextEdit->clear();
}

void MainWindow::onGenerateReport() {
    if (reportEntityCombo->count() == 0) {
        QMessageBox::warning(this, "Внимание", "Нет данных для формирования отчёта");
        saveReportBtn->setEnabled(false);
        return;
    }

    try {
        int reportType = reportTypeCombo->currentIndex();
        reportTextEdit->clear();
        QString text;

        if (reportType == 0) {
            unsigned int studentId = reportEntityCombo->currentData().toUInt();
            auto report = journal->createStudentReport(studentId);
            report->generate();
            text = report->getReportText();
        }
        else if (reportType == 1) {
            std::string groupNumber = reportEntityCombo->currentText().toStdString();
            auto report = journal->createGroupReport(groupNumber);
            report->generate();
            text = report->getReportText();

        }
        else if (reportType == 2) {
            unsigned int subjectId = reportEntityCombo->currentData().toUInt();
            auto report = journal->createSubjectReport(subjectId);
            report->generate();
            text = report->getReportText();
        }

        reportTextEdit->setText(text);
        saveReportBtn->setEnabled(true);
        statusBar()->showMessage("Отчёт сформирован", 3000);
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка формирования отчёта", e.what());
    }
}

void MainWindow::onSaveReport() {
    if (reportTextEdit->toPlainText().isEmpty()) {
        QMessageBox::warning(this, "Внимание", "Сначала сформируйте отчёт");
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(this,
        "Сохранить отчёт",
        QString(),
        "Текстовые файлы (*.txt);;Все файлы (*)"
        );

    if (fileName.isEmpty()) {
        return;
    }

    if (!fileName.endsWith(".txt", Qt::CaseInsensitive)) {
        fileName += ".txt";
    }

    try {
        QFile file(fileName);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            throw std::runtime_error("Не удалось открыть файл для записи");
        }

        QTextStream out(&file);
        out.setEncoding(QStringConverter::Utf8);
        out << reportTextEdit->toPlainText();
        file.close();

        statusBar()->showMessage("Отчёт сохранён: " + fileName, 5000);
        QMessageBox::information(this, "Успех",
                                QString("Отчёт успешно сохранён в файл:\n%1").arg(fileName));
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка сохранения", e.what());
    }
}

void MainWindow::closeEvent(QCloseEvent* event) {
    try {
        journal->saveToDatabase();
        statusBar()->showMessage("Данные автоматически сохранены", 3000);

        event->accept();

    }
    catch (const std::exception& e) {
        QMessageBox::StandardButton reply = QMessageBox::question(this, "Ошибка сохранения",
            QString("Не удалось сохранить данные в БД:\n%1\n\n"
                    "Всё равно закрыть приложение?").arg(e.what()),
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

        if (reply == QMessageBox::Yes) {
            event->accept();
        }
        else {
            event->ignore();
        }
    }
}