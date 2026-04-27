#include "packet.h"
#include "ringbuff.h"
#include "producer.h"
#include "consumer.h"
#include "display.h"
#include "logger.h"

#ifdef _WIN32
    #include <winsock2.h>
#endif

#include <thread>
#include <vector>

static constexpr uint16_t    PORT = 9000;
static constexpr const char* HOST = "127.0.0.1";

int main() {
#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
#endif

    RingBuffer<SensorPacket, 64> ring;
    Logger logger("sensors.log");

    std::thread consumer([&ring]          { consumer_thread(ring, PORT);        });
    std::thread display ([&ring, &logger] { display_thread(ring, 500, logger);  });
    consumer.detach();
    display.detach();

    struct SensorDef { uint32_t id; SensorType type; int interval_ms; };
    std::vector<SensorDef> defs = {
        { 1, SensorType::TEMPERATURE, 1000 },
        { 2, SensorType::WIND_SPEED,   800 },
        { 3, SensorType::PROXIMITY,    600 },
        { 4, SensorType::HUMIDITY,    1200 },
    };

    std::vector<std::thread> producers;
    for (auto& d : defs)
        producers.emplace_back(producer_thread, d.id, d.type, d.interval_ms, HOST, PORT);

    for (auto& t : producers)
        t.join();

#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
