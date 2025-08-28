// Created by sage on 22/08/2025.
//

#include <epikoinonia/epikoinonia.hpp>
#include <boost/asio.hpp>
#include <thread>

constexpr auto  START_BYTE { 0x02 };  // STX
constexpr auto  STOP_BYTE  { 0x03 };  // EXT


[[nodiscard]] std::string compose_command(const std::string_view payload) {
    return std::string { START_BYTE }
    + std::to_string(payload.length())
    + std::string{ payload }
    + std::string{ STOP_BYTE };
}


void on_tx_complete(const boost::system::error_code &ec, const std::size_t bytes_transferred) {

    if (ec) {
        throw std::runtime_error(ec.what());
    }
    std::cout << "wrote: " << bytes_transferred << '\n';
}


int main() {
    boost::asio::io_context ctx;
    auto work_guard = boost::asio::make_work_guard(ctx); // keep ctx alive
    std::jthread io_thread([&ctx] { ctx.run(); });

    auto const port = serial::acquire_port(ctx, "/dev/ttyUSB0", 9600);
    const auto msg = compose_command("TOGGLE");
    const auto msg1 = compose_command("UNTOGGLE");

    std::cout << comms::hex_dump_compose_command(msg) << "\n";
    std::cout << comms::hex_dump_compose_command(msg1) << "\n";

    for (size_t idx{0}; idx < 10; ++idx) {

        std::cout << "setting on board led...\n";
        //port->async_write_some(boost::asio::buffer(msg), on_tx_complete);
        boost::asio::async_write(*port, boost::asio::buffer(msg), on_tx_complete);
        std::this_thread::sleep_for(std::chrono::milliseconds(3000));

        std::cout << "clearing on board led...\n";
        boost::asio::async_write(*port, boost::asio::buffer(msg1), on_tx_complete);
        //port->async_write_some(boost::asio::buffer(msg1), on_tx_complete);
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    }
    port->close();
    work_guard.reset();
}
