#include <stdio.h>
#include <winsock2.h>
#include <Windows.h>

//-lws2_32

//      |_TEMA_DE_CASA_|: Estudar camada de aplicação !!!!!!!

const char remote_ip[] = "192.168.1.6";

int main() {
    WSADATA wsa;
    SOCKET sock;
    struct sockaddr_in server;
    char buffer[1024];

    if(WSAStartup(MAKEWORD(2,2), &wsa)){
        printf("Fala na inicializacao do WINsock");
        return 1;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_addr.s_addr = inet_addr(remote_ip);
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);

    connect(sock, (struct sockaddr*)&server, sizeof(server));

    printf("Conectado ao servidor!\n");

    while (1) {
        printf("Cliente: ");
        fgets(buffer, sizeof(buffer), stdin);

        send(sock, buffer, strlen(buffer), 0);

        memset(buffer, 0, sizeof(buffer));
        recv(sock, buffer, sizeof(buffer), 0);

        printf("Servidor: %s\n", buffer);

        if( strcmp(buffer, "cls") == 0)
            system("cls");
    }

    closesocket(sock);
    WSACleanup();

    return 0;
}