#include "edit_subject_dialog.h"
#include "journal.h"
#include "subject.h"
#include "teacher.h"

EditSubjectDialog::EditSubjectDialog(Journal* journal, Subject* subject, QWidget* parent)
    : QDialog(parent), journal(journal) {

    setWindowTitle("Редактировать предмет");
    resize(400, 250);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QFormLayout* formLayout = new QFormLayout();

    // Название
    nameEdit = new QLineEdit(QString::fromStdString(subject->getName()));
    formLayout->addRow("Название:", nameEdit);

    // Тип контроля
    gradeTypeCombo = new QComboBox();
    gradeTypeCombo->addItem("Экзамен");
    gradeTypeCombo->addItem("Зачёт");
    gradeTypeCombo->addItem("Лабораторная");
    gradeTypeCombo->addItem("Курсовая работа");
    gradeTypeCombo->setCurrentIndex(static_cast<int>(subject->getGradeType()));
    formLayout->addRow("Тип контроля:", gradeTypeCombo);

    // Часы
    hoursSpin = new QSpinBox();
    hoursSpin->setMinimum(1);
    hoursSpin->setMaximum(1000);
    hoursSpin->setValue(subject->getHours());
    formLayout->addRow("Часов:", hoursSpin);

    // Лектор
    lectorCombo = new QComboBox();
    lectorCombo->addItem("-- Не выбран --", QVariant(0));
    
    std::vector<Teacher*> teachers = journal->getAllTeachers();
    for (Teacher* teacher : teachers) {
        QString display = QString::fromStdString(teacher->getFullName());
        lectorCombo->addItem(display, QVariant(teacher->getId()));
    }

    // Устанавливаем текущего лектора
    if (subject->getLector() != nullptr) {
        unsigned int lectorId = subject->getLector()->getId();
        for (int i = 0; i < lectorCombo->count(); ++i) {
            if (lectorCombo->itemData(i).toUInt() == lectorId) {
                lectorCombo->setCurrentIndex(i);
                break;
            }
        }
    }
    formLayout->addRow("Лектор:", lectorCombo);

    mainLayout->addLayout(formLayout);

    // Кнопки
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

QString EditSubjectDialog::getName() const { return nameEdit->text(); }
int EditSubjectDialog::getGradeType() const { return gradeTypeCombo->currentIndex(); }
unsigned int EditSubjectDialog::getHours() const { return hoursSpin->value(); }
unsigned int EditSubjectDialog::getLectorId() const { return lectorCombo->currentData().toUInt(); }