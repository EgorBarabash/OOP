cmake_minimum_required(VERSION 3.19)
project(Lab1 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(Lab1
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    module1.ui
    module1.h
    module1.cpp
    module2.cpp
    module2.h
    module3.cpp
    module3.h
    module2.ui
    module3.ui
    utils.h
)

target_link_libraries(Lab1
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS Lab1
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Lab1
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
