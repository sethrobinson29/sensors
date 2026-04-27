#pragma once
#include "ringbuff.h"
#include "packet.h"
#include "logger.h"

void display_thread(RingBuffer<SensorPacket, 64>& ring, int interval_ms, Logger& logger);
