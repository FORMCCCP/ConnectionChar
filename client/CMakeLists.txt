cmake_minimum_required(VERSION 3.16)

project(client VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.10)


#连接 asio 第三方库
set(ASIO_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../third_party/asio/include)
add_library(asio INTERFACE)
target_include_directories(asio INTERFACE
    ${ASIO_INCLUDE_DIR}
)



qt_add_executable(appclient
    main.cpp
)

qt_add_qml_module(appclient
    URI client
    QML_FILES
        Main.qml
    SOURCES
        chatclient.h chatclient.cpp
        ../shared/tcpConnection.cpp ../shared/tcpConnection.h
        ../shared/protocol.h
        SOURCES chatbridge.h chatbridge.cpp
        SOURCES chatstate.h chatstate.cpp
        QML_FILES LoginPage.qml
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appclient PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appclient
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_include_directories(appclient PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../shared
)

target_link_libraries(appclient
    PRIVATE Qt6::Quick asio
)

if(WIN32)
    target_link_libraries(appclient PRIVATE ws2_32 wsock32)
elseif(UNIX)
    find_package(Threads REQUIRED)
    target_link_libraries(appclient PRIVATE Threads::Threads)
endif()


if (MSVC)
    target_compile_options(appclient PRIVATE /utf-8)
elseif (MINGW)
    target_compile_options(appclient PRIVATE -finput-charset=UTF-8 -fexec-charset=GBK)
endif()



install(TARGETS appclient
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
