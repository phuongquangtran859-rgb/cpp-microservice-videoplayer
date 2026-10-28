cmake_minimum_required(VERSION 3.19)
project(chengmiaoPlayerMockServer LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets HttpServer)

qt_standard_project_setup()

qt_add_executable(chengmiaoPlayerMockServer
    WIN32 MACOSX_BUNDLE
    main.cpp
    chengmiaoplayerserver.cpp
    chengmiaoplayerserver.h
    chengmiaoplayerserver.ui
    httpserver.h httpserver.cpp
    util.h
)

target_link_libraries(chengmiaoPlayerMockServer
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt6::HttpServer
)

install(TARGETS chengmiaoPlayerMockServer
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET chengmiaoPlayerMockServer
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
