cmake_minimum_required(VERSION 3.16)

project(Serial_Port_Acquire VERSION 0.1 LANGUAGES CXX)

set(CMAKE_PREFIX_PATH "/home/renbaian/Qt/6.5.0/gcc_64")

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets SerialPort)

set(QT_VERSION_MAJOR ${Qt6_VERSION_MAJOR})
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui Widgets SerialPort)
#find_package(Qt6 REQUIRED COMPONENTS SerialPort)
#find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets SerialPort)



message("QT_VERSION_MAJOR = |${QT_VERSION_MAJOR}|")

set(PROJECT_SOURCES
        main.cpp
        mainwindowg.cpp
        mainwindowg.h
        mainwindowg.ui
)

##target_link_libraries(Serial_Port_Acquire PRIVATE
#    Qt6::Core
#    Qt6::Gui
#    Qt6::Widgets
#   Qt6::SerialPort # <-- 核心：把串口模块绑定给你的程序
#)



if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(Serial_Port_Acquire
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET Serial_Port_Acquire APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(Serial_Port_Acquire SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(Serial_Port_Acquire
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(Serial_Port_Acquire PRIVATE Qt${QT_VERSION_MAJOR}::Widgets
                      Qt${QT_VERSION_MAJOR}::SerialPort )



# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if("${QT_VERSION}" VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.Serial_Port_Acquire)
endif()
set_target_properties(Serial_Port_Acquire PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS Serial_Port_Acquire
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(Serial_Port_Acquire)
endif()
