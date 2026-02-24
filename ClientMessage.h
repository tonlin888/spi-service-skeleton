#pragma once
#include "common.h"
#include "SpiCommon.h"
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <cstdint>
#include <cstddef>

#define LOG_TAG "ClientMessage"

// Client Message: SEQ_ID(2 bytes) + MSG_TYPE(1 byte) + ERROR_CODE(1 byte) + LEN(2 bytes) + DATA + Checksum (2 bytes)
class ClientMessage {
    bool valid_{ /* ... implementation hidden ... */ }
    ClientMessage() : seq_(0), msg_t_(SpiCommon::MsgType::NONE), err_(SpiCommon::ErrorCode::NONE) { /* ... implementation hidden ... */ }
    // Constructor from buffer
}

    // Constructor for error or manual build
    ClientMessage(uint16_t seq_id, SpiCommon::MsgType msg_type, SpiCommon::ErrorCode err, std::vector<uint8_t> data = {})
        : seq_(seq_id), msg_t_(msg_type), err_(err), data_(data), valid_(true) {
}


    bool parse(const uint8_t* buf, size_t len) {
}


        if (len_ > SpiCommon::MAX_IPC_DATA_SIZE) {
}
    
        // Expect total size = HEADER_SIZE + len_ + TAIL_SIZE
        if (len < expected) {
}

        // Copy data
        if (len_ > 0) {
}

        // Decode checksum (little endian)

        // Verify checksum
        if (checksum_ != calc) {
}

    uint16_t calcChecksum() const {
        // seq_ (2 bytes, little endian)
        // msg_t_ (1 byte)
        // err_ (1 byte)
        // len_ (2 bytes, little endian)
        // data_
}

    static std::optional<ClientMessage> fromBytes(const uint8_t* buf, size_t n) {
}

        if (!msg.parse(buf, n)) {
}


    static std::optional<ClientMessage> fromBytes(const std::vector<uint8_t>& buf) {
}

    std::vector<uint8_t> toBytes() const {
        // SEQ_ID (little endian)
        // MSG_TYPE
        // ERROR_CODE
        // LEN (little endian)
        // DATA
        // checksum
}

    bool is_valid() const { return valid_; }

    static uint16_t get_seq_id(const uint8_t* buf, size_t len) {
}

    std::string toString() const {
}


