#pragma once
#include <atomic>
#include <thread>
#include <sys/eventfd.h>

#include "MessageQueue.h"
#include "Packet.h"
#include "SpiFrame.h"
#include "SpiDev.h"
#include "SeqMapper.h"

// SPI Frame format:
// DIRECTION (1 byte): MCU->SOC: 0x55, SOC->MCU: 0xAA
// SEQ_ID (2 bytes)
// CMD_ID (1 byte)
// PAYLOAD_LEN (2 bytes)
// PAYLOAD: SUB_CMD_ID (2 bytes) + Data (zero padding up to MAX_SPI_FRAME_SIZE bytes)
// CHECKSUM (2 bytes)

class SpiManager {
    int seq_id_{ /* ... implementation hidden ... */ }
}
