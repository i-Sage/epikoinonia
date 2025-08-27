cmake_minimum_required(VERSION 4.0)
project(epikoinonia VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS  ON)

add_library(${PROJECT_NAME}
        src/comms.cpp src/serial.cpp
        include/epikoinonia/epikoinonia.hpp
)

target_include_directories(${PROJECT_NAME}
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

find_package(boost_asio CONFIG REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE Boost::asio)
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_23)

add_subdirectory(dev)