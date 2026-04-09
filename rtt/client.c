#include <stdio.h>
#include <winsock2.h>
#include <Windows.h>

//-lws2_32

//      |_TEMA_DE_CASA_|: Estudar camada de aplicação !!!!!!!

const char remote_ip[] = "10.34.57.126";
const int remote_port = 8080;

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
    server.sin_port = htons(remote_port);

    if(connect(sock, (struct sockaddr*)&server, sizeof(server)) != 0){
        printf("erro ao conectar");
        return -1;
    }

    printf("Conectado ao servidor!\n");

    int tam = recv(sock, buffer, sizeof(buffer), 0);
    
    buffer[tam] = '\0';

    send(sock, buffer, strlen(buffer), 0);
    printf(".\n");
    
    // memset(buffer, 0, sizeof(buffer));
    
    
    closesocket(sock);
    WSACleanup();
    
    return 0;
}
//mpi - ferramente de programação