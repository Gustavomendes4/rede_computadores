#include <stdio.h>
#include <winsock2.h>

#include <time.h>


#include <string.h>

double get_time() {
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / f.QuadPart;
}

int main() {
    
    WSADATA wsa;
    SOCKET server_fd, client_fd;
    struct sockaddr_in server, client;
    int c;
    char buffer[1024] = "Ola, Eduardo";

    // Inicializa Winsock
    WSAStartup(MAKEWORD(2,2), &wsa);

    // Cria socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // Bind
    bind(server_fd, (struct sockaddr*)&server, sizeof(server));

    // Escuta
    listen(server_fd, 1);
    printf("Servidor aguardando conexao...\n");

    c = sizeof(struct sockaddr_in);
    client_fd = accept(server_fd, (struct sockaddr*)&client, &c);

    if (client_fd == INVALID_SOCKET) {
        printf("Erro no accept\n");
        return -1;
    }

    printf("Cliente conectado!\n");


    double start = get_time();

    send(client_fd, buffer, strlen(buffer), 0);
    
    int bytes = recv(client_fd, buffer, sizeof(buffer)-1, 0);
    
    if (bytes > 0) {
        buffer[bytes] = '\0';
    }

    //gettime()
    double end = get_time();


    printf("Tempo total de resposta (TTR): %.3fs\n", end - start);

    printf("-> %s", buffer);

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();

    return 0;
}