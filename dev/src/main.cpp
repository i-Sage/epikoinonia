// Created by sage on 22/08/2025.
//

#include <epikoinonia/epikoinonia.hpp>
#include <boost/asio.hpp>
#include "glitchsnitch.hpp"


class ucomms_ctx_t;
void interpret_command(ucomms_ctx_t *ctx);

// ======================================= start of dev testing code ===================================================
#define BIT_IS_SET(byte, bit) ((byte) & (1 << (bit)))
#define BIT_IS_CLEAR(byte, bit) (!((byte) & (1 << (bit))))
// =========================================end dev testing code =======================================================

enum struct CmdType : uint8_t {
    POST    = 'P',
    GET     = 'G',
    STREAM  = 'S',
    QUERY   = 'Q',
    ESC     = 'E',
    ACK     = 'A',
    NACK    = 'N',
    SLP     = 'Z',
    RST     = 'R'
};


enum struct CommsFlags : uint8_t {
    START_BYTE_FLAG     = 0,
    STOP_BYTE_FLAG      = 1,
    LENGTH_BYTE_FLAG    = 2,
    COMMAND_TYPE_FLAG   = 3,
    ERROR               = 4
};


enum struct CommsTokens : uint8_t {
    START_BYTE = 0x02,
    STOP_BYTE  = 0x03,
};



class ucomms_ctx_t {

public:
    explicit ucomms_ctx_t() : comms_buf{}, cmd_type{CmdType::RST}, comms_flags{0}, cmd_len{0}, current_cmd_len{0} {}

    void reset() {
        memset(comms_buf, '\0', sizeof(comms_buf));
        cmd_type = CmdType::RST;
        comms_flags = 0;
        cmd_len = 0;
        current_cmd_len = 0;
    }

    const char * acquire_read_only_cmd_buf() const {
        return this->comms_buf;
    }

    bool validate_buffer_reset() const {
        constexpr char buffer_reset_char {'\0'};
        for (size_t idx{0}; idx < 32; ++idx) {
            if (this->comms_buf[idx] != buffer_reset_char) {
                return false;
            }
        }
        return true;
    }


    void set_start_byte_flag() {
        this->comms_flags |= 1 << static_cast<uint8_t>(CommsFlags::START_BYTE_FLAG);
    }

    void set_stop_byte_flag() {
        this->comms_flags |= 1 << static_cast<uint8_t>(CommsFlags::STOP_BYTE_FLAG);
    }

    void set_command_type_flag() {
        this->comms_flags |= 1 << static_cast<uint8_t>(CommsFlags::COMMAND_TYPE_FLAG);
    }

    void set_length_flag() {
        this->comms_flags |= 1 << static_cast<uint8_t>(CommsFlags::LENGTH_BYTE_FLAG);
    }

    void set_error_flag() {
        this->comms_flags |= 1 << static_cast<uint8_t>(CommsFlags::ERROR);
    }

    //     { HEADER }                   { BODY }                  { FOOTER }
    // [STX COMMAND_TYPE]     [TOTAL_PAYLOAD_SIZE:PAYLOAD]    [ CHECKSUM EXT ]
    void parse_cmd(const char data) {
        switch (data)
        {
            case static_cast<char>(CommsTokens::START_BYTE) : {
                // upon receiving a start byte, we need to check if all comms flags are reset to ensure this
                // is the start of a new command.
                if (this->comms_flags == 0) {    // Start of a fresh command
                    this->set_start_byte_flag(); // set the start byte flag
                } else {                         // Some kind of error happened during receiving the previous command
                    this->set_error_flag();      // we need a function that will handle error
                }
                break;
            }

            case static_cast<char>(CommsTokens::STOP_BYTE) : {
                // the stop byte signifies the end of the command, and we can the call our interpret command
                // method. To ensure the message was received correctly, we need to check if certain flags
                // are set.
                if (this->comms_flags == 0b00001101 && this->cmd_len == this->current_cmd_len) { // command successfully received
                    this->set_stop_byte_flag();                     // stop byte flag is set
                    this->comms_buf[this->current_cmd_len] = '\0';  // set the null byte character to validate the buf
                    interpret_command(this);                   // the function that actually performs the command
                    break;
                }
                this->set_error_flag();                             // error during rx, STOP BYTE is never set.
                interpret_command(this);
                break;
            }

            // other command tokens are unimplemented for now

            // If we fall through to this point, we have received actual data. The first actual data we receive is
            // the length of the command, we need to handle that first.
            default : {
                break;
            }
        }
    }

    char    comms_buf[32];
    CmdType cmd_type;
    uint8_t comms_flags;
    uint8_t cmd_len;
    uint8_t current_cmd_len;
};


void interpret_command(ucomms_ctx_t *ctx) {
    if (BIT_IS_SET(ctx->comms_flags, static_cast<uint8_t>(CommsFlags::ERROR))) {
        // handle improper communication
    }
    // PARSE THE COMMAND
    // !unimplemented.
}

// ================================================================================================================ //

int test_ucomms_ctx_constructs_empty() {
    const ucomms_ctx_t ctx{};
    TEST_ASSERT(ctx.validate_buffer_reset(),         "buffer reset failed");
    TEST_ASSERT(ctx.comms_flags     == 0,            "flags not reset");
    TEST_ASSERT(ctx.cmd_len         == 0,            "cmd_len not reset");
    TEST_ASSERT(ctx.current_cmd_len == 0,            "current_cmd_len not reset");
    TEST_ASSERT(ctx.cmd_type        == CmdType::RST, "cmd_type not reset");
    return 1;
}

int test_ucomms_ctx_set_start_byte_sets_start_byte_flag() {
    ucomms_ctx_t ctx{};
    ctx.set_start_byte_flag();
    TEST_ASSERT(ctx.comms_flags == 1, "failed to set start byte");
    return 1;
}

int test_ucomms_ctx_set_stop_byte_sets_stop_byte_flag() {
    ucomms_ctx_t ctx{};
    ctx.set_stop_byte_flag();
    TEST_ASSERT(ctx.comms_flags == 2, "failed to set stop byte");
    return 1;
}

int test_ucomms_ctx_set_length_byte_sets_length_byte_flag() {
    ucomms_ctx_t ctx{};
    ctx.set_length_flag();
    TEST_ASSERT(ctx.comms_flags == 4, "failed to set length byte");
    return 1;
}

int test_ucomms_ctx_set_command_type_sets_command_flag() {
    ucomms_ctx_t ctx{};
    ctx.set_command_type_flag();
    TEST_ASSERT(ctx.comms_flags == 8, "failed to set command type");
    return 1;
}


int test_ucomms_ctx_on_receive_start_byte() {
    ucomms_ctx_t ctx{};
    ctx.parse_cmd(static_cast<char>(CommsTokens::START_BYTE));
    TEST_ASSERT(ctx.comms_flags == 1, "start byte sets start byte flag");
    return 1;
}

int test_ucomms_ctx_on_receive_start_byte_with_set_comms_flags() {
    ucomms_ctx_t ctx{};
    ctx.set_command_type_flag();
    ctx.set_length_flag();
    ctx.parse_cmd(static_cast<char>(CommsTokens::START_BYTE));
    TEST_ASSERT(ctx.comms_flags & 1 << static_cast<uint8_t>(CommsFlags::ERROR), "error flag should be set at this point");
    return 1;
}

int test_ucomms_ctx_on_receive_stop_with_error() {
    ucomms_ctx_t ctx{};
    ctx.parse_cmd(static_cast<char>(CommsTokens::STOP_BYTE));
    TEST_ASSERT(!(ctx.comms_flags & 1 << static_cast<uint8_t>(CommsFlags::START_BYTE_FLAG)), "stop byte should not be set.");
    return 1;
}

int test_ucomms_ctx_on_receive_stop_byte_successfully() {
    ucomms_ctx_t ctx{};
    ctx.set_start_byte_flag();
    ctx.set_command_type_flag();
    ctx.set_length_flag();
    ctx.parse_cmd(static_cast<char>(CommsTokens::STOP_BYTE));
    TEST_ASSERT(ctx.comms_flags & 1 << static_cast<uint8_t>(CommsFlags::STOP_BYTE_FLAG), "stop byte should be set.");
    return 1;
}

int main() {
    RUN_TEST(test_ucomms_ctx_constructs_empty);
    RUN_TEST(test_ucomms_ctx_set_start_byte_sets_start_byte_flag);
    RUN_TEST(test_ucomms_ctx_set_stop_byte_sets_stop_byte_flag);
    RUN_TEST(test_ucomms_ctx_set_length_byte_sets_length_byte_flag);
    RUN_TEST(test_ucomms_ctx_set_command_type_sets_command_flag);
    RUN_TEST(test_ucomms_ctx_on_receive_start_byte);
    RUN_TEST(test_ucomms_ctx_on_receive_start_byte_with_set_comms_flags);
    RUN_TEST(test_ucomms_ctx_on_receive_stop_with_error);
    RUN_TEST(test_ucomms_ctx_on_receive_stop_byte_successfully);

    PRINT_TEST_SUMMARY();
}