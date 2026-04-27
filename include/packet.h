#pragma once
#include <cstdint>
#include <array>
#include <cstddef>

enum class SensorType: uint8_t {
    TEMPERATURE = 0,
    WIND_SPEED = 1,
    PROXIMITY = 2,
    HUMIDITY = 3
};

struct SensorPacket {
    uint32_t sensor_id;
    SensorType type;
    float value;
    uint64_t timestamp_ms;
};

constexpr size_t PACKET_BYTES = 17;

std::array<uint8_t, PACKET_BYTES> serialize(const SensorPacket &pkt);
SensorPacket deserialize(const uint8_t *buf, size_t len);
const char* sensor_type_name(SensorType t);
const char* sensor_unit(SensorType t);