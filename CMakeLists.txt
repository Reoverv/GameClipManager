cmake_minimum_required(VERSION 3.16)

project(clipManager VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)



find_package(Qt6 REQUIRED COMPONENTS Quick)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS Sql)
find_package(MpvQt REQUIRED)

qt_standard_project_setup(REQUIRES 6.8)

set(CMAKE_AUTORCC ON)

qt_add_executable(appclipManager
        src/main.cpp
)

qt_add_qml_module(appclipManager
        URI clipManager
        VERSION 1.0

        QML_FILES
        qml/Main.qml
        qml/ClipInfoView.qml
        qml/ClipListView.qml

        SOURCES
        src/ffmpeg/FfmpegService.h
        src/ffmpeg/FfmpegService.cpp
        src/mainwindow.h src/mainwindow.cpp
        src/gamecliplist.h src/gamecliplist.cpp
        src/mpv/MpvItem.cpp
        src/mpv/MpvItem.h
        src/mpv/mpvProperties.h

        RESOURCES
        resources/images/resources.qrc
)

target_include_directories(appclipManager PRIVATE src/mpv)



# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.



target_link_libraries(appclipManager
        PRIVATE
        Qt6::Quick
        Qt6::Widgets
        Qt6::Sql
        MpvQt::MpvQt
)

include(GNUInstallDirs)
install(TARGETS appclipManager
        BUNDLE DESTINATION .
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
