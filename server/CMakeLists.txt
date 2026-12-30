cmake_minimum_required(VERSION 3.16)
project(server LANGUAGES C CXX)


set(THIRD_PARTY "${CMAKE_CURRENT_SOURCE_DIR}/../third_party")

if(NOT TARGET asio)
    add_library(asio INTERFACE)
    target_include_directories(asio INTERFACE "${THIRD_PARTY}/asio/include")
endif()

if(NOT TARGET sqlite3)
    add_library(sqlite3 STATIC "${THIRD_PARTY}/sqlite/sqlite3.c")
    target_include_directories(sqlite3 PUBLIC "${THIRD_PARTY}/sqlite")
endif()


add_executable(appserver
    main.cpp
    network/chatserver.h network/chatserver.cpp
    network/session.h network/session.cpp
    network/sessionmanager.h network/sessionmanager.cpp

    controller/accountcontroller.h controller/accountcontroller.cpp
    controller/messagecontroller.h controller/messagecontroller.cpp
    mapper/accountmapper.h mapper/accountmapper.cpp
    mapper/messagemapper.h mapper/messagemapper.cpp
    service/verificationservice.h service/verificationservice.cpp

    ../shared/database/schema.h ../shared/database/sqliteFunctions.h
    ../shared/entity/account.h ../shared/entity/conversation.h ../shared/entity/message.h
    ../shared/network/protocol.h
    ../shared/network/tcpConnection.h ../shared/network/tcpConnection.cpp
)

target_include_directories(appserver PRIVATE
    network controller mapper service
    ../shared/database ../shared/entity ../shared/network
)

target_compile_features(appserver PRIVATE cxx_std_17)




if(MSVC)
    target_compile_options(appserver PRIVATE /utf-8)
elseif(MINGW)
    target_compile_options(appserver PRIVATE -finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()

target_link_libraries(appserver PRIVATE asio sqlite3)

if(WIN32)
    target_compile_definitions(appserver PRIVATE _WIN32_WINNT=0x0A00)
    target_link_libraries(appserver PRIVATE ws2_32 mswsock)
elseif(UNIX)
    find_package(Threads REQUIRED)
    target_link_libraries(appserver PRIVATE Threads::Threads ${CMAKE_DL_LIBS})
endif()


if(MINGW)
    set(OPENSSL_DIR "${THIRD_PARTY}/openssl/mingw64")

    target_include_directories(appserver PRIVATE
        "${OPENSSL_DIR}/include"
    )

    target_link_libraries(appserver PRIVATE
        "${OPENSSL_DIR}/lib/libcrypto.a"
        "${OPENSSL_DIR}/lib/libz.a"
        ws2_32
        crypt32
    )
else()
    find_package(OpenSSL REQUIRED COMPONENTS Crypto)
    target_link_libraries(appserver PRIVATE OpenSSL::Crypto)
endif()

install(TARGETS appserver)
