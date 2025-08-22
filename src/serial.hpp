//
// Created by sage on 22/08/2025.
//

#ifndef EPIKOINONIA_SERIAL_HPP
#define EPIKOINONIA_SERIAL_HPP

#include <boost/asio.hpp>
#include <memory>
#include <string_view>
#include <iostream>
#include <thread>

namespace serial {
    using io_ctx   = boost::asio::io_context;
    using err_code = boost::system::error_code;

    enum struct SerialConnectionStatus {
        FAILED_TO_CONNECT,
        DISCONNECTED,
        CONNECTED,
    };

    namespace lib_helpers {
        auto try_connect(auto &serial, std::string_view port, const size_t baud_rate) {
            static err_code ec;

            if (serial->open(port.data(), ec); !ec) {
                serial->set_option(boost::asio::serial_port_base::baud_rate(baud_rate));
                serial->set_option(boost::asio::serial_port_base::character_size(8));
                serial->set_option(boost::asio::serial_port_base::parity(boost::asio::serial_port_base::parity::none));
                serial->set_option(boost::asio::serial_port_base::stop_bits(boost::asio::serial_port_base::stop_bits::one));
                serial->set_option(boost::asio::serial_port_base::flow_control(boost::asio::serial_port_base::flow_control::none));
                return SerialConnectionStatus::CONNECTED;
            }

            return SerialConnectionStatus::FAILED_TO_CONNECT;
        }
    }

    inline std::unique_ptr<boost::asio::serial_port>
    acquire_port(boost::asio::io_context &ctx, const std::string_view port, const size_t baud_rate) {
        // When trying to open a serial port, it may fail for many reasons, we need to handle this.
        // For our case, we keep trying for a specified number of tries, and we terminate the program
        // after, Maybe we can add a timeout error instead :).
        switch (auto serial = std::make_unique<boost::asio::serial_port>(ctx); lib_helpers::try_connect(serial, port, baud_rate)) {
            case SerialConnectionStatus::CONNECTED : { return serial; }
            case SerialConnectionStatus::FAILED_TO_CONNECT : {
                for (size_t attempt_count {0}; attempt_count < 5; ++attempt_count) {
                    std::this_thread::sleep_for(std::chrono::seconds(2));
                    if (const auto status = lib_helpers::try_connect(serial, port, baud_rate); status == SerialConnectionStatus::CONNECTED) {
                        return serial;
                    }
                }
                throw std::runtime_error("Failed to acquire serial port");
            }
            default: throw std::runtime_error("Failed to acquire serial port");
        }
    }
}

#endif //EPIKOINONIA_SERIAL_HPP