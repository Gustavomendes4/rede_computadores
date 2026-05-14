
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "minisocket.h"
#include "comm.h"

const int port = 8000;
const char* ip = "127.0.0.1";

const char* base_path = "./base/";

int main(){

    ms_init();

    ms_socket_t sock = ms_socket_create();

    if(sock == ms_invalid){
        fprintf(stderr, "Erro to create socket");
        return -1;
    }

    if(ms_initServer( sock, port, 5) ){
        fprintf(stderr, "Error to create server on socket.");
        return -2;
    }

    printf("Server initialized.\nWaiting connection...\n");

    ms_socket_t s1 = ms_accept(sock, NULL, NULL);

    if(s1 == ms_invalid){
        fprintf(stderr, "Accept failed.\n");
        return -3;
    }

    printf("Cliente conectado.\n");


    // recive
    uint8_t buffer[1000];
    Pack pack;

    pack.buffer = buffer;
    pack.buffer_size = 1000;

    
    int ret = recv_pack(s1, &pack);

    if(ret <= 0){
        fprintf(stderr, "Error recv(%d)\n", ret);
        return -4;
    }

    buffer[ret+1] = '\0';
    printf(": %s\n", buffer);


    // Open the file

    char path[250];

    // strcpy(path, base_path);
    // strcat(path, (const char*)buffer);
    snprintf(path, sizeof(path), "%s%s", base_path, (char*)buffer);

    printf(": %s", path);

    
    FILE* f = fopen( path, "rb");

    if (!f) {
        fprintf(stderr, "File not found\n");
        uint32_t zero = 0;
        ms_send_all(s1, &zero, sizeof(zero));
        ms_close(s1);
        return -4;
    }

    uint32_t tam = (uint32_t)gs_fileSize(f);

/// Envia tamanho

    ret = ms_send_all(s1, &tam, sizeof(tam));

    if(ret != sizeof(tam)){
        fprintf(stderr, "Erro to send file size\n");
        return -7;
    }
    
    /// Envia arquivo
    uint32_t sent = 0;

    while (sent < tam) {

        size_t chunk = sizeof(buffer);
        
        if (tam - sent < chunk)
            chunk = tam - sent;

        size_t r = fread(buffer, 1, chunk, f);

        if (r <= 0) {
            fprintf(stderr, "Error reading file\n");
            fclose(f);
            ms_close(s1);
            return -8;
        }

        int w = ms_send_all(s1, buffer, r);

        if (w != (int)r) {
            fprintf(stderr, "Error sending file data\n");
            fclose(f);
            ms_close(s1);
            return -9;
        }

        sent += r;
    }

    fclose(f);
    ms_close(s1);
    ms_close(sock);
    ms_cleanup();

}
