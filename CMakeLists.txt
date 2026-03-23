cmake_minimum_required(VERSION 3.16)

project(mapper VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Sql)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appmapper
    src/main.cpp
    src/Database.h
    src/Database.cpp
    src/BookModel.h
    src/BookModel.cpp
    src/domain/Author.h
    src/domain/Genre.h
    src/domain/Book.h
    src/mapper/AuthorMapper.h
    src/mapper/AuthorMapper.cpp
    src/mapper/GenreMapper.h
    src/mapper/GenreMapper.cpp
    src/mapper/BookMapper.h
    src/mapper/BookMapper.cpp
)

qt_add_qml_module(appmapper
    URI mapper
    VERSION 1.0
    QML_FILES
        qml/Main.qml
    SOURCES
)

set_target_properties(appmapper PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_include_directories(appmapper PRIVATE src)

target_link_libraries(appmapper
    PRIVATE Qt6::Quick Qt6::Sql
)

include(GNUInstallDirs)
install(TARGETS appmapper
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
