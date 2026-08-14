#include <cstring>
#include <iostream>
#include <memory>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#include "logger/Logger.h"

#define LOG zuray::Logger::logger()

int main() {
    addrinfo hints{}, *res;
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    int status;
    std::string socket_str = "1234";
    if ((status = getaddrinfo(nullptr, socket_str.c_str(), &hints, &res)) != 0) {
        LOG.err(gai_strerror(status));
        exit(1);
    }
    int sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sockfd == -1) {
        LOG.err("socket() error: " + std::string(strerror(errno)));
        exit(1);
    }
    const int yes = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    if (bind(sockfd, res->ai_addr, res->ai_addrlen) == -1) {
        LOG.err("bind() error: " + std::string(strerror(errno)));
    }

    if (listen(sockfd, 10) == -1) {
        LOG.err("listen() error: " + std::string(strerror(errno)));
    }
    LOG.info("Listening on: localhost " + socket_str);
    sockaddr_storage incoming_addr;
    socklen_t addr_size = sizeof incoming_addr;
    int nReq = 3;
    while (--nReq) {

        int msg_fd = accept(sockfd, reinterpret_cast<sockaddr *>(&incoming_addr), &addr_size);

        char *msg = "Hello dear client!\n";
        int len = strlen(msg);
        int bytes_sent = send(msg_fd, msg, len, 0);
        if (bytes_sent == -1) {
            LOG.err("send() error: " + std::string(strerror(errno)));
        }
        if (shutdown(msg_fd, SHUT_WR) == -1) {
            LOG.err("shutdown() error: " + std::string(strerror(errno)));
        }
        if (close(msg_fd) == -1) {
            LOG.err("close() error: " + std::string(strerror(errno)));
        }
    }
    return 0;
}