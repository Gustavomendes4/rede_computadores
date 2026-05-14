#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

#define MAXBUF 65536
#define PORT 46160

int main()
{
    WSADATA wsa;
    SOCKET sock;
    int recv_len;
    int slen;

    char buffer[MAXBUF];

    struct sockaddr_in si_me;
    struct sockaddr_in si_other;

    // Init Winsock
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("WSAStartup failed: %d\n", WSAGetLastError());
        return 1;
    }

    // Create socket
    sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET) {
        printf("socket error: %d\n", WSAGetLastError());
        return 1;
    }

    // Bind config
    memset(&si_me, 0, sizeof(si_me));
    si_me.sin_family = AF_INET;
    si_me.sin_port = htons(PORT);
    si_me.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (struct sockaddr*)&si_me, sizeof(si_me)) == SOCKET_ERROR) {
        printf("bind error: %d\n", WSAGetLastError());
        return 1;
    }

    printf("Servidor ouvindo na porta %d...\n", PORT);

    while (1)
    {
        slen = sizeof(si_other);
        memset(buffer, 0, MAXBUF);

        recv_len = recvfrom(sock, buffer, MAXBUF, 0,
                            (struct sockaddr*)&si_other, &slen);

        if (recv_len == SOCKET_ERROR) {
            printf("recvfrom error: %d\n", WSAGetLastError());
            break;
        }

        printf("\nRecebido de %s:%d\n",
               inet_ntoa(si_other.sin_addr),
               ntohs(si_other.sin_port));

        printf("Mensagem: %s\n", buffer);
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}