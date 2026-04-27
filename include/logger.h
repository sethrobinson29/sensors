#pragma once
#include "packet.h"
#include <fstream>
#include <optional>
#include <mutex>
#include <string>

struct ThresholdConfig {
    std::optional<float> high;
    std::optional<float> low;
};

class Logger {
    std::ofstream      file_;
    mutable std::mutex mtx_;

    static const ThresholdConfig& threshold_for(SensorType t);
    void write(const SensorPacket& pkt, const char* condition);

public:
    explicit Logger(const std::string& path);
    void check_and_log(const SensorPacket& pkt);
};
