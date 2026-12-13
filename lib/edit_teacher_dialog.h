#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>

class Teacher;

/**
 * \file edit_teacher_dialog.h
 * \brief Declaration of the EditTeacherDialog class
 * 
 * Contains the definition of the Qt dialog window for editing an existing 
 * teacher's information in the electronic gradebook.
 */

/**
 * \class EditTeacherDialog
 * \brief Qt dialog window for editing a teacher
 * 
 * Allows the user to view and modify a teacher's personal details and academic information.
 * Previously fills all input fields with the current data from the provided Teacher object.
 */
class EditTeacherDialog : public QDialog {
    Q_OBJECT
private:
    QLineEdit *firstNameEdit; ///< Line edit for the first name
    QLineEdit *lastNameEdit; ///< Line edit for the last name
    QLineEdit *middleNameEdit; ///< Line edit for the middle name
    QLineEdit *phoneEdit; ///< Line edit for the phone number
    QLineEdit *emailEdit; ///< Line edit for the email address
    QLineEdit *departmentEdit; ///< Line edit for the department name
    QLineEdit *degreeEdit; ///< Line edit for the academic degree
    QLineEdit *titleEdit; ///< Line edit for the academic title

public:
    /**
     * \brief Constructor
     * 
     * Initializes the dialog UI and pre-fills all input fields 
     * with the current data from the provided Teacher object.
     * 
     * \param teacher Pointer to the Teacher object to edit
     * \param parent Parent QWidget (default is nullptr)
     */
    explicit EditTeacherDialog(Teacher* teacher, QWidget* parent = nullptr);

    /**
     * \brief Gets the entered or updated first name
     * \return First name as a QString
     */
    QString getFirstName() const;

    /**
     * \brief Gets the entered or updated last name
     * \return Last name as a QString
     */
    QString getLastName() const;

    /**
     * \brief Gets the entered or updated middle name
     * \return Middle name as a QString
     */
    QString getMiddleName() const;

    /**
     * \brief Gets the entered or updated phone number
     * \return Phone number as a QString
     */
    QString getPhone() const;

    /**
     * \brief Gets the entered or updated email address
     * \return Email address as a QString
     */
    QString getEmail() const;

    /**
     * \brief Gets the entered or updated department name
     * \return Department name as a QString
     */
    QString getDepartment() const;

    /**
     * \brief Gets the entered or updated academic degree
     * \return Academic degree as a QString
     */
    QString getDegree() const;

    /**
     * \brief Gets the entered or updated academic title
     * \return Academic title as a QString
     */
    QString getTitle() const;
};