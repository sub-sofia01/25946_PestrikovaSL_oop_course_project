#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>

/**
 * \file add_group_dialog.h
 * \brief Declaration of the AddGroupDialog class
 * 
 * Contains the definition of the Qt dialog window for adding a new study group 
 * to the electronic gradebook.
 */

/**
 * \class AddGroupDialog
 * \brief Qt dialog window for adding a study group
 * 
 * Allows the user to input the group number, faculty name, and semester number.
 * Provides simple getter methods to retrieve the entered data after the dialog is accepted.
 */
class AddGroupDialog : public QDialog {
    Q_OBJECT

private:
    QLineEdit* numberEdit; ///< Line edit for the group number
    QLineEdit* facultyEdit; ///< Line edit for the faculty name
    QSpinBox* semNumberSpin; ///< Spin box for the semester number (range 1-10)

public:
    /**
     * \brief Constructor
     * 
     * Initializes the dialog UI with input fields and OK/Cancel buttons.
     * 
     * \param parent Parent QWidget (default is nullptr)
     */
    explicit AddGroupDialog(QWidget* parent = nullptr);

    /**
     * \brief Gets the entered group number
     * \return Group number as a QString
     */
    QString getNumber() const;

    /**
     * \brief Gets the entered faculty name
     * \return Faculty name as a QString
     */
    QString getFaculty() const;

    /**
     * \brief Gets the entered semester number
     * \return Semester number as an unsigned integer
     */
    unsigned int getSemNumber() const;
};