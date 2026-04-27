#include "display.h"
#include <cstdio>
#include <thread>
#include <chrono>

void display_thread(RingBuffer<SensorPacket, 64>& ring, int interval_ms, Logger& logger) {
    while (true) {
        while (auto pkt = ring.pop()) {
            printf("[%8llu ms] Sensor %u | %-12s | %7.2f %s\n",
                   (unsigned long long)pkt->timestamp_ms,
                   pkt->sensor_id,
                   sensor_type_name(pkt->type),
                   pkt->value,
                   sensor_unit(pkt->type));
            logger.check_and_log(*pkt);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(interval_ms));
    }
}
