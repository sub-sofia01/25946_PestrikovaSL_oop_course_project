#include "add_student_dialog.h"

AddStudentDialog::AddStudentDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle("Добавить студента");
    resize(400, 300);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    QFormLayout* formLayout = new QFormLayout();

    firstNameEdit = new QLineEdit();
    lastNameEdit = new QLineEdit();
    middleNameEdit = new QLineEdit();
    phoneEdit = new QLineEdit();
    emailEdit = new QLineEdit();
    groupEdit = new QLineEdit();

    formLayout->addRow("Имя:", firstNameEdit);
    formLayout->addRow("Фамилия:", lastNameEdit);
    formLayout->addRow("Отчество:", middleNameEdit);
    formLayout->addRow("Телефон:", phoneEdit);
    formLayout->addRow("Email:", emailEdit);
    formLayout->addRow("Группа:", groupEdit);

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

QString AddStudentDialog::getFirstName() const {
    return firstNameEdit->text();
}

QString AddStudentDialog::getLastName() const {
    return lastNameEdit->text();
}

QString AddStudentDialog::getMiddleName() const {
    return middleNameEdit->text();
}

QString AddStudentDialog::getPhone() const {
    return phoneEdit->text();
}

QString AddStudentDialog::getEmail() const {
    return emailEdit->text();
}

QString AddStudentDialog::getGroupNumber() const {
    return groupEdit->text();
}