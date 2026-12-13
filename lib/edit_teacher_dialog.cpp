#include "edit_teacher_dialog.h"
#include "teacher.h"

EditTeacherDialog::EditTeacherDialog(Teacher* teacher, QWidget* parent) : QDialog(parent) {
    setWindowTitle("Редактировать преподавателя");
    resize(400, 400);
    QVBoxLayout* main = new QVBoxLayout(this);
    QFormLayout* form = new QFormLayout();

    firstNameEdit = new QLineEdit(QString::fromStdString(teacher->getFirstName()));
    lastNameEdit = new QLineEdit(QString::fromStdString(teacher->getLastName()));
    middleNameEdit = new QLineEdit(QString::fromStdString(teacher->getMiddleName()));
    phoneEdit = new QLineEdit(QString::fromStdString(teacher->getPhoneNumber()));
    emailEdit = new QLineEdit(QString::fromStdString(teacher->getEmail()));
    departmentEdit = new QLineEdit(QString::fromStdString(teacher->getDepartment()));
    degreeEdit = new QLineEdit(QString::fromStdString(teacher->getAcademicDegree()));
    titleEdit = new QLineEdit(QString::fromStdString(teacher->getAcademicTitle()));

    form->addRow("Имя:", firstNameEdit); form->addRow("Фамилия:", lastNameEdit);
    form->addRow("Отчество:", middleNameEdit); form->addRow("Телефон:", phoneEdit);
    form->addRow("Email:", emailEdit); form->addRow("Кафедра:", departmentEdit);
    form->addRow("Степень:", degreeEdit); form->addRow("Звание:", titleEdit);
    main->addLayout(form);

    QHBoxLayout* btns = new QHBoxLayout();
    QPushButton* ok = new QPushButton("Сохранить");
    QPushButton* cancel = new QPushButton("Отмена");
    connect(ok, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    btns->addWidget(ok); btns->addWidget(cancel); btns->addStretch();
    main->addLayout(btns);
}

QString EditTeacherDialog::getFirstName() const { return firstNameEdit->text(); }
QString EditTeacherDialog::getLastName() const { return lastNameEdit->text(); }
QString EditTeacherDialog::getMiddleName() const { return middleNameEdit->text(); }
QString EditTeacherDialog::getPhone() const { return phoneEdit->text(); }
QString EditTeacherDialog::getEmail() const { return emailEdit->text(); }
QString EditTeacherDialog::getDepartment() const { return departmentEdit->text(); }
QString EditTeacherDialog::getDegree() const { return degreeEdit->text(); }
QString EditTeacherDialog::getTitle() const { return titleEdit->text(); }