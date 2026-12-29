cmake_minimum_required(VERSION 3.16)
project(client VERSION 0.1 LANGUAGES C CXX)

find_package(Qt6 REQUIRED COMPONENTS Quick)
qt_standard_project_setup(REQUIRES 6.10)


set(THIRD_PARTY "${CMAKE_CURRENT_SOURCE_DIR}/../third_party")

if(NOT TARGET asio)
    add_library(asio INTERFACE)
    target_include_directories(asio INTERFACE "${THIRD_PARTY}/asio/include")
endif()

if(NOT TARGET sqlite3)
    add_library(sqlite3 STATIC "${THIRD_PARTY}/sqlite/sqlite3.c")
    target_include_directories(sqlite3 PUBLIC "${THIRD_PARTY}/sqlite")
endif()


qt_add_executable(appclient WIN32 MACOSX_BUNDLE
    main.cpp
    bridge/chatbridge.h bridge/chatbridge.cpp
    network/chatclient.h network/chatclient.cpp

    controller/accountcontroller.h controller/accountcontroller.cpp
    controller/messagecontroller.h controller/messagecontroller.cpp
    mapper/localmessagemapper.h mapper/localmessagemapper.cpp

    model/chatstate.h model/chatstate.cpp
    model/conversationmodel.h model/conversationmodel.cpp
    model/messagemodel.h model/messagemodel.cpp

    ../shared/database/schema.h ../shared/database/sqliteFunctions.h
    ../shared/entity/account.h ../shared/entity/conversation.h ../shared/entity/message.h
    ../shared/network/protocol.h
    ../shared/network/tcpConnection.h ../shared/network/tcpConnection.cpp
)


qt_add_qml_module(appclient
    URI client
    QML_FILES
    qml/Main.qml qml/LoginPage.qml
    qml/ConversationList.qml qml/ChatPage.qml
    QML_FILES qml/HomePage.qml
)

target_include_directories(appclient PRIVATE
    bridge network controller mapper model
    ../shared/database ../shared/entity ../shared/network
)


target_compile_features(appclient PRIVATE cxx_std_17)

# 链接第三方库
target_link_libraries(appclient PRIVATE Qt6::Quick asio sqlite3)

# 不同平台的网络和线程支持
if(WIN32)
    target_compile_definitions(appclient PRIVATE _WIN32_WINNT=0x0A00)
    target_link_libraries(appclient PRIVATE ws2_32)
elseif(UNIX)
    find_package(Threads REQUIRED)
    target_link_libraries(appclient PRIVATE Threads::Threads ${CMAKE_DL_LIBS})
endif()

# 设置字符编码
if(MSVC)
    target_compile_options(appclient PRIVATE /utf-8)
elseif(MINGW)
    target_compile_options(appclient PRIVATE -finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()
