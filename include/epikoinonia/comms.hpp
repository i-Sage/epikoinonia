// Created by sage on 22/08/2025.
//

#ifndef EPIKOINONIA_COMMS_HPP
#define EPIKOINONIA_COMMS_HPP

#include <boost/asio.hpp>
#include "serial.hpp"

namespace comms {

    enum struct CommandType : uint8_t {
        POST    = 'P',
        GET     = 'G',
        STREAM  = 'S',
        QUERY   = 'Q',
        ESC     = 'E',
        ACK     = 'A',
        NACK    = 'N',
        SLP     = 'Z',
    };

    enum struct CommsTokens : uint8_t {
        STX    = 0x02,
        ETX    = 0x03,
    };

    enum struct QueryCommandTokens : uint8_t {
        ONLINE  = 'O',
        OFFLINE = 'F'
    };

    std::string compose_command(CommandType cmd_type, const std::string &payload);
    std::string hex_dump_compose_command(const std::string &cmd);
    void async_send_command(const std::unique_ptr<serial::SerialPort> &serial, const std::string &cmd);
    void async_recv_command(const std::unique_ptr<serial::SerialPort> &serial);

}

#endif //EPIKOINONIA_COMMS_HPP
