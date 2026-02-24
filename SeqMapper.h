#pragma once

#include "common.h"
#include "SpiCommon.h"
#include "SpiFrame.h"
#include <unordered_map>
#include <cstdint>
#include <mutex>
#include <vector>
#include <algorithm>
#include <iostream>

#define LOG_TAG "SeqMapper"

class SeqMapper {
    enum class MappingDirection : uint8_t { /* ... implementation hidden ... */ }
    struct Entry { /* ... implementation hidden ... */ }
        // toString member function to format Entry as a string
        std::string toString() const { /* ... implementation hidden ... */ }
            return "{ /* ... implementation hidden ... */ }
    static std::string dirToString(MappingDirection dir) { /* ... implementation hidden ... */ }
}

    SeqMapper() {}

    // Add a mapping. mapped_seq auto-increments. Keep at most MAX_ENTRIES entries, remove the oldest if exceeded.
                         int fd,
                         SpiCommon::McuCommand mcu_cmd = SpiCommon::McuCommand::SUB_CMD_INVALID) {
        // Remove the oldest if exceeding MAX_ENTRIES
                [](const std::pair<const uint16_t, Entry> &a, const std::pair<const uint16_t, Entry> &b) { /* ... implementation hidden ... */ }
}

        pMap->mapped_to_entry[mapped_seq] = Entry{seq, fd, cmd, mcu_cmd, pMap->next_order++};

    // Get a new mapped_seq without inserting an entry
    uint16_t allocate_mapped_seq(MappingDirection dir) {
}

    // Set the next mapped_seq value (thread-safe)
    void set_next_mapped_seq(uint16_t value, MappingDirection dir) {
}

    // Find mapping. If not found, fd = -1
    void find_mapping(uint16_t mapped_seq, MappingDirection dir, Entry &out_entry) {
            // set fd -1 if not found
}

    // Remove a single mapping by mapped_seq
    bool remove_mapping(uint16_t mapped_seq, MappingDirection dir) {
}

    // Remove all mappings for a specific fd
    std::vector<uint16_t> remove_client(int fd) {
        for (auto& map : mapper_array_) { /* ... implementation hidden ... */ }
            for (auto it = map.mapped_to_entry.begin(); it != map.mapped_to_entry.end();) { /* ... implementation hidden ... */ }
}

    // If mapping exists and fd == -1, update to new_id
    bool update_client_if_unset(uint16_t mapped_seq, int new_fd, MappingDirection dir) {
}

    // Get the number of current mappings
    size_t size(MappingDirection dir) {
}

    // Debug: print all mappings in insertion order
    void print_all() {
        for (auto& map : mapper_array_) { /* ... implementation hidden ... */ }
                    [](auto &a, auto &b) { /* ... implementation hidden ... */ }
            for (auto &kv : entries) { /* ... implementation hidden ... */ }
}

    struct MapperData {
}

    static constexpr size_t MAX_ENTRIES = 10;
