cmake_minimum_required (VERSION 3.12)
project(objectfindtool)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

if (WIN32)
    #编译使用utf8文件
    add_compile_options("$<$<C_COMPILER_ID:MSVC>:/utf-8>")
    add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")
endif()

if (DEFINED QT_VERSION_MAJOR)
    find_package(Qt${QT_VERSION_MAJOR} COMPONENTS
            Core
            Gui
            Widgets
            REQUIRED)
else()
    find_package(QT NAMES Qt6 Qt5 COMPONENTS
            Core
            Gui
            Widgets
            REQUIRED)
    find_package(Qt${QT_VERSION_MAJOR} COMPONENTS
            Core
            Gui
            Widgets
            REQUIRED)
endif()

if (QT_VERSION_MAJOR EQUAL 6)
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
endif()

add_library(${PROJECT_NAME} INTERFACE)

target_include_directories(${PROJECT_NAME}
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(${PROJECT_NAME}
    INTERFACE
        Qt${QT_VERSION_MAJOR}::Core
        Qt${QT_VERSION_MAJOR}::Gui
        Qt${QT_VERSION_MAJOR}::Widgets
)

add_executable(${PROJECT_NAME}-test WIN32
        test/main.cpp

        test/widget.h

        src/objectfindtool.h
)

target_link_libraries(${PROJECT_NAME}-test
    PRIVATE
        ${PROJECT_NAME}
)