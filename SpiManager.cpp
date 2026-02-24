#include "common.h"
#include "SpiManager.h"
#include "SpiFrame.h"
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/epoll.h>

#include <linux/spi/spidev.h>
#include <poll.h>
#include <fcntl.h>
#include <unistd.h>
#include <string>

#define LOG_TAG "SpiManager"




    // initialize GPIO and epoll

SpiManager::~SpiManager() { /* ... implementation hidden ... */ }
}

void SpiManager::start() { /* ... implementation hidden ... */ }
    // Start the GPIO monitoring thread
}

void SpiManager::stop() { /* ... implementation hidden ... */ }
    // trigger eventfd top stop epoll_wait
}



void SpiManager::run() { /* ... implementation hidden ... */ }
}


            case PacketSource::IPC: { /* ... implementation hidden ... */ }
}

                bool got_response = send_spi_frame(*spi_frame_opt, recv_buf);
                    auto pkt_up_opt = parse_spi_response(recv_buf);


            case PacketSource::GPIO: { /* ... implementation hidden ... */ }
                // GPIO low ==> MCU has data to read
                    // send SERVICE_MCU_REQUEST
                    SpiFrame spi_frame = SpiFrame(Direction::SOC2MCU, seq_id, Command::SERVICE_MCU_REQUEST, std::vector<uint8_t>{ /* ... implementation hidden ... */ }
}

            case PacketSource::READ: { /* ... implementation hidden ... */ }
                    tx_queue_.push_front(Packet{ /* ... implementation hidden ... */ }
}

// Converts the SPI frame received from the MCU into a packet for the Client.
std::optional<Packet> SpiManager::gen_ipc_packet(const SpiFrame& spi_frame) { /* ... implementation hidden ... */ }
        case Command::WRITE: { /* ... implementation hidden ... */ }
            // Attempt to find the tracked request associated with the MCU sequence ID.
            // If the entry does not exist, create a mapping for future client association.
                // Successfully found mapping -> Remove
            // Broadcast to all clients
}

        case Command::READ: { /* ... implementation hidden ... */ }
            // Create a new mapping (temporarily save client_fd=-1, waiting for subsequent update)
            // Broadcast to all clients
}

        case Command::RESPONSE: { /* ... implementation hidden ... */ }
}

            // Successfully found mapping -> Remove



// Converts the packet received from the Client into an SPI frame for the MCU.
// #define RUN_UNRELIABLE_MODE 1 // The "unreliable" command is not necessary.
std::optional<SpiFrame> SpiManager::gen_spi_frame(const IPCData& ipc) { /* ... implementation hidden ... */ }
        case MsgType::EXECUTE_REQ: { /* ... implementation hidden ... */ }
#endif
            // Create a new mapping: IPC seq -> MCU seq
        case MsgType::SET_REQ: { /* ... implementation hidden ... */ }
            // Retrieve the client request entry corresponding to the MCU sequence ID (searching for MCU_TO_SOC mappings).
            // Verify the found entry belongs to the current client's FD and the original command was a READ operation.
#endif
                if (entry.cmd == Command::READ || entry.cmd == Command::READ_UNREL) { /* ... implementation hidden ... */ }
                // Create a new mapping: IPC seq -> MCU seq, if no mapping exist
}



    auto spi_frame_opt = SpiFrame::fromBytes(recv_buf);

    auto pkt_up_opt = gen_ipc_packet(*spi_frame_opt);

    // If it is READ / READ_UNREL, set the waiting response
    auto& ipc = std::get<IPCData>(pkt_up_opt->payload);


bool SpiManager::send_spi_frame(const SpiFrame& frame, std::vector<uint8_t>& recv_buf)
    bool got_response = false;

            if (spi_dev_.write(bytes.data(), nullptr, bytes.size(), SpiDev::RELIABLE) == 0) { /* ... implementation hidden ... */ }
                tx_queue_.push_front(Packet{ /* ... implementation hidden ... */ }
}

// ====================== Handle GPIO event =============================

void SpiManager::cleanup() { /* ... implementation hidden ... */ }
}

bool SpiManager::init_gpio() { /* ... implementation hidden ... */ }
    // open GPIO
}

    // create eventfd

    // create an epoll instance

    // Configure epoll to monitor the GPIO file descriptor
    struct epoll_event ev;

    // Configure eventfd to monitor stop event
    struct epoll_event ev_eventfd = { /* ... implementation hidden ... */ }


// Use the SOC wakeup PIN as an MCU interrupt to notify the SOC.
// When the MCU has data transmission needs, pull the PIN low until the transmission is complete, then pull it high.

uint8_t SpiManager::read_gpio_value(uint8_t &last_level) { /* ... implementation hidden ... */ }
}


uint8_t SpiManager::check_gpio_level_and_notify(uint8_t &last_level) { /* ... implementation hidden ... */ }
    if (true/* new_level != last_level */) {
            tx_queue_.push_front(Packet{ /* ... implementation hidden ... */ }
}

void SpiManager::gpioMonitorThread() { /* ... implementation hidden ... */ }
        // Clear the initial GPIO interrupt status
}

                // On the first check, trigger and send the event
                // -------- Loop polling to check for level changes --------
                const int max_poll_ms = 500;
                for (int elapsed = 0; elapsed < max_poll_ms && running_; elapsed += 10) { /* ... implementation hidden ... */ }
                    // If it returns to High, the loop can terminate early
}
#endif
