#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>

class Group;

/**
 * \file edit_group_dialog.h
 * \brief Declaration of the EditGroupDialog class
 * 
 * Contains the definition of the Qt dialog window for editing an existing 
 * study group in the electronic gradebook.
 */

/**
 * \class EditGroupDialog
 * \brief Qt dialog window for editing a study group
 * 
 * Allows the user to view and edit a group's faculty and semester number. 
 * The group number is displayed for reference but cannot be changed.
 */
class EditGroupDialog : public QDialog {
    Q_OBJECT
private:
    QLineEdit* numberEdit; ///< Line edit for the group number
    QLineEdit* facultyEdit; ///< Line edit for the faculty name
    QSpinBox* semSpin; ///< Spin box for the semester number (range 1-10)

public:
    /**
     * \brief Constructor
     * 
     * Initializes the dialog UI and pre-fills the input fields 
     * with the current data from the provided Group object.
     * 
     * \param group Pointer to the Group object to edit
     * \param parent Parent QWidget (default is nullptr)
     */
    explicit EditGroupDialog(Group* group, QWidget* parent = nullptr);

    /**
     * \brief Gets the group number
     * \return Group number as a QString (read-only value)
     */
    QString getNumber() const;

    /**
     * \brief Gets the entered or updated faculty name
     * \return Faculty name as a QString
     */
    QString getFaculty() const;

    /**
     * \brief Gets the entered or updated semester number
     * \return Semester number as an unsigned integer
     */
    unsigned int getSemNumber() const;
};