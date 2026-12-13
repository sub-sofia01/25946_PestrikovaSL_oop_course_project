#include "edit_student_dialog.h"
#include "student.h"

EditStudentDialog::EditStudentDialog(Student* student, QWidget* parent)
    : QDialog(parent) {

    setWindowTitle("Редактировать студента");
    resize(400, 300);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QFormLayout* formLayout = new QFormLayout();

    firstNameEdit = new QLineEdit(QString::fromStdString(student->getFirstName()));
    lastNameEdit = new QLineEdit(QString::fromStdString(student->getLastName()));
    middleNameEdit = new QLineEdit(QString::fromStdString(student->getMiddleName()));
    phoneEdit = new QLineEdit(QString::fromStdString(student->getPhoneNumber()));
    emailEdit = new QLineEdit(QString::fromStdString(student->getEmail()));
    groupEdit = new QLineEdit(QString::fromStdString(student->getGroupNumber()));

    formLayout->addRow("Имя:", firstNameEdit);
    formLayout->addRow("Фамилия:", lastNameEdit);
    formLayout->addRow("Отчество:", middleNameEdit);
    formLayout->addRow("Телефон:", phoneEdit);
    formLayout->addRow("Email:", emailEdit);
    formLayout->addRow("Группа:", groupEdit);

    mainLayout->addLayout(formLayout);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QPushButton* okBtn = new QPushButton("Сохранить");
    QPushButton* cancelBtn = new QPushButton("Отмена");

    connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    buttonLayout->addWidget(okBtn);
    buttonLayout->addWidget(cancelBtn);
    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);
}

QString EditStudentDialog::getFirstName() const { return firstNameEdit->text(); }
QString EditStudentDialog::getLastName() const { return lastNameEdit->text(); }
QString EditStudentDialog::getMiddleName() const { return middleNameEdit->text(); }
QString EditStudentDialog::getPhone() const { return phoneEdit->text(); }
QString EditStudentDialog::getEmail() const { return emailEdit->text(); }
QString EditStudentDialog::getGroupNumber() const { return groupEdit->text(); }