/*
    Simple UDP client - Windows version
*/
#define _WIN32_WINNT 0x0600

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <winsock2.h>
#include <ws2tcpip.h>


// #pragma comment(lib, "ws2_32.lib")

#define SERVER "10.34.57.162"
#define BUFLEN 512
#define PORT 8888

void die(const char *s)
{
    perror(s);
    exit(1);
}

int main(void)
{
    WSADATA wsa;
    SOCKET s;
    struct sockaddr_in si_other;
    int slen = sizeof(si_other);
    int recv_len;

    char buf[BUFLEN];
    char message[BUFLEN];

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

    // Setup address
    memset((char *)&si_other, 0, sizeof(si_other));
    si_other.sin_family = AF_INET;
    si_other.sin_port = htons(PORT);

    si_other.sin_addr.s_addr = inet_addr(SERVER);

    if (si_other.sin_addr.s_addr == INADDR_NONE) {
        printf("Invalid address\n");
        return 1;
    }

    while (1)
    {
        printf("Enter message: ");
        fgets(message, sizeof(message), stdin);

        // enviar mensagem
        if (sendto(s, message, (int)strlen(message), 0,
                   (struct sockaddr*)&si_other, slen) == SOCKET_ERROR)
        {
            printf("sendto() failed. Error Code: %d\n", WSAGetLastError());
            return 1;
        }

        // limpar buffer
        memset(buf, '\0', BUFLEN);

        // receber resposta
        recv_len = recvfrom(s, buf, BUFLEN, 0,
                            (struct sockaddr*)&si_other, &slen);

        if (recv_len == SOCKET_ERROR) {
            printf("recvfrom() failed. Error Code: %d\n", WSAGetLastError());
            return 1;
        }

        buf[recv_len] = '\0';
        printf("Server reply: %s\n", buf);
    }

    closesocket(s);
    WSACleanup();

    return 0;
}