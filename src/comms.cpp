// Created by sage on 22/08/2025.
//

#include <epikoinonia/serial.hpp>
#include <epikoinonia/comms.hpp>

namespace comms {

    //     { HEADER }                   { BODY }                  { FOOTER }
    // [STX COMMAND_TYPE]     [TOTAL_PAYLOAD_SIZE:PAYLOAD]    [ CHECKSUM EXT ]
    std::string compose_command(CommandType cmd_type, const std::string &payload ) {
        return std::string { static_cast<char>(CommsTokens::STX) }  // STX BYTE
                + static_cast<char>(cmd_type)                       // COMMAND TYPE
                + std::to_string(payload.length())             // PAYLOAD SIZE
                + payload                                           // PAYLOAD
                + static_cast<char>(CommsTokens::ETX);              // EXT BYTE
    }

    void async_send_command(const std::unique_ptr<serial::SerialPort> &serial, const std::string &cmd) {
        boost::asio::async_write(*serial, boost::asio::buffer(cmd),
            [](const boost::system::error_code &ec, const std::size_t bytes_transferred) {
                if (ec) {
                    // properly handle this.
                    // ! unimplemented
                }
                std::cout << "Wrote: " << bytes_transferred << '\n';
        });
    }

    void async_recv_command(const std::unique_ptr<serial::SerialPort> &serial) {

    }

    std::string hex_dump_compose_command(const std::string &cmd) {
        std::ostringstream oss;
        for (const unsigned char c : cmd) {
            oss << std::hex
                << std::setw(2)
                << std::setfill('0')
                << static_cast<int>(c)
                << ' ';
        }
        return oss.str();
    }

}