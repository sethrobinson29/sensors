#pragma once
#include "packet.h"
#include <random>

class Sensor {
    uint32_t   id_;
    SensorType type_;
    std::mt19937 rng_;
    std::uniform_real_distribution<float> dist_;

    static std::pair<float, float> range_for(SensorType t);

public:
    Sensor(uint32_t id, SensorType type);
    SensorPacket read();
};
