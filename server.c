#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 12345

struct operacao {
    int valor1;
    int valor2;
    int oper;
    int result;
};

int main() {
    int sockfd, client_sock;
    struct sockaddr_in server, client;
    socklen_t c;
    struct operacao op;

    // 1. Criar socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("erro ao criar socket");
        exit(1);
    }

    // 2. Configurar endereço
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY; // aceita qualquer IP
    server.sin_port = htons(PORT);

    // 3. Bind
    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("erro no bind");
        exit(1);
    }

    // 4. Listen
    listen(sockfd, 5);
    printf("Servidor TCP esperando na porta %d...\n", PORT);

    c = sizeof(struct sockaddr_in);

    // 5. Accept
    client_sock = accept(sockfd, (struct sockaddr *)0, (socklen_t *)0);
    if (client_sock < 0) {
        perror("erro no accept");
        exit(1);
    }

    printf("Cliente conectado!\n");

    // 6. Loop de comunicação
    while (1) {
        int r = recv(client_sock, &op, sizeof(op), 0);
        if (r <= 0) break;

        switch (op.oper) {
            case 1: op.result = op.valor1 + op.valor2; break;
            case 2: op.result = op.valor1 - op.valor2; break;
            case 3: op.result = op.valor1 * op.valor2; break;
            case 4: op.result = op.valor1 / op.valor2; break;
            default: op.result = 0;
        }

        send(client_sock, &op, sizeof(op), 0);
    }

    close(client_sock);
    close(sockfd);

    return 0;
}