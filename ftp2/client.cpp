
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "minisocket.h"
#include "comm.h"

const int port = 8000;
const char* ip = "127.0.0.1";

const char* remote_path = "test1.txt";
const char* local_path = "./local/test1_local.txt";


int open_safe(FILE** file, const char* path, const char* mode) {
    
    FILE* f = fopen(path, mode);
    if (!f) {
        return -1;
    }

    *file = f;
    return 0;
}

int create_socket(ms_socket_t* sock, const char* ip, int port){

    if(ms_init() != 0) {
        fprintf(stderr, "Could not initialize socket library\n");
        return -10;
    }

    if( (*sock = ms_socket_create()) == ms_invalid){
        fprintf(stderr, "Could not create socket.\n");
        return -5;
    }

    if( (ms_connect(*sock, ip, port)) < 0) {
        fprintf(stderr, "Connection failed.\n");
        return -6;
    }

    return 0;
}

int main(int argc, char* argv[]){
    
    /// ========= Validação de arquivos e abertura    ========= ///
    FILE *dst;

    if( open_safe(&dst, local_path, "wb") != 0 ){
        fprintf(stderr, "Could not open destination file %s\n", local_path);
        return -5;
    }

    /// ========= Criação e conexão no socket    ========= ///
    ms_socket_t sock;

    if(create_socket(&sock, ip, port) != 0) {
        fprintf(stderr, "Socket creation or connection failed.\n");
        fclose(dst);
        return -10;
    }

    /// ========= | Envia soliciatação de arquivo |   ========= ///
    int ret;

    uint8_t buffer[5000];

    Pack pack;
    pack.buffer = buffer;
    
    // strcpy((char*)buffer, "test1.txt");
    snprintf((char*)buffer, sizeof(buffer), remote_path);
    pack.buffer_size = (uint32_t)strlen((char*)buffer);


    ret = send_pack(sock, &pack);

    if(ret < 0){
        fprintf(stderr, "Error to send path(%d)\n", ret);
        return -4;
    }


/// ========= | Recebe tamanho do arquivo |   ========= ///
    uint32_t size;

    ret = ms_recv_all(sock, &size, sizeof(size));

    if(ret != sizeof(size)){
        fprintf(stderr, "Error recv response(%d)\n", ret);
        return -4;
    }

    printf(": total size: %d\n", (int)size);

    if(size == 0){
        fprintf(stderr, "Server dont found the file '%s'\n", buffer);
        return -4;
    }


    uint32_t received = 0;

    while (received < size) {

        uint32_t chunk = size - received;
        if (chunk > sizeof(buffer))
            chunk = sizeof(buffer);

        int r = ms_recv_all(sock, buffer, chunk);

        if (r <= 0) {
            fprintf(stderr, "Error receiving file data\n");
            return -5;
        }

        size_t w = fwrite(buffer, 1, r, dst);
        if (w != (size_t)r) {
            fprintf(stderr, "Disk write error\n");
            return -6;
        }

        received += r;
    }


    // buffer[ret+1] = '\0';
    // printf(": %s\n", buffer);

    //  FINISH PROGRAM

    fclose(dst);
    ms_close(sock);
    ms_cleanup();

    printf("Copy completed successfully!\n");
    return 0;
}
