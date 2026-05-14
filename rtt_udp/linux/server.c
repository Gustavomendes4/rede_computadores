#include <stdio.h>
#include <stdlib.h>

#include <unistd.h>
#include <string.h>

#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {

    int server_fd;

    struct sockaddr_in server, client;

    socklen_t client_len;

    char buffer[1024];

    // Cria socket UDP
    server_fd = socket(AF_INET, SOCK_DGRAM, 0);

    if(server_fd < 0) {
        printf("Erro ao criar socket\n");
        return 1;
    }

    // Configura servidor
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // Bind
    if(bind(server_fd, (struct sockaddr*)&server, sizeof(server)) < 0) {
        printf("Erro no bind\n");
        return 1;
    }

    printf("Servidor UDP aguardando mensagem...\n");

    client_len = sizeof(client);

    // Recebe mensagem do cliente
    int bytes = recvfrom(
        server_fd,
        buffer,
        sizeof(buffer) - 1,
        0,
        (struct sockaddr*)&client,
        &client_len
    );

    if(bytes < 0) {
        printf("Erro no recvfrom\n");
        return 1;
    }

    buffer[bytes] = '\0';

    printf("Recebido: %s\n", buffer);

    // Responde cliente
    sendto(
        server_fd,
        buffer,
        strlen(buffer),
        0,
        (struct sockaddr*)&client,
        client_len
    );

    printf("Cliente respondido, servidor encerrado.\n");

    close(server_fd);

    return 0;
}