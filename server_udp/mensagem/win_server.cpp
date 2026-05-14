/*
    Simple UDP server - Windows version
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

#define BUFLEN 512
#define PORT 8888

void die(const char *s) {
    perror(s);
    exit(1);
}

int main(void)
{
    WSADATA wsa;
    SOCKET s;
    struct sockaddr_in si_me, si_other;
    int slen = sizeof(si_other);
    int recv_len;
    char buf[BUFLEN];

    printf("Initializing Winsock...\n");
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("Failed. Error Code: %d\n", WSAGetLastError());
        return 1;
    }

    // Create socket
    if ((s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)) == INVALID_SOCKET) {
        printf("socket failed. Error Code: %d\n", WSAGetLastError());
        return 1;
    }

    // Prepare sockaddr_in structure
    memset((char *)&si_me, 0, sizeof(si_me));
    si_me.sin_family = AF_INET;
    si_me.sin_port = htons(PORT);
    si_me.sin_addr.s_addr = INADDR_ANY;

    // Bind
    if (bind(s, (struct sockaddr*)&si_me, sizeof(si_me)) == SOCKET_ERROR) {
        printf("bind failed. Error Code: %d\n", WSAGetLastError());
        return 1;
    }

    // Listening loop
    while (1)
    {
        printf("Waiting for data...\n");

        recv_len = recvfrom(s, buf, BUFLEN, 0,
                            (struct sockaddr*)&si_other, &slen);

        if (recv_len == SOCKET_ERROR) {
            printf("recvfrom() failed. Error Code: %d\n", WSAGetLastError());
            return 1;
        }

        buf[recv_len] = '\0'; // garantir string válida

        printf("Received packet from %s:%d\n",
               inet_ntoa(si_other.sin_addr),
               ntohs(si_other.sin_port));

        printf("Data: %s\n", buf);

        // Echo back
        if (sendto(s, buf, recv_len, 0,
                   (struct sockaddr*)&si_other, slen) == SOCKET_ERROR) {
            printf("sendto() failed. Error Code: %d\n", WSAGetLastError());
            return 1;
        }
    }

    closesocket(s);
    WSACleanup();

    return 0;
}