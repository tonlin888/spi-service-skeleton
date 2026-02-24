#include "SpiDev.h"
#include "SpiCommon.h"
#include "common.h"
#include "SpiFrame.h"
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <errno.h>
#include <thread>

#include <linux/spi/spidev.h>

#define LOG_TAG "SpiDev"


bool SpiDev::open_dev() { /* ... implementation hidden ... */ }
}




void SpiDev::close_dev() { /* ... implementation hidden ... */ }
}

int SpiDev::do_transfer(const uint8_t* tx_buf, uint8_t* rx_buf, size_t len) { /* ... implementation hidden ... */ }
    struct spi_ioc_transfer tr{ /* ... implementation hidden ... */ }
}

int SpiDev::transfer_locked(const uint8_t* tx_buf, uint8_t* rx_buf, size_t len) { /* ... implementation hidden ... */ }
}

int SpiDev::transfer_reliable_locked(const uint8_t* tx_buf, uint8_t* rx_buf, size_t len) { /* ... implementation hidden ... */ }
    auto try_transfer = [&](const uint8_t* tx, uint8_t* rx) { /* ... implementation hidden ... */ }
    for (int i = 0; i < SPI_RETRY_COUNT; ++i) { /* ... implementation hidden ... */ }
        // Try write
        // request is sent once; no retransmission before MCU response.
        // Try read
}


int SpiDev::write1(const uint8_t* tx_buf, uint8_t* rx_buf, size_t len) { /* ... implementation hidden ... */ }
    // Unreliable mode: transfer data once, no need to check MCU_READY_FLAG
}

int SpiDev::write1_reliable(const uint8_t* tx_buf, uint8_t* rx_buf, size_t len, uint16_t seq_id, Command cmd_id) { /* ... implementation hidden ... */ }
    // if the beginning of the received data is not MCU_READY_FLAG, retry reading up to SPI_RETRY_COUNT times.
}

    // check ACK / RESPONSE
    // ignore checking the ack's sequence for SERVICE_MCU_REQUEST since it's assigned by MCU. (from Eddie)
    // dummy_buf_ keep the lastest data received from MCU, if rx_buf is nullptr

    // Only when rx_buf != nullptr, it indicates that we are in a reading sequence and will receive a response message.
    if (rx_buf != nullptr && res.cmd == Command::RESPONSE) { /* ... implementation hidden ... */ }
}
    } else if (!(res.cmd == Command::ACK_STATUS && res.good))  { /* ... implementation hidden ... */ }

int SpiDev::read1(uint8_t* rx_buf, size_t len, uint16_t seq_id, bool reliable) { /* ... implementation hidden ... */ }
    // If the beginning of the received data is not MCU_READY_FLAG, retry reading up to SPI_RETRY_COUNT times.
}

    // RESPONSE checked and read restarted only in reliable mode.
        if (res.good && res.cmd == Command::RESPONSE) { /* ... implementation hidden ... */ }
}

int SpiDev::send_ack(uint16_t seq, uint8_t status) { /* ... implementation hidden ... */ }
                            Command::ACK_STATUS, std::vector<uint8_t>{ /* ... implementation hidden ... */ }
}

SpiDev::FrameResult SpiDev::verify_rx_frame(const uint8_t* rx_buf, size_t len, uint16_t expected_seq_id, VerifyOption option) { /* ... implementation hidden ... */ }
    if (len != SpiCommon::MAX_SPI_FRAME_SIZE) { /* ... implementation hidden ... */ }
}


    // verify seq_id
    if (option != VerifyOption::IGNORE_SEQUENCE_ID && spi_frame.seq_id_ != expected_seq_id) { /* ... implementation hidden ... */ }
}




// ===== public SpiDev interface =====
int SpiDev::write(const uint8_t* tx_buf, uint8_t* rx_buf, size_t len, bool reliable) { /* ... implementation hidden ... */ }
    if (len != SpiCommon::MAX_SPI_FRAME_SIZE) { /* ... implementation hidden ... */ }
        for (int attempt = 0; attempt < SPI_RETRY_COUNT; attempt++) { /* ... implementation hidden ... */ }
            // write successfully
            // do not resend the request until a response from the MCU is received.
}

int SpiDev::read(const uint8_t* tx_buf, uint8_t* rx_buf, size_t len, bool reliable) { /* ... implementation hidden ... */ }
    if (len != SpiCommon::MAX_SPI_FRAME_SIZE) { /* ... implementation hidden ... */ }
}


// this function applies to MCU-initiated read or write operations.
int SpiDev::read_async(uint8_t* rx_buf, size_t len) { /* ... implementation hidden ... */ }
    if (len != SpiCommon::MAX_SPI_FRAME_SIZE) { /* ... implementation hidden ... */ }
    // If the beginning of the received data is not MCU_READY_FLAG, retry reading up to SPI_RETRY_COUNT times.
}

    if (cmd == SpiFrame::Command::WRITE || cmd == SpiFrame::Command::READ) { /* ... implementation hidden ... */ }
            if (cmd == SpiFrame::Command::WRITE) { /* ... implementation hidden ... */ }
}
    } else if (cmd != SpiFrame::Command::WRITE_UNREL && cmd != SpiFrame::Command::READ_UNREL) { /* ... implementation hidden ... */ }

