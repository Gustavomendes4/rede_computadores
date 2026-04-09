#include <stdio.h>
#include <winsock2.h>

int main() {
    WSADATA wsa;
    SOCKET server_fd, client_fd;
    struct sockaddr_in server, client;
    int c;
    char buffer[1024];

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

    printf("Cliente conectado!\n");

    while (1) {
        memset(buffer, 0, sizeof(buffer));

        recv(client_fd, buffer, sizeof(buffer), 0);
        printf("Cliente: %s\n", buffer);

        printf("Servidor: ");
        fgets(buffer, sizeof(buffer), stdin);

        send(client_fd, buffer, strlen(buffer), 0);
    }

    closesocket(server_fd);
    WSACleanup();

    return 0;
}