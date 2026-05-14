#include <stdio.h>
#include <winsock2.h>
#include <Windows.h>

#pragma comment(lib, "ws2_32.lib")

const char remote_ip[] = "127.0.0.1";
const int remote_port = 8080;

double get_time() {
    LARGE_INTEGER f, c;

    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);

    return (double)c.QuadPart / f.QuadPart;
}

int main() {
    WSADATA wsa;
    SOCKET sock;

    struct sockaddr_in server;

    char buffer[1024] = "Mensagem via UDP";
    
    // Inicializa WinSock
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("Falha na inicializacao do WinSock\n");
        return 1;
    }

    // Cria socket UDP
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock == INVALID_SOCKET) {
        printf("Erro ao criar socket\n");
        WSACleanup();
        return 1;
    }

    // Configura servidor
    server.sin_family = AF_INET;
    server.sin_port = htons(remote_port);
    server.sin_addr.s_addr = inet_addr(remote_ip);

    // Envia dados

    double start = get_time();

    int enviado = sendto(
        sock,
        buffer,
        strlen(buffer),
        0,
        (struct sockaddr*)&server,
        sizeof(server)
    );

    if (enviado == SOCKET_ERROR) {
        printf("Erro ao enviar dados\n");
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    printf("Mensagem enviada!\n");

    // Recebe resposta
    int server_len = sizeof(server);

    int recebido = recvfrom(
        sock,
        buffer,
        sizeof(buffer) - 1,
        0,
        (struct sockaddr*)&server,
        &server_len
    );

    double end = get_time();

    if (recebido == SOCKET_ERROR) {
        printf("Erro ao receber dados\n");
    } else {
        buffer[recebido] = '\0';
        printf("Resposta recebida: %s | tempo(rtt): %.6fs\n", buffer, end - start);
    }

    closesocket(sock);
    WSACleanup();

    return 0;
}