#pragma once
#include "SpiCommon.h"
#include <variant>
#include <vector>
#include <sstream>
#include <iomanip>

enum class PacketSource : uint8_t {
}

class IPCData {
        : client_fd(fd), typ(typ), seq(s), data(std::move(d)) { /* ... implementation hidden ... */ }
    std::string toString() const { /* ... implementation hidden ... */ }
}

struct GPIOData {
}

struct Packet {
}
