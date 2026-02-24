// SpiCommon.h
#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <type_traits>
#include <array>

//
// SPI IPC Protocol Definitions
// Shared by Client and Server (SPI service)
//
// Each message has the following structure:
//     SEQ_ID: 2 bytes, the message sequence number (little endian)
//     MSG_TYPE: 1 byte, the message type
//     ERROR_CODE: 1 byte, only valid in spi-service's RESPONSE
//     LEN: 2 bytes, payload length (little endian)
//     DATA: variable-length payload
//     CHECKSUM: 2 bytes, 16-bit sum of all fields except CHECKSUM
//
// Command modes:
// 1) Execute / Response
//    Direction: SoC --> MCU
//    Purpose: Operations that require execution and a reply
//    Flow: Client sends an Execute Message; after completing the action,
//          the MCU replies with a Response Message
//    Rule: The Execute Message and its corresponding Response Message
//          share the same Sequence ID
//
// 2) Set (no Response)
//    Direction: SoC --> MCU
//    Purpose: One-way configuration, no acknowledgment required
//
// 3) Notify (from MCU)
//    Direction: MCU --> SoC
//    Purpose: Event notifications, e.g., sensor data updates
//
// 4) Notify / Set
//    Direction: MCU --> SoC
//    Purpose: Operations that require execution and a reply
//    Flow: Client receives a Notify Message from the MCU, performs
//          the requested action, and replies with a Set Message
//    Rule: The Notify Message and its corresponding Set Message
//          share the same Sequence ID
//
//  Client must actively reconnect to the SPI service if the socket is unexpectedly closed (e.g. service restart).

namespace SpiCommon {
// ========== Constants ==========
// Message Type reserved ranges:
//   0x00 ~ 0x0F: Reserved
//   0x10 ~ 0x1F: Client/Server commands
//   0x20 ~ 0xEF: General
//   0xF0 ~ 0xFF: Internal/Debug
enum class MsgType : uint8_t { /* ... implementation hidden ... */ }
    // Client --> SPI Service
                            //     Data is a little-endian 16-bit array.
                            //     Values ≥ CMD_GROUP_ID_BASE are mapped to predefined command groups(CMD_GROUP).
                            // Clients register the MCU commands they can handle, including:
                            //     Notifications: unsolicited MCU messages
                            //          Requests: commands requiring a response
                            // The system uses this registration to route incoming MCU messages to the appropriate client handler.
    // Client --> SPI Service ---> MCU
    // Client <--- SPI Service <--- MCU
    // Client <--- SPI Service
    // Client <--- SPI Service <-- MCU
enum class ErrorCode : uint8_t { /* ... implementation hidden ... */ }
struct Message { /* ... implementation hidden ... */ }
// ========== MCU(Sub) Command Enum ==========, sync from NORDIC/app/inc/hal/command_dispatcher.h
//       [get_imei][get_staus][notification][get_imei]get_fw_info # step 1, add MCU command enum
enum class McuCommand : uint16_t { /* ... implementation hidden ... */ }
    // NOTE: Add other sub-command IDs here in the future
    /* Cellular Commands (MCU -> SoC) */
    /* log Commands */
    /* Cellular Responses (SoC -> MCU) */
    /* Cellular Events (SoC -> MCU) */
    // Dev Info Commands
    //GPS command
    // WIFI common commands
    // WIFI STA mode commands
    // WIFI AP mode commands
    // WIFI commands added later
    // Dummy sub command: indicates the max wifi sub-command id
    // FTM via SPI Commands
    // Fota Commands
// ========== Predefined Command Groups ==========
const std::array<std::vector<uint16_t>, CMD_GROUP_COUNT> CMD_GROUP = { /* ... implementation hidden ... */ }
// ========== Utility Functions ==========
// Core function: convert any byte sequence to a hex string (uppercase + space-separated)
inline std::string bytesToHexString(const uint8_t* data, size_t len, size_t maxBytes = 0) { /* ... implementation hidden ... */ }
}

inline std::string bytesToHexString(const std::vector<uint8_t>& buf, size_t maxBytes = 0) {
}

inline std::string bytesToShortHexString(const uint8_t* rx_buf, size_t len) {
}

    if (len > (MAX_HEX_STRING_LOG_LEN + TAIL_SIZE)) {
}

inline std::string bytesToShortHexString(const std::vector<uint8_t>& buf) {
}

// Generic integral -> hex string (Little Endian)
inline std::string intToHexString(T value) {
}

// Convert hex string to binary
inline std::vector<uint8_t> hexStringToBytes(const std::string& hex) {
}

// Format message buffer into hex string for logging
inline std::string msgToHexString(const uint8_t* buf, size_t len) {
}


    // SEQ_ID (2 bytes, little endian)

    // MSG_TYPE (1 byte)
    oss << "MSG_TYPE=0x" << std::setw(2) << std::setfill('0') << static_cast<int>(buf[offset]) << " ";

    // ERROR_CODE (1 byte)
    oss << "ERR=0x" << std::setw(2) << std::setfill('0') << static_cast<int>(buf[offset]) << " ";

    // LEN (2 bytes, little endian)

    // DATA (payload_len bytes)
    if (payload_len > 0 && offset + payload_len <= len - 2) { // minus 2 for checksum
}
    } else {
        // oss << "(invalid length)";

    // CHECKSUM (2 bytes at the end)
    if (len >= offset + 2) {
}


inline std::string MsgTypeToStr(MsgType msg) {
}

// sum of all word in 16-bit Little Endian words
inline uint16_t calcChecksum(const uint8_t* buf, size_t len) {
}

    if (i < len) {
}

inline uint16_t get_mcu_code(std::vector<uint8_t>& data) {
}

// Pack message into binary buffer
inline std::vector<uint8_t> packMessage(uint16_t seq,
{
    // SEQ_ID: 2 bytes, little endian
    // MSG_TYPE: 1 byte
    // ERROR_CODE: 1 byte
    // LEN: 2 bytes, little endian
    // DATA: variable length
    // CHECKSUM: 2 bytes, sum of all previous bytes
}

inline bool unpackMessage(const std::vector<uint8_t>& buf, Message& msg_out) {
    // SEQ_ID
    // MSG_TYPE
    // ERROR_CODE
    // LEN
    // DATA
}

    // CHECKSUM


// ========== Sample Code ==========
//
//  #include <sys/socket.h>
//  #include <sys/un.h>
//  #include <unistd.h>
//  #include <cstring>
//
//  #include "SpiCommon.h"
//
//  // Create a UNIX domain socket
//  int sock = socket(AF_UNIX, SOCK_STREAM, 0);
//  if (sock < 0) {
//      perror("socket"); // Print error if socket creation fails
//      return 1;
//  }
//
//  // Prepare the socket address structure
//  sockaddr_un addr{};
//  addr.sun_family = AF_UNIX; // Specify UNIX domain
//  std::strncpy(addr.sun_path, SpiCommon::IPC_SOCKET_PATH, sizeof(addr.sun_path) - 1);
//  // Copy the socket path, leaving room for null terminator
//
//  // Connect to the server socket
//  if (connect(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
//      perror("connect"); // Print error if connection fails
//      close(sock);       // Close socket before exiting
//      return 1;
//  }
//
//  // Read data from the socket
//  ssize_t bytes_read = read(sock, buf, sizeof(buf) - 1);
//  // read() returns the number of bytes actually read, or -1 on error
//  // buf is a buffer to store the received data
//  // sizeof(buf) - 1 leaves space for a null terminator if needed (for text)
//
//  // Write data to the socket
//  ssize_t bytes_written = write(sock, data.data(), data.size());
//  // write() returns the number of bytes actually written to the socket
//  // On success: returns a non-negative number ≤ data.size()
//  //   - This number may be less than data.size() if the socket buffer is full
//  // On error: returns -1 and sets errno
//  // Note: For blocking sockets, write usually writes all bytes unless an error occurs
//
//  // Close the socket when done
//  close(sock);
