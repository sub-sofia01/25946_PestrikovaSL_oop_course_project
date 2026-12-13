#include "edit_group_dialog.h"
#include "group.h"

EditGroupDialog::EditGroupDialog(Group* group, QWidget* parent) : QDialog(parent) {
    setWindowTitle("Редактировать группу");
    resize(350, 200);
    QVBoxLayout* main = new QVBoxLayout(this);
    QFormLayout* form = new QFormLayout();

    numberEdit = new QLineEdit(QString::fromStdString(group->getNumber()));
    numberEdit->setReadOnly(true);
    facultyEdit = new QLineEdit(QString::fromStdString(group->getFaculty()));
    semSpin = new QSpinBox();
    semSpin->setRange(1, 10);
    semSpin->setValue(group->getSemNumber());

    form->addRow("Номер группы:", numberEdit);
    form->addRow("Факультет:", facultyEdit);
    form->addRow("Семестр:", semSpin);
    main->addLayout(form);

    QHBoxLayout* btns = new QHBoxLayout();
    QPushButton* ok = new QPushButton("Сохранить");
    QPushButton* cancel = new QPushButton("Отмена");
    connect(ok, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    btns->addWidget(ok); btns->addWidget(cancel); btns->addStretch();
    main->addLayout(btns);
}

QString EditGroupDialog::getNumber() const { return numberEdit->text(); }
QString EditGroupDialog::getFaculty() const { return facultyEdit->text(); }
unsigned int EditGroupDialog::getSemNumber() const { return semSpin->value(); }