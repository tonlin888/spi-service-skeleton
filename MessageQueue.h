#pragma once
#include "common.h"
#include "Packet.h"
#include <deque>
#include <mutex>
#include <condition_variable>
#include <optional>

#define LOG_TAG "MessageQueue"

class MessageQueue {
    // Push message to the back (normal priority)
    void push(const T& msg) { /* ... implementation hidden ... */ }
        // Determine message type and sequence info outside the lock
        // Case 1: Waiting for a specific response, but this message is not it
                // Only lock when modifying pending_queue_
}
    
        // Case 2: Received the correct response or Case 3: general message
        {
            // Lock only the minimal critical section
}
    
        // Notify outside the lock to avoid waking up threads while holding mutex

    // Push message to the front (high priority)
    void push_front(const T& msg) {
}

    // remove all packets of given source type
    uint8_t remove_all_of(PacketSource type) {
}

        for (auto it = queue_.begin(); it != queue_.end();) {
}

    // Blocking pop (wait until there is data or the queue is stopped)
    std::optional<T> pop() {
}


    // Non-blocking pop
    std::optional<T> try_pop() {
}

    // Stop the queue and notify all waiting threads
    void stop() {
}

    // Check if the queue is empty
    bool empty() {
}

    void set_waiting_response(uint16_t seq, uint16_t mcu_cmd) {
}

    bool is_ipc_msg(const T& msg) const {
        if constexpr (std::is_same_v<T, Packet>) { /* ... implementation hidden ... */ }
}
    uint16_t get_seq(const T& msg) const {
        if constexpr (std::is_same_v<T, Packet>) { /* ... implementation hidden ... */ }
            if (msg.source == PacketSource::IPC && std::holds_alternative<IPCData>(msg.payload)) { /* ... implementation hidden ... */ }
}
    uint16_t get_mcu_cmd(const T& msg) const {
        if constexpr (std::is_same_v<T, Packet>) { /* ... implementation hidden ... */ }
            if (msg.source == PacketSource::IPC && std::holds_alternative<IPCData>(msg.payload)) { /* ... implementation hidden ... */ }
}

    void clear_waiting_response() {
}

    void flush_pending_locked() {
}
        for (auto& m : pending_queue_) {
}

    bool stopped_ = false;
    uint16_t waiting_response_{0};
    uint16_t waiting_mcu_cmd_{0};
