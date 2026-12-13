#pragma once

#include <QMainWindow>
#include <QTabWidget>
#include <QTableWidget>
#include <QTextEdit>
#include <QComboBox>
#include <QPushButton>

class Journal;

/**
 * \file mainwindow.h
 * \brief Declaration of the MainWindow class
 * 
 * Contains the definition of the main graphical user interface (GUI) window 
 * for the electronic gradebook application.
 */

/**
 * \class MainWindow
 * \brief Main GUI window of the application
 * 
 * Inherits from QMainWindow and manages all user interactions. 
 * It displays data in tables, handles CRUD operations (Create, Read, Update, Delete) 
 * for students, teachers, groups, subjects, and grades via dialog windows. 
 * It also handles report generation and database saving/loading with error handling (try-catch).
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

protected:
    /**
     * \brief Handles the window close event
     * 
     * Attempts to automatically save data to the database before closing. 
     * If saving fails, it asks the user for confirmation to close anyway.
     * \param event The close event
     */
    void closeEvent(QCloseEvent* event) override;

private:
    Journal* journal; ///< Pointer to the main journal object (does not own it)

    QTabWidget* tabWidget; ///< Main tab widget containing all application sections

    // Tables for displaying data
    QTableWidget* studentsTable;  ///< Table widget for students
    QTableWidget* teachersTable;  ///< Table widget for teachers
    QTableWidget* groupsTable;    ///< Table widget for study groups
    QTableWidget* subjectsTable;  ///< Table widget for subjects
    QTableWidget* gradesTable;    ///< Table widget for grades

    // Widgets for the grades tab
    QComboBox* gradeStudentCombo;  ///< Combo box to select a student for grading
    QComboBox* gradeSubjectCombo;  ///< Combo box to select a subject for grading

    // Widgets for the reports tab
    QComboBox* reportTypeCombo;    ///< Combo box to select the report type (Student, Group, Subject)
    QComboBox* reportEntityCombo;  ///< Combo box to select the specific entity for the report
    QTextEdit* reportTextEdit;     ///< Read-only text area to display the generated report
    QPushButton* saveReportBtn;    ///< Button to save the report to a text file

    // UI Creation methods
    QWidget* createStudentsTab();   ///< Creates and returns the Students tab UI
    QWidget* createTeachersTab();   ///< Creates and returns the Teachers tab UI
    QWidget* createGroupsTab();     ///< Creates and returns the Groups tab UI
    QWidget* createSubjectsTab();   ///< Creates and returns the Subjects tab UI
    QWidget* createGradesTab();     ///< Creates and returns the Grades tab UI
    QWidget* createReportsTab();    ///< Creates and returns the Reports tab UI

    // Data population methods
    void populateStudentsTable();   ///< Fills the students table with data from the journal
    void refreshStudentsTable();    ///< Refreshes the students table and updates the status bar
    void populateTeachersTable();   ///< Fills the teachers table with data from the journal
    void populateGroupsTable();     ///< Fills the groups table with data from the journal
    void populateSubjectsTable();   ///< Fills the subjects table with data from the journal
    void populateGradesTable();     ///< Fills the grades table based on selected student and subject

    // Update methods
    void updateGradeCombos();       ///< Updates the student and subject combo boxes in the grades tab
    void updateReportEntityCombo(); ///< Updates the entity combo box based on the selected report type

    // Menu creation
    void createMenuBar();           ///< Creates the top menu bar (File: Save, Load, Exit)

private slots:
    // Database operations
    void onSaveToDatabase(); ///< Slot: Saves all data to the database
    void onLoadFromDatabase(); ///< Slot: Loads all data from the database and refreshes UI

    // Student operations
    void onAddStudent();    ///< Slot: Opens dialog to add a new student
    void onRemoveStudent(); ///< Slot: Removes the selected student
    void onEditStudent();   ///< Slot: Opens dialog to edit the selected student

    // Teacher operations
    void onAddTeacher();    ///< Slot: Opens dialog to add a new teacher
    void onRemoveTeacher(); ///< Slot: Removes the selected teacher
    void onEditTeacher();   ///< Slot: Opens dialog to edit the selected teacher

    // Group operations
    void onAddGroup();      ///< Slot: Opens dialog to add a new group
    void onRemoveGroup();   ///< Slot: Removes the selected group
    void onEditGroup();     ///< Slot: Opens dialog to edit the selected group

    // Subject operations
    void onAddSubject();    ///< Slot: Opens dialog to add a new subject
    void onRemoveSubject(); ///< Slot: Removes the selected subject
    void onEditSubject();   ///< Slot: Opens dialog to edit the selected subject

    // Grade operations
    void onAddGrade();          ///< Slot: Opens dialog to add a new grade
    void onRemoveGrade();       ///< Slot: Removes the selected grade
    void onGradeStudentChanged(); ///< Slot: Refreshes grades table when student selection changes
    void onGradeSubjectChanged(); ///< Slot: Refreshes grades table when subject selection changes

    // Report operations
    void onGenerateReport();  ///< Slot: Generates and displays the selected report
    void onReportTypeChanged(); ///< Slot: Updates the entity combo box when report type changes
    void onSaveReport();      ///< Slot: Opens file dialog to save the generated report to a .txt file

public:
    /**
     * \brief Constructor
     * 
     * Initializes the main window, sets up the menu bar, creates all tabs, 
     * and populates the initial data.
     * 
     * \param journal Pointer to the main journal object
     * \param parent Parent QWidget (default is nullptr)
     * \throws std::runtime_error If the journal pointer is nullptr
     */
    explicit MainWindow(Journal* journal, QWidget* parent = nullptr);

    /**
     * \brief Default destructor
     */
    ~MainWindow() override = default;
};