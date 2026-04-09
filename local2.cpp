#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <netdb.h>
#include <string.h>
#include <iostream>
#include <unistd.h>

using namespace std;

#define SPATH "/tmp/usocket"

struct operacao {
    int valor1 ;
    int valor2;
    int oper ;
    int result ;
};

struct operacao op ;

int main(){
    int s0, s1, f, length;
    struct sockaddr_un server;
    int rval, i;
    char c ;
    s0=socket(AF_UNIX, SOCK_STREAM, 0);

    if (s0<0){
        perror("opening stream socket");
        exit(1);
    }

    s1 = socket(AF_UNIX, SOCK_STREAM, 0);

    if(s1<0){
        perror("opening stream socket");
        exit(1);
    }

    //conexao com o server
    bzero(&server, sizeof(server)) ;
    server.sun_family = AF_UNIX ;
    strcpy(server.sun_path, SPATH) ;
    length = strlen(server.sun_path) + sizeof (server.sun_family) ;

    connect(s0, (struct sockaddr *)&server, length );

    if(connect(s1, (struct sockaddr *)&server, length) < 0){
        perror("connectando stream socket");
        exit(1);
    }

    while (1){
        cout << "Digite o Primeiro Valor "<< endl;
        cin >> op.valor1;
        cout << "Digite o Segundo Valor "<< endl ;
        cin >> op.valor2;
        cout << "Digite 1 para somar "<< endl;
        cout << "Digite 2 para subtrair "<< endl;
        cout << "Digite 3 para multiplicar "<< endl;
        cout << "Digite 4 para dividir "<< endl;
        cin >> op.oper;
        cout << "Solicitando servico ao servidor " << endl;
        rval = send(s0, &op, sizeof(struct operacao), 0) ;
        rval = recv(s1, &op, sizeof(struct operacao), 0) ;
        cout << "Recebido resultado do servidor " << endl;

        switch(op.oper) {
            case 1: cout << op.valor1 << "+" << op.valor2 << " = " << op.result << endl;
            break;

            case 2: cout << op.valor1 << " - " << op.valor2 << " = " << op.result << endl;
            break;

            case 3: cout << op.valor1 << " * " << op.valor2 << " = " << op.result << endl;
            break;

            case 4: cout << op.valor1 << " / " << op.valor2 << " = " << op.result << endl;
            break;
        }
    }

    close(s0);
    close(s1);
}