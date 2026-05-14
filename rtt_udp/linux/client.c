#include <stdio.h>
#include <stdlib.h>

#include <unistd.h>
#include <string.h>

#include <time.h>

#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

const char remote_ip[] = "127.0.0.1";
const int remote_port = 8080;

double get_time() {

    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);

    return ts.tv_sec + (ts.tv_nsec / 1000000000.0);
}

int main() {

    int sock;

    struct sockaddr_in server;

    char buffer[1024] = "Mensagem via UDP";

    // Cria socket UDP
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if(sock < 0) {
        printf("Erro ao criar socket\n");
        return 1;
    }

    // Configura servidor
    server.sin_family = AF_INET;
    server.sin_port = htons(remote_port);

    inet_pton(AF_INET, remote_ip, &server.sin_addr);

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

    if(enviado < 0) {
        printf("Erro ao enviar dados\n");

        close(sock);

        return 1;
    }

    printf("Mensagem enviada!\n");

    // Recebe resposta
    socklen_t server_len = sizeof(server);

    int recebido = recvfrom(
        sock,
        buffer,
        sizeof(buffer) - 1,
        0,
        (struct sockaddr*)&server,
        &server_len
    );

    double end = get_time();

    if(recebido < 0) {

        printf("Erro ao receber dados\n");

    } else {

        buffer[recebido] = '\0';

        printf(
            "Resposta recebida: %s | tempo(RTT): %.6fs\n",
            buffer,
            end - start
        );
    }

    close(sock);

    return 0;
}