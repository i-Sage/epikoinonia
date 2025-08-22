#include "serial.hpp"

int main() {
    boost::asio::io_context ctx;

    // acquire a port so we can read from it and write to it, terminate the program otherwise
    const auto port = serial::acquire_port(ctx, "/dev/ttyUSB0", 9600);
    std::cout << "connected ...\n";

    port->close();
}