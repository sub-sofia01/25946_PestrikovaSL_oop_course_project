#include "add_teacher_dialog.h"

AddTeacherDialog::AddTeacherDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle("Добавить преподавателя");
    resize(400, 400);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QFormLayout* formLayout = new QFormLayout();

    firstNameEdit = new QLineEdit();
    lastNameEdit = new QLineEdit();
    middleNameEdit = new QLineEdit();
    phoneEdit = new QLineEdit();
    emailEdit = new QLineEdit();
    departmentEdit = new QLineEdit();
    degreeEdit = new QLineEdit();
    titleEdit = new QLineEdit();

    formLayout->addRow("Имя:", firstNameEdit);
    formLayout->addRow("Фамилия:", lastNameEdit);
    formLayout->addRow("Отчество:", middleNameEdit);
    formLayout->addRow("Телефон:", phoneEdit);
    formLayout->addRow("Email:", emailEdit);
    formLayout->addRow("Кафедра:", departmentEdit);
    formLayout->addRow("Учёная степень:", degreeEdit);
    formLayout->addRow("Учёное звание:", titleEdit);

    mainLayout->addLayout(formLayout);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QPushButton* okBtn = new QPushButton("Добавить");
    QPushButton* cancelBtn = new QPushButton("Отмена");

    connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    buttonLayout->addWidget(okBtn);
    buttonLayout->addWidget(cancelBtn);
    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);
}

QString AddTeacherDialog::getFirstName() const { return firstNameEdit->text(); }
QString AddTeacherDialog::getLastName() const { return lastNameEdit->text(); }
QString AddTeacherDialog::getMiddleName() const { return middleNameEdit->text(); }
QString AddTeacherDialog::getPhone() const { return phoneEdit->text(); }
QString AddTeacherDialog::getEmail() const { return emailEdit->text(); }
QString AddTeacherDialog::getDepartment() const { return departmentEdit->text(); }
QString AddTeacherDialog::getAcademicDegree() const { return degreeEdit->text(); }
QString AddTeacherDialog::getAcademicTitle() const { return titleEdit->text(); }