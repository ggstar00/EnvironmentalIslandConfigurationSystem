cmake_minimum_required(VERSION 3.16)
project(test_icon_loading)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

qt_add_executable(test_icon_loading
    test_icon_loading.cpp
)

qt_add_resources(test_icon_loading "resources"
    PREFIX "/"
    FILES
        resources/resources.qrc
)

target_link_libraries(test_icon_loading Qt6::Core Qt6::Widgets)
