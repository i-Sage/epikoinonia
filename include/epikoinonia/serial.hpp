// Created by sage on 22/08/2025.
//

#ifndef EPIKOINONIA_SERIAL_HPP
#define EPIKOINONIA_SERIAL_HPP

#include <boost/asio.hpp>
#include <memory>
#include <string_view>
#include <iostream>

namespace serial {
    using io_ctx     = boost::asio::io_context;
    using err_code   = boost::system::error_code;
    using SerialPort = boost::asio::serial_port;

    enum struct SerialConnectionStatus {
        FAILED_TO_CONNECT,
        DISCONNECTED,
        CONNECTED,
    };

    std::unique_ptr<boost::asio::serial_port>
    acquire_port(io_ctx &ctx, std::string_view port, size_t baud_rate);
}

#endif //EPIKOINONIA_SERIAL_HPP