#include "consumer.h"
#include "packet.h"

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <unistd.h>
#endif

void consumer_thread(RingBuffer<SensorPacket, 64>& ring, uint16_t port) {
#ifdef _WIN32
    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
#else
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
#endif

    sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_port        = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));

    uint8_t buf[PACKET_BYTES];
    while (true) {
        int n = recvfrom(sock, reinterpret_cast<char*>(buf), sizeof(buf), 0, nullptr, nullptr);
        if (n < 0) break;
        try {
            ring.push(deserialize(buf, n));
        } catch (...) {}
    }
}
