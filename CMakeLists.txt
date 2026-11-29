cmake_minimum_required(VERSION 3.20)

project(kde-notifications LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)

# Load KDE dependencies BEFORE LibNotificationManager
find_package(KF6Config REQUIRED)

find_package(LibNotificationManager REQUIRED CONFIG)

add_executable(kde-notifications main.cpp)

target_link_libraries(kde-notifications PRIVATE
    Qt6::Core
    KF6::ConfigCore
    PW::LibNotificationManager
)
