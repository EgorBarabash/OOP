cmake_minimum_required(VERSION 3.19)
project(Lab4 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(Lab4
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    shape.h
    shape.cpp




    paint_field.h
    paint_field.cpp
    rect_shape.h
    rect_shape.cpp
    point_shape.cpp
    point_shape.h
    line_shape.cpp
    line_shape.h
    ellipse_shape.h
    ellipse_shape.cpp
    line_oo_shape.h
    my_editor.cpp
    my_editor.h
    line_oo_shape.cpp
    cube_shape.cpp
    cube_shape.h


)

qt_add_resources(Lab4 "icons"
    PREFIX "/"
    FILES
        icons/point.png
        icons/line.png
        icons/rect.png
        icons/ellipse.png
        icons/lineoo.png
        icons/cube.png
)

target_link_libraries(Lab4
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS Lab4
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Lab4
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
