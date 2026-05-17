cmake_minimum_required(VERSION 3.16)

project(SimpleNotepad LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(SimpleNotepad
    main.cpp
    main_window.h
    main_window.cpp
    notepad_exception.h
    spell_checker.h
    spell_checker.cpp
    spell_checker_highlighter.h
    spell_checker_highlighter.cpp
    find_replace_dialog.h
    find_replace_dialog.cpp
    word_frequency_dialog.h
    word_frequency_dialog.cpp
    text_transform.h
    text_transform.cpp
    sort.h
)

target_link_libraries(SimpleNotepad PRIVATE Qt6::Widgets)

if(WIN32)
    set_target_properties(SimpleNotepad PROPERTIES WIN32_EXECUTABLE TRUE)
endif()
