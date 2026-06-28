cmake_minimum_required(VERSION 3.16)
project(LibraryManagementSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(library_system
    main.cpp
    Date.cpp
    LibraryException.cpp
    LibraryItem.cpp
    Book.cpp
    Magazine.cpp
    DVD.cpp
    ResearchPaper.cpp
    User.cpp
    Student.cpp
    Teacher.cpp
    Library.cpp
)
