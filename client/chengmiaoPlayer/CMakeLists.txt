cmake_minimum_required(VERSION 3.19)
project(chengmiaoPlayer LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

INCLUDE_DIRECTORIES(
    ${PROJECT_SOURCE_DIR}
)

qt_standard_project_setup()

set(CMAKE_AUTORCC ON)

qt_add_executable(chengmiaoPlayer
    WIN32 MACOSX_BUNDLE
    main.cpp
    chengmiaoplayer.cpp
    chengmiaoplayer.h
    chengmiaoplayer.ui
    imageRes.qrc
    startuppage.h startuppage.cpp
    pageswitchbutton.h pageswitchbutton.cpp
    util.h
    homepagewidget.h homepagewidget.cpp homepagewidget.ui
    searchlineedit.h searchlineedit.cpp
    videobox.h videobox.cpp videobox.ui
    playerpage.h playerpage.cpp playerpage.ui
    playslider.h playslider.cpp playslider.ui
    volume.h volume.cpp volume.ui
    playspeed.h playspeed.cpp playspeed.ui
    barrageedit.h barrageedit.cpp
    myselfwidget.h myselfwidget.cpp myselfwidget.ui
    avatarbutton.h avatarbutton.cpp
    modifymyselfdialog.h modifymyselfdialog.cpp modifymyselfdialog.ui
    newpassworddialog.h newpassworddialog.cpp newpassworddialog.ui
    uploadvideopage.h uploadvideopage.cpp uploadvideopage.ui




)

target_link_libraries(chengmiaoPlayer
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS chengmiaoPlayer
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET chengmiaoPlayer
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
