#include "add_group_dialog.h"

AddGroupDialog::AddGroupDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle("Добавить группу");
    resize(350, 200);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QFormLayout* formLayout = new QFormLayout();

    numberEdit = new QLineEdit();
    facultyEdit = new QLineEdit();
    semNumberSpin = new QSpinBox();
    semNumberSpin->setMinimum(1);
    semNumberSpin->setMaximum(10);
    semNumberSpin->setValue(1);

    formLayout->addRow("Номер группы:", numberEdit);
    formLayout->addRow("Факультет:", facultyEdit);
    formLayout->addRow("Номер семестра:", semNumberSpin);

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

QString AddGroupDialog::getNumber() const { return numberEdit->text(); }
QString AddGroupDialog::getFaculty() const { return facultyEdit->text(); }
unsigned int AddGroupDialog::getSemNumber() const { return semNumberSpin->value(); }