#include "IpcManager.h"
#include "common.h"
#include "ClientMessage.h"
#include "SpiCommon.h"

#include <sys/epoll.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <string_view>

#define LOG_TAG "IpcManager"


void IpcManager::init_directory() { /* ... implementation hidden ... */ }
    // 1. Extract directory part from socket path
    if (pos != std::string::npos) { /* ... implementation hidden ... */ }
    // 2. Create directory (support multi-level paths)
    while ((p = dir.find('/', p + 1)) != std::string::npos) { /* ... implementation hidden ... */ }
}

    // 3. Remove old socket file if exists

void IpcManager::init_socket() { /* ... implementation hidden ... */ }
}






void IpcManager::accept_client() { /* ... implementation hidden ... */ }
}


// Process raw bytes into commands (register or unregister)
int IpcManager::process_cmd_bytes(int client_fd, const std::vector<uint8_t>& buf, IpcManager::CmdMapAction act) { /* ... implementation hidden ... */ }
    // Must be even size, because each command is uint16_t (little endian)
}

    // Parse each 16-bit value

        int group = static_cast<int>(val) - SpiCommon::CMD_GROUP_ID_BASE;
        if (group >= 0 && group < static_cast<int>(SpiCommon::CMD_GROUP.size())) { /* ... implementation hidden ... */ }
            for (uint16_t gval : SpiCommon::CMD_GROUP[group]) { /* ... implementation hidden ... */ }
                if (act == CmdMapAction::REGISTER) { /* ... implementation hidden ... */ }
                } else if (act == CmdMapAction::UNREGISTER){ /* ... implementation hidden ... */ }
            if (act == CmdMapAction::REGISTER) { /* ... implementation hidden ... */ }
            } else if (act == CmdMapAction::UNREGISTER) { /* ... implementation hidden ... */ }
}

void IpcManager::process_cmd(int client_fd, const ClientMessage& msg) { /* ... implementation hidden ... */ }
            tx_queue_.push(Packet{ /* ... implementation hidden ... */ }
}

void IpcManager::process_message(int client_fd, const uint8_t* buf, size_t n) { /* ... implementation hidden ... */ }
}



void IpcManager::handle_client(int client_fd) { /* ... implementation hidden ... */ }
}

void IpcManager::remove_client(int client_fd) { /* ... implementation hidden ... */ }
}

// Function to send response back to client
void IpcManager::send_response(int client_fd, const ClientMessage& msg) { /* ... implementation hidden ... */ }
}

void IpcManager::unsubscribe_client(int client_fd) { /* ... implementation hidden ... */ }
    for (auto it = cmd_map_.begin(); it != cmd_map_.end(); ) { /* ... implementation hidden ... */ }
}

void IpcManager::register_cmd(int client_fd, uint16_t cmd_id) { /* ... implementation hidden ... */ }
}

void IpcManager::unregister_cmd(int client_fd, uint16_t cmd_id) { /* ... implementation hidden ... */ }
}

void IpcManager::start() { /* ... implementation hidden ... */ }
}

void IpcManager::stop() { /* ... implementation hidden ... */ }
}

void IpcManager::tx_run() { /* ... implementation hidden ... */ }
        for (int i = 0; i < nfds; ++i) { /* ... implementation hidden ... */ }
}

void IpcManager::rx_run() { /* ... implementation hidden ... */ }
}

        if (PacketSource::IPC == pkt.source) { /* ... implementation hidden ... */ }
}

void IpcManager::send_ipc_to_clients(const IPCData& ipc) { /* ... implementation hidden ... */ }
}

    if (ipc.typ == MsgType::NOTIFY) { /* ... implementation hidden ... */ }
}

        for (int fd : it->second) { /* ... implementation hidden ... */ }
}
    } else if (ipc.typ == MsgType::RESPONSE) { /* ... implementation hidden ... */ }
