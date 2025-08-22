cmake_minimum_required(VERSION 4.0)
project(epikoinonia)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(boost_asio CONFIG REQUIRED)
add_executable(epikoinonia src/main.cpp
        src/serial.hpp)

target_link_libraries(epikoinonia PRIVATE Boost::asio)