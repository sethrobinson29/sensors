#include "logger.h"
#include <cstdio>
#include <stdexcept>

static const ThresholdConfig THRESHOLDS[] = {
    /* TEMPERATURE */ { 45.0f,        -35.0f       },
    /* WIND_SPEED  */ { 90.0f,        std::nullopt },
    /* PROXIMITY   */ { std::nullopt, 15.0f        },
    /* HUMIDITY    */ { 95.0f,        std::nullopt },
};

const ThresholdConfig& Logger::threshold_for(SensorType t) {
    return THRESHOLDS[static_cast<uint8_t>(t)];
}

Logger::Logger(const std::string& path) : file_(path, std::ios::app) {
    if (!file_)
        throw std::runtime_error("failed to open log: " + path);
}

void Logger::write(const SensorPacket& pkt, const char* condition) {
    std::lock_guard<std::mutex> lock(mtx_);
    char line[128];
    std::snprintf(line, sizeof(line),
        "[%llu ms] ALERT Sensor %u | %-12s | %7.2f %-4s | %s threshold exceeded\n",
        (unsigned long long)pkt.timestamp_ms,
        pkt.sensor_id,
        sensor_type_name(pkt.type),
        pkt.value,
        sensor_unit(pkt.type),
        condition);
    file_ << line;
    file_.flush();
}

void Logger::check_and_log(const SensorPacket& pkt) {
    const auto& cfg = threshold_for(pkt.type);
    if (cfg.high && pkt.value > *cfg.high)
        write(pkt, "HIGH");
    else if (cfg.low && pkt.value < *cfg.low)
        write(pkt, "LOW");
}
