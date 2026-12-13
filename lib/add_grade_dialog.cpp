#include "add_grade_dialog.h"
#include "journal.h"
#include "student.h"
#include "subject.h"

AddGradeDialog::AddGradeDialog(Journal* journal, QWidget* parent)
    : QDialog(parent), journal(journal) {

    setWindowTitle("Добавить оценку");
    resize(450, 350);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QFormLayout* formLayout = new QFormLayout();

    // Выбор студента
    studentCombo = new QComboBox();
    std::vector<Student*> students = journal->getAllStudents();
    for (Student* student : students) {
        QString display = QString::fromStdString(student->getFullName()) + 
                         " (ID: " + QString::number(student->getId()) + ")";
        studentCombo->addItem(display, QVariant(student->getId()));
    }
    formLayout->addRow("Студент:", studentCombo);

    // Выбор предмета
    subjectCombo = new QComboBox();
    std::vector<Subject*> subjects = journal->getAllSubjects();
    for (Subject* subject : subjects) {
        QString display = QString::fromStdString(subject->getName()) + 
                         " (ID: " + QString::number(subject->getId()) + ")";
        subjectCombo->addItem(display, QVariant(subject->getId()));
    }
    formLayout->addRow("Предмет:", subjectCombo);

    // Выбор типа оценки
    gradeTypeCombo = new QComboBox();
    gradeTypeCombo->addItem("Экзамен");
    gradeTypeCombo->addItem("Зачёт");
    gradeTypeCombo->addItem("Лабораторная");
    gradeTypeCombo->addItem("Курсовая работа");
    formLayout->addRow("Тип оценки:", gradeTypeCombo);

    mainLayout->addLayout(formLayout);

    // Стек полей
    fieldsStack = new QStackedWidget();
    createFields();
    mainLayout->addWidget(fieldsStack);

    // Комментарий
    commentEdit = new QLineEdit();
    mainLayout->addWidget(new QLabel("Комментарий:"));
    mainLayout->addWidget(commentEdit);

    // Кнопки
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QPushButton* okBtn = new QPushButton("Добавить");
    QPushButton* cancelBtn = new QPushButton("Отмена");

    connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    connect(gradeTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AddGradeDialog::onGradeTypeChanged);

    buttonLayout->addWidget(okBtn);
    buttonLayout->addWidget(cancelBtn);
    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);

    onGradeTypeChanged(0);
}

void AddGradeDialog::createFields() {
    // ExamGrade
    QWidget* examWidget = new QWidget();
    QFormLayout* examLayout = new QFormLayout(examWidget);
    examValueSpin = new QDoubleSpinBox();
    examValueSpin->setMinimum(2.0);
    examValueSpin->setMaximum(5.0);
    examValueSpin->setValue(5.0);
    examValueSpin->setSingleStep(1.0);
    examPassedCheck = new QCheckBox("Сдано");
    examPassedCheck->setChecked(true);
    examLayout->addRow("Оценка:", examValueSpin);
    examLayout->addRow(examPassedCheck);
    fieldsStack->addWidget(examWidget);

    // TestGrade
    QWidget* testWidget = new QWidget();
    QFormLayout* testLayout = new QFormLayout(testWidget);
    testPassedCheck = new QCheckBox("Зачтено");
    testPassedCheck->setChecked(true);
    testLayout->addRow(testPassedCheck);
    fieldsStack->addWidget(testWidget);

    // LabGrade
    QWidget* labWidget = new QWidget();
    QFormLayout* labLayout = new QFormLayout(labWidget);
    labNumberSpin = new QSpinBox();
    labNumberSpin->setMinimum(1);
    labNumberSpin->setMaximum(100);
    labNumberSpin->setValue(1);
    labValueSpin = new QDoubleSpinBox();
    labValueSpin->setMinimum(0.0);
    labValueSpin->setMaximum(10.0);
    labValueSpin->setValue(10.0);
    labValueSpin->setSingleStep(1.0);
    labPassedCheck = new QCheckBox("Сдано");
    labPassedCheck->setChecked(true);
    labLayout->addRow("Номер лабы:", labNumberSpin);
    labLayout->addRow("Оценка:", labValueSpin);
    labLayout->addRow(labPassedCheck);
    fieldsStack->addWidget(labWidget);

    // CourseworkGrade
    QWidget* cwWidget = new QWidget();
    QFormLayout* cwLayout = new QFormLayout(cwWidget);
    courseworkTopicEdit = new QLineEdit();
    courseworkValueSpin = new QDoubleSpinBox();
    courseworkValueSpin->setMinimum(2.0);
    courseworkValueSpin->setMaximum(5.0);
    courseworkValueSpin->setValue(5.0);
    courseworkValueSpin->setSingleStep(1.0);
    courseworkPassedCheck = new QCheckBox("Защищено");
    courseworkPassedCheck->setChecked(true);
    cwLayout->addRow("Тема:", courseworkTopicEdit);
    cwLayout->addRow("Оценка:", courseworkValueSpin);
    cwLayout->addRow(courseworkPassedCheck);
    fieldsStack->addWidget(cwWidget);
}

void AddGradeDialog::onGradeTypeChanged(int index) {
    fieldsStack->setCurrentIndex(index);
}

unsigned int AddGradeDialog::getStudentId() const {
    return studentCombo->currentData().toUInt();
}

unsigned int AddGradeDialog::getSubjectId() const {
    return subjectCombo->currentData().toUInt();
}

int AddGradeDialog::getGradeType() const {
    return gradeTypeCombo->currentIndex();
}

double AddGradeDialog::getValue() const {
    int type = getGradeType();
    if (type == 0) return examValueSpin->value();
    if (type == 2) return labValueSpin->value();
    if (type == 3) return courseworkValueSpin->value();
    return 0.0;
}

bool AddGradeDialog::getPassed() const {
    int type = getGradeType();
    if (type == 0) return examPassedCheck->isChecked();
    if (type == 1) return testPassedCheck->isChecked();
    if (type == 2) return labPassedCheck->isChecked();
    if (type == 3) return courseworkPassedCheck->isChecked();
    return false;
}

unsigned int AddGradeDialog::getLabNumber() const {
    return static_cast<unsigned int>(labNumberSpin->value());
}

QString AddGradeDialog::getTopic() const {
    return courseworkTopicEdit->text();
}

QString AddGradeDialog::getComment() const {
    return commentEdit->text();
}