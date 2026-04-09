#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <netdb.h>
#include <iostream>
#include <unistd.h>

using namespace std;

const char* SPATH = "/tmp/usocket";

struct operacao {
    int valor1 ;
    int valor2;
    int oper ;
    int result ;
};

struct operacao op;

int main(){
    int sock, length;
    struct sockaddr_un server;
    int rval, i, s0, s1;
    char c ;

    /* Create socket. */
    sock = socket(AF_UNIX, SOCK_STREAM, 0);
    
    if (sock < 0) {
        perror("opening stream socket");
        exit(1);
    }

    /* adresse */
    unlink (SPATH) ;
    bzero(&server, sizeof(server)) ;
    
    server.sun_family = AF_UNIX ;
    strcpy(server.sun_path, SPATH) ;
    
    length = strlen(server.sun_path) + sizeof(server.sun_family);

    if(bind(sock, (struct sockaddr *)&server, length) < 0){
        perror("binding stream socket");
        exit(1);
    }

    /*Aguarda conexoes do cliente */
    listen(sock,5);

    s0 = accept(sock,(struct sockaddr *)0,(socklen_t *)0) ;
    s1 = accept(sock,(struct sockaddr *)0,(socklen_t *)0) ;

    while (1){

        rval = recv(s0, &op, sizeof(struct operacao), 0);

        switch(op.oper){
            case 1: op.result = op.valor1 + op.valor2 ;
            cout << op.valor1 << "+" << op.valor2 << "=" << op.result << endl;
            break;

            case 2: op.result = op.valor1 - op.valor2 ;
            cout << op.valor1 << "-" << op.valor2 << "=" << op.result << endl;
            break;

            case 3: op.result = op.valor1 * op.valor2 ;
            cout << op.valor1 << "*" << op.valor2 << "=" << op.result << endl;
            break;

            case 4: op.result = op.valor1 / op.valor2 ;
            cout << op.valor1 << "-" << op.valor2 << "/" << op.result << endl;
            break ;
        }
        
        rval = send(s1, &op, sizeof(struct operacao), 0) ;
    }

    close (s0); //close(sock);
    close (s1);
}