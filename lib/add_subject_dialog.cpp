#include "add_subject_dialog.h"
#include "journal.h"
#include "teacher.h"

AddSubjectDialog::AddSubjectDialog(Journal* journal, QWidget* parent)
    : QDialog(parent), journal(journal) {

    setWindowTitle("Добавить предмет");
    resize(400, 250);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QFormLayout* formLayout = new QFormLayout();

    nameEdit = new QLineEdit();
    gradeTypeCombo = new QComboBox();
    gradeTypeCombo->addItem("Экзамен");
    gradeTypeCombo->addItem("Зачёт");
    gradeTypeCombo->addItem("Курсовая работа");

    hoursSpin = new QSpinBox();
    hoursSpin->setMinimum(1);
    hoursSpin->setMaximum(1000);
    hoursSpin->setValue(72);

    lectorCombo = new QComboBox();
    lectorCombo->addItem("-- Не выбран --", QVariant(0));
    std::vector<Teacher*> teachers = journal->getAllTeachers();
    for (Teacher* teacher : teachers) {
        QString display = QString::fromStdString(teacher->getFullName());
        lectorCombo->addItem(display, QVariant(teacher->getId()));
    }

    formLayout->addRow("Название:", nameEdit);
    formLayout->addRow("Тип контроля:", gradeTypeCombo);
    formLayout->addRow("Часов:", hoursSpin);
    formLayout->addRow("Лектор:", lectorCombo);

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

QString AddSubjectDialog::getName() const { return nameEdit->text(); }
int AddSubjectDialog::getGradeType() const { return gradeTypeCombo->currentIndex(); }
unsigned int AddSubjectDialog::getHours() const { return hoursSpin->value(); }
unsigned int AddSubjectDialog::getLectorId() const { return lectorCombo->currentData().toUInt(); }