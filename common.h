#pragma once

#include <cstdio>
#include <cstdarg>
#include <cstring>
#include <cerrno>
#include <ctime>
#include <mutex>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <dlt/dlt.h>

#define LOG_TAG "spi-service"
#define APP_TAG "SPI"
#define SPI_SERVICE_CTX ctx_spi_service
#define SYSTEM_CTX fault_type_system
#define COMM_CTX fault_type_comm


#define LOGF(fmt, ...) log_print(SPI_SERVICE_CTX, LogLevel::FATAL, LOG_TAG, fmt, ##__VA_ARGS__)
#define LOGE(fmt, ...) log_print(SPI_SERVICE_CTX, LogLevel::ERROR, LOG_TAG, fmt, ##__VA_ARGS__)
#define LOGW(fmt, ...) log_print(SPI_SERVICE_CTX, LogLevel::WARN,  LOG_TAG, fmt, ##__VA_ARGS__)
#define LOGI(fmt, ...) log_print(SPI_SERVICE_CTX, LogLevel::INFO,  LOG_TAG, fmt, ##__VA_ARGS__)
#define LOGD(fmt, ...) log_print(SPI_SERVICE_CTX, LogLevel::DEBUG, LOG_TAG, fmt, ##__VA_ARGS__)

#define SYS_LOG(fmt, ...) log_print(SYSTEM_CTX, LogLevel::FATAL, LOG_TAG, fmt, ##__VA_ARGS__) // SSF-690
#define COMM_LOG(fmt, ...) log_print(COMM_CTX, LogLevel::FATAL, LOG_TAG, fmt, ##__VA_ARGS__) // SSF-838

enum class LogLevel { FATAL, ERROR, WARN, INFO, DEBUG };

inline void log_print(DltContext& ctx, LogLevel level, const char* tag, const char* fmt, ...) {
}

    const int MAX_LOG_SIZE = 1024;
    std::vector<char> buffer(MAX_LOG_SIZE);


    int header_len = snprintf(buffer.data(), MAX_LOG_SIZE, "[%s] ", tag);


