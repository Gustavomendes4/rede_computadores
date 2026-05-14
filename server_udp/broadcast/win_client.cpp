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
    int status, buflen;
    int sinlen;
    char buffer[MAXBUF];
    struct sockaddr_in sock_in;
    int yes = 1;

    // Inicializar Winsock
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("WSAStartup failed. Error: %d\n", WSAGetLastError());
        return 1;
    }

    sinlen = sizeof(struct sockaddr_in);
    memset(&sock_in, 0, sinlen);

    // Criar socket UDP
    sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET) {
        printf("socket failed. Error: %d\n", WSAGetLastError());
        return 1;
    }

    // Habilitar broadcast
    if (setsockopt(sock, SOL_SOCKET, SO_BROADCAST,
                   (char*)&yes, sizeof(yes)) == SOCKET_ERROR) {
        printf("setsockopt failed. Error: %d\n", WSAGetLastError());
        return 1;
    }

    // Configurar destino (broadcast CORRETO)
    sock_in.sin_family = AF_INET;
    sock_in.sin_port = htons(PORT);

    // 🔥 TROQUE ESSE IP PELO DA SUA REDE
    // Exemplo: se seu IP é 192.168.0.X → use 192.168.0.255
    sock_in.sin_addr.s_addr = inet_addr("10.34.57.255");

    // Mensagem
    strcpy(buffer, "Gustavo");
    buflen = (int)strlen(buffer);

    printf("Enviando para broadcast...\n");

    // Enviar
    status = sendto(sock, buffer, buflen, 0,
                    (struct sockaddr*)&sock_in, sinlen);

    if (status == SOCKET_ERROR) {
        printf("sendto failed. Error: %d\n", WSAGetLastError());
        return 1;
    }

    printf("Broadcast enviado! Bytes: %d\n", status);

    // Encerrar
    closesocket(sock);
    WSACleanup();

    return 0;
}