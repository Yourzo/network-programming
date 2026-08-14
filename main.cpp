#include <cstring>
#include <iostream>
#include <memory>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#include "logger/Logger.h"

int main(int argc, char *argv[]) {

    int status;
    struct addrinfo hints;
    struct addrinfo *servInfo;
    char ipstr[INET6_ADDRSTRLEN];

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM; //tcp
    // std::string port;

    if ((status = getaddrinfo(argv[1], NULL, &hints, &servInfo)) != 0) {
        zuray::Logger::logger().err(gai_strerror(status));
        exit(1);
    }
    struct addrinfo *curr = servInfo;
    zuray::Logger::logger().info("Ip addresses for: " + std::string(argv[1]));
    do {
        struct sockaddr_in *ipv4;
        struct sockaddr_in6 *ipv6;
        void *addr;
        std::string IPv;
        if (curr->ai_family == AF_INET) {
            ipv4 = reinterpret_cast<sockaddr_in *>(curr->ai_addr);
            addr = &(ipv4->sin_addr);
            IPv = "IPv4";
        } else if (curr->ai_family == AF_INET6) {
            ipv6 = reinterpret_cast<sockaddr_in6 *>(curr->ai_addr);
            addr = &(ipv6->sin6_addr);
            IPv = "IPv6";
        } else {
            continue;
        }

        if (inet_ntop(curr->ai_family, addr, ipstr, sizeof ipstr) == nullptr) {
            zuray::Logger::logger().err("inet_ntop");
        }
        zuray::Logger::logger().info("ip version: " + IPv + " ip is: " + std::string(ipstr));
        curr = curr->ai_next;
    } while (curr != NULL);
    return 0;
}