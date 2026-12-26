cmake_minimum_required(VERSION 3.16)

project(server LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Quick)


#连接 asio 第三方库
set(ASIO_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../third_party/asio/include)

add_library(asio INTERFACE)

target_include_directories(asio INTERFACE
    ${ASIO_INCLUDE_DIR}
)



qt_add_executable(appserver
    main.cpp
    ../shared/tcpConnection.cpp
    ../shared/tcpConnection.h
    ../shared/protocol.h
    ../shared/sqliteFunctions.h
    session.h
    session.cpp
)

target_include_directories(appserver PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../shared
)

target_link_libraries(appserver
    PRIVATE Qt6::Quick asio
)

if(WIN32)
    target_link_libraries(appserver PRIVATE ws2_32 wsock32)
elseif(UNIX)
    find_package(Threads REQUIRED)
    target_link_libraries(appserver PRIVATE Threads::Threads)
endif()


if (MSVC)
    target_compile_options(appserver PRIVATE /utf-8)
elseif (MINGW)
    target_compile_options(appserver PRIVATE -finput-charset=UTF-8 -fexec-charset=GBK)
endif()


include(GNUInstallDirs)
install(TARGETS appserver
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

