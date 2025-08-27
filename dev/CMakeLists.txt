add_executable(main src/main.cpp
        src/glitchsnitch.hpp)
target_link_libraries(main
        PRIVATE
            epikoinonia
            Boost::asio
)