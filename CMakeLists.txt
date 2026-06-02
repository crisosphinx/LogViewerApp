cmake_minimum_required(VERSION 3.16)
project(LogViewer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/LogModel.cpp
    src/LogFilterProxyModel.cpp
    src/LogParser.cpp
    src/LogWatcher.cpp
)

set(HEADERS
    include/MainWindow.h
    include/LogModel.h
    include/LogFilterProxyModel.h
    include/LogParser.h
    include/LogWatcher.h
    include/LogEntry.h
)

add_executable(LogViewer ${SOURCES} ${HEADERS})

target_include_directories(LogViewer PRIVATE include)

target_link_libraries(LogViewer PRIVATE Qt6::Core Qt6::Widgets Qt6::Gui)
