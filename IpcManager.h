#pragma once
#include "MessageQueue.h"
#include "Packet.h"
#include "ClientMessage.h"
#include "SeqMapper.h"
#include <atomic>
#include <thread>
#include <unistd.h>
#include <unordered_map>
#include <unordered_set>

#define LOG_TAG "IpcManager"

class IpcManager {
}
        if (epoll_fd_ >= 0) {
}
        if (!socket_path_.empty()) {
}

    void init_socket();

    void tx_run(); // transmit thread entry
    void rx_run(); // receive thread entry
    void start();
    void stop();

    enum class CmdMapAction : uint8_t {
}

    std::atomic<bool> running_;
    int listen_fd_ = -1;
    int epoll_fd_ = -1;
    uint16_t seq_{0};

    // cmd_id -> set of client_fd
    std::unordered_map<uint16_t, std::unordered_set<int>> cmd_map_;
    // SPI sequence id -> IPC sequence id, client_fd

    void init_directory();
    void accept_client();
    void handle_client(int client_fd);
    void remove_client(int client_fd);
    void send_response(int client_fd, const ClientMessage& msg);
    void process_cmd(int client_fd, const ClientMessage& msg);
    void process_message(int client_fd, const uint8_t* buf, size_t n);
    int process_cmd_bytes(int client_fd, const std::vector<uint8_t>& buf, CmdMapAction act);
    void register_cmd(int client_fd, uint16_t cmd_id);
    void unregister_cmd(int client_fd, uint16_t cmd_id);
    void unsubscribe_client(int client_fd);
    void send_ipc_to_clients(const IPCData& ipc);
