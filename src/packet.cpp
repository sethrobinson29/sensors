#include "packet.h"
#include <cstring>
#include <stdexcept>

static void write_u32(uint8_t* p, uint32_t v) {
      p[0] =  v        & 0xFF;
      p[1] = (v >>  8) & 0xFF;
      p[2] = (v >> 16) & 0xFF;
      p[3] = (v >> 24) & 0xFF;
  }

  static void write_u64(uint8_t* p, uint64_t v) {
      for (int i = 0; i < 8; ++i)
          p[i] = (v >> (8 * i)) & 0xFF;
  }

  static uint32_t read_u32(const uint8_t* p) {
      return (uint32_t)p[0]
           | (uint32_t)p[1] <<  8
           | (uint32_t)p[2] << 16
           | (uint32_t)p[3] << 24;
  }

  static uint64_t read_u64(const uint8_t* p) {
      uint64_t v = 0;
      for (int i = 0; i < 8; ++i)
          v |= (uint64_t)p[i] << (8 * i);
      return v;
  }

  std::array<uint8_t, PACKET_BYTES> serialize(const SensorPacket& pkt) {
      std::array<uint8_t, PACKET_BYTES> buf{};
      write_u32(buf.data(), pkt.sensor_id);
      buf[4] = static_cast<uint8_t>(pkt.type);
      uint32_t f;
      std::memcpy(&f, &pkt.value, 4);
      write_u32(buf.data() + 5, f);
      write_u64(buf.data() + 9, pkt.timestamp_ms);
      return buf;
  }

  SensorPacket deserialize(const uint8_t* buf, size_t len) {
      if (len < PACKET_BYTES)
          throw std::runtime_error("packet too short");
      SensorPacket pkt;
      pkt.sensor_id = read_u32(buf);
      pkt.type      = static_cast<SensorType>(buf[4]);
      uint32_t f    = read_u32(buf + 5);
      std::memcpy(&pkt.value, &f, 4);
      pkt.timestamp_ms = read_u64(buf + 9);
      return pkt;
  }

  const char* sensor_type_name(SensorType t) {
      switch (t) {
          case SensorType::TEMPERATURE: return "TEMPERATURE";
          case SensorType::WIND_SPEED:  return "WIND_SPEED";
          case SensorType::PROXIMITY:   return "PROXIMITY";
          case SensorType::HUMIDITY:    return "HUMIDITY";
          default:                      return "UNKNOWN";
      }
  }

const char* sensor_unit(SensorType t) {
    switch (t) {
        case SensorType::TEMPERATURE: return "C";
        case SensorType::WIND_SPEED:  return "m/s";
        case SensorType::PROXIMITY:   return "m";
        case SensorType::HUMIDITY:    return "%";
        default:                      return "";
    }
}