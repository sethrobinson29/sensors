#pragma once
#include "ringbuff.h"
#include "packet.h"
#include <cstdint>

void consumer_thread(RingBuffer<SensorPacket, 64>& ring, uint16_t port);
