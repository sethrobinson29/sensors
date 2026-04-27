#pragma once
#include "packet.h"
#include <cstdint>

void producer_thread(uint32_t sensor_id, SensorType type, int interval_ms, const char* host, uint16_t port);
