#include "producer.h"
#include "sensor.h"
#include "packet.h"

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
#endif

#include <thread>
#include <chrono>

void producer_thread(uint32_t sensor_id, SensorType type, int interval_ms, const char* host, uint16_t port) {
    Sensor sensor(sensor_id, type);

#ifdef _WIN32
    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
#else
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
#endif

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port   = htons(port);
    inet_pton(AF_INET, host, &addr.sin_addr);

    while (true) {
        auto pkt = sensor.read();
        auto buf = serialize(pkt);
        sendto(sock,
               reinterpret_cast<const char*>(buf.data()),
               buf.size(), 0,
               reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
        std::this_thread::sleep_for(std::chrono::milliseconds(interval_ms));
    }
}
