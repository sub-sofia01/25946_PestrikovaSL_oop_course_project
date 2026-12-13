cmake_minimum_required(VERSION 3.16)

project(Journal VERSION 1.0 LANGUAGES CXX)

# Стандарт C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt настройки
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Режим сборки по умолчанию: Debug
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# Опция для включения тестов
option(BUILD_TESTS "Build unit tests with Google Test" OFF)

# Флаги для покрытия кода (gcov) — только в Debug режиме
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --coverage -fprofile-arcs -ftest-coverage")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --coverage")
endif()

# Находим Qt
find_package(Qt6 REQUIRED COMPONENTS Widgets Sql Core)

# Библиотека бизнес-логики
add_library(JournalLib STATIC
    lib/person.cpp
    lib/student.cpp
    lib/teacher.cpp
    lib/group.cpp
    lib/subject.cpp
    lib/grade.cpp
    lib/exam_grade.cpp
    lib/test_grade.cpp
    lib/lab_grade.cpp
    lib/coursework_grade.cpp
    lib/report.cpp
    lib/student_report.cpp
    lib/group_report.cpp
    lib/subject_report.cpp
    lib/database_manager.cpp
    lib/data_storage.cpp
    lib/grade_factory.cpp
    lib/grade_service.cpp
    lib/report_service.cpp
    lib/journal.cpp
    lib/add_student_dialog.cpp
    lib/add_teacher_dialog.cpp
    lib/add_group_dialog.cpp
    lib/add_subject_dialog.cpp
    lib/add_grade_dialog.cpp
    lib/edit_student_dialog.cpp
    lib/edit_teacher_dialog.cpp
    lib/edit_group_dialog.cpp
    lib/edit_subject_dialog.cpp
)

target_include_directories(JournalLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(JournalLib PUBLIC
    Qt6::Widgets
    Qt6::Sql
)

# Основное приложение
add_executable(Journal
    main.cpp
    mainwindow.cpp
)

target_link_libraries(Journal PRIVATE
    JournalLib
)

# Тесты
if(BUILD_TESTS)
    message(STATUS "Building tests...")

    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()

    add_executable(JournalTests
        tests/test_main.cpp
        tests/test_student.cpp
        tests/test_group.cpp
        tests/test_subject.cpp
        tests/test_grade.cpp
        tests/test_journal.cpp
        tests/test_grade_service.cpp
        tests/test_report_service.cpp
        tests/test_student_report.cpp
        tests/test_group_report.cpp
        tests/test_subject_report.cpp
    )

    target_link_libraries(JournalTests PRIVATE
        JournalLib
        GTest::gtest
        Qt6::Core
    )

    target_include_directories(JournalTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

    add_test(NAME JournalTests COMMAND JournalTests)
else()
    message(STATUS "Tests are disabled. Use -DBUILD_TESTS=ON to enable.")
endif()