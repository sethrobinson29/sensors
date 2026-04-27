#include "sensor.h"
#include <chrono>

std::pair<float, float> Sensor::range_for(SensorType t) {
    switch (t) {
        case SensorType::TEMPERATURE: return { -40.f,  50.f };
        case SensorType::WIND_SPEED:  return {   0.f, 100.f };
        case SensorType::PROXIMITY:   return {   0.f, 500.f };
        case SensorType::HUMIDITY:    return {   0.f, 100.f };
        default:                      return {   0.f,   1.f };
    }
}

Sensor::Sensor(uint32_t id, SensorType type)
    : id_(id), type_(type), rng_(std::random_device{}())
{
    auto [lo, hi] = range_for(type);
    dist_ = std::uniform_real_distribution<float>(lo, hi);
}

SensorPacket Sensor::read() {
    auto now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()
    ).count();
    return { id_, type_, dist_(rng_), static_cast<uint64_t>(now) };
}
