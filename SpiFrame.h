#pragma once
#include "SpiCommon.h"
#include "common.h"
#include <cstdint>
#include <vector>
#include <algorithm>

#define LOG_TAG "SpiFrame"

// SPI Frame: DIR(1 byte) + SEQ(2 bytes) + CMD(1 byte) + LEN(2 bytes) + PAYLOAD + CHECKSUM(2 bytes)
class SpiFrame {
    // defined in SPI_format_V3.pptx
    enum class Direction : uint8_t { /* ... implementation hidden ... */ }
    enum class Command : uint8_t { /* ... implementation hidden ... */ }
        // spi service internal use
    // --- frame format ---
    // --- additional data ---
    bool valid_{ /* ... implementation hidden ... */ }
    bool reliable_response{ /* ... implementation hidden ... */ }
        // Determine payload length (max MAX_SPI_PAYLOAD_SIZE)
        // Copy the data slice
        // Pad with zeros if less than MAX_SPI_PAYLOAD_SIZE
        if (payload_.size() < SpiCommon::MAX_SPI_PAYLOAD_SIZE) { /* ... implementation hidden ... */ }
}

    bool parse(const std::vector<uint8_t>& buf) {
        if (buf.size() != SpiCommon::MAX_SPI_FRAME_SIZE) { /* ... implementation hidden ... */ }
        if (/*payload_len_ == 0 || */payload_len_ > SpiCommon::MAX_SPI_PAYLOAD_SIZE) {
}

        if (buf.size() < 6 + payload_len_ + 2) {
}



        if (!valid_) {
}


    // parse bytes to SpiFrame
    static std::optional<SpiFrame> fromBytes(const std::vector<uint8_t>& buf) {
}

    static std::optional<SpiFrame> fromBytes(const uint8_t* buf, size_t size) {
        if (!buf || size != SpiCommon::MAX_SPI_FRAME_SIZE) { /* ... implementation hidden ... */ }
}

    // convert SpiFrame to bytes
    std::vector<uint8_t> toBytes() const {
        // Payload: include padding zeros
}

    bool is_valid() const { return valid_; }

    // output debug string
    std::string toString() const {
}

    std::vector<uint8_t> get_effective_payload() const {
}

    bool is_ack_success() const {
}

    static bool is_ack_success(const uint8_t* buf, size_t len) {
}

    static uint16_t get_seq_id(const uint8_t* buf, size_t len) {
}

    static Command get_cmd_id(const uint8_t* buf, size_t len) {
}
        switch (val) {
}

    static SpiCommon::McuCommand get_mcu_cmd(const uint8_t* buf, size_t len) {
}

    SpiCommon::McuCommand get_mcu_cmd() const {
}

    static std::string commandToStr(Command cmd) {
}


    // sum of all word in 16-bit Little Endian words
    uint16_t calcChecksum() const {
        // direction_ (1 byte)
        // seq_id_ (2 bytes, little endian)
        // cmd_id_ (1 bytes)
        // payload_len_ (2 bytes, little endian)
        // payload_
}
