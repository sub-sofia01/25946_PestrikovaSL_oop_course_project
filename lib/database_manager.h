#pragma once

#include <QSqlDatabase>
#include <QString>
#include <vector>
#include <memory>
#include "my_exception.h"

class Student;
class Teacher;
class Subject;
class Group;

/**
 * \file database_manager.h
 * \brief Declaration of the DatabaseManager class
 * 
 * Contains the definition of the class responsible for SQLite database operations using the Qt framework.
 */

/**
 * \class DatabaseManager
 * \brief Class for managing SQLite database operations
 * 
 * Handles creating tables, saving, and loading all gradebook entities (students, teachers, groups, subjects, grades).
 * Uses Qt's QSqlDatabase and QSqlQuery.
 */
class DatabaseManager {
private:
    QSqlDatabase db; ///< Qt database connection object
    QString dbPath; ///< Path to the SQLite database file
    QString connectionName; ///< Name of the database connection

    /**
     * \brief Opens the database connection
     * \throws MyException if the database cannot be opened
     */
    void openDatabase();

    /**
     * \brief Creates necessary tables in the database if they do not exist
     */
    void createTables();

    /**
     * \brief Executes a raw SQL query
     * \param sql SQL query string
     * \throws MyException if the query execution fails
     */
    void execQuery(const QString& sql);

public:
    /**
     * \brief Constructor
     * 
     * \param dbPath Path to the SQLite database file
     * \throws MyException if the database cannot be opened during initialization
     */
    DatabaseManager(const QString& dbPath);

    /**
     * \brief Destructor
     * 
     * Closes the database connection if it is open.
     */
    ~DatabaseManager();

    /**
     * \brief Initializes the database connection and creates tables if needed
     */
    void initialize();

    /**
     * \brief Checks if the database connection is open
     * \return true if open, false otherwise
     */
    bool isOpen() const;

    // Students

    /**
     * \brief Saves a list of students to the database
     * \param students Vector of pointers to Student objects
     * \throws MyException if saving fails
     */
    void saveStudents(const std::vector<Student*>& students);

    /**
     * \brief Loads all students from the database
     * \return Vector of unique pointers to loaded Student objects
     * \throws MyException if loading fails
     */
    std::vector<std::unique_ptr<Student>> loadStudents();

    // Teachers

    /**
     * \brief Saves a list of teachers to the database
     * \param teachers Vector of pointers to Teacher objects
     * \throws MyException if saving fails
     */
    void saveTeachers(const std::vector<Teacher*>& teachers);

    /**
     * \brief Loads all teachers from the database
     * \return Vector of unique pointers to loaded Teacher objects
     * \throws MyException if loading fails
     */
    std::vector<std::unique_ptr<Teacher>> loadTeachers();

    // Groups

    /**
     * \brief Saves groups and their student links to the database
     * \param groups Vector of pointers to Group objects
     * \throws MyException if saving fails
     */
    void saveGroups(const std::vector<Group*>& groups);

    /**
     * \brief Loads groups and links them to existing students
     * \param students Vector of pointers to already loaded Student objects
     * \return Vector of unique pointers to loaded Group objects
     * \throws MyException if loading fails
     */
    std::vector<std::unique_ptr<Group>> loadGroups(const std::vector<Student*>& students);

    // Subjects

    /**
     * \brief Saves subjects to the database
     * \param subjects Vector of pointers to Subject objects
     * \throws MyException if saving fails
     */
    void saveSubjects(const std::vector<Subject*>& subjects);

    /**
     * \brief Loads subjects and assigns lecturers from the provided list
     * \param teachers Vector of pointers to already loaded Teacher objects
     * \return Vector of unique pointers to loaded Subject objects
     * \throws MyException if loading fails
     */
    std::vector<std::unique_ptr<Subject>> loadSubjects(const std::vector<Teacher*>& teachers);

    // Grades

    /**
     * \brief Saves all grades for the given subjects to the database
     * \param subjects Vector of pointers to Subject objects containing grades
     * \throws MyException if saving fails
     */
    void saveGrades(const std::vector<Subject*>& subjects);

    /**
     * \brief Loads grades and attaches them to the corresponding subjects
     * \param subjects Vector of pointers to Subject objects to attach grades to
     * \throws MyException if loading fails
     */
    void loadGrades(const std::vector<Subject*>& subjects);


    /**
     * \brief Deletes all data from all database tables
     * \throws MyException if the deletion query fails
     */
    void clearAll();
};