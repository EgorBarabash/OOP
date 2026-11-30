cmake_minimum_required(VERSION 3.19)
project(Lab3 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(Lab3
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    shape.h
    shape.cpp
    editor.cpp
    editor.h
    shape_objects_editor.h
    shape_objects_editor.cpp
    paint_field.h
    paint_field.cpp
)

qt_add_resources(Lab3 "icons"
    PREFIX "/"
    FILES
        icons/point.png
        icons/line.png
        icons/rect.png
        icons/ellipse.png
)

target_link_libraries(Lab3
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS Lab3
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Lab3
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
