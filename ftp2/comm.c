
#include <stdint.h>
#include <stdio.h>

#include "minisocket.h"
#include "comm.h"


int send_pack(ms_socket_t sock, Pack* pack){

    if(sock == ms_invalid || pack == NULL || pack->buffer == NULL || pack->buffer_size <= 0)
        return -1;

    // Send size
    uint32_t size = htonl(pack->buffer_size);

    int r = ms_send_all(sock, &size,  sizeof(uint32_t));

    if(r != sizeof(uint32_t)){
        fprintf(stderr, "Error to send payload size\n");
        return -2;        
    }

    r = ms_send_all(sock, pack->buffer,  pack->buffer_size);

    if(r != (int)pack->buffer_size){
        fprintf(stderr, "Error to send all payload\n");
        return -3;
    }

    return 0;

}

int recv_pack(ms_socket_t sock, Pack* pack){

    uint32_t net_size;

    int r = ms_recv_all(sock, &net_size, sizeof(uint32_t));
    if (r != sizeof(uint32_t)) {
        fprintf(stderr, "Error to receive size(: %d)\n", r);
        return -1;
    }

    uint32_t size = ntohl(net_size);

    if (size > pack->buffer_size) {
        fprintf(stderr, "Buffer size is not enough\n");
        return -2;
    }

    if (pack->buffer == NULL) {
        fprintf(stderr, "Null buffer\n");
        return -3;
    }

    r = ms_recv_all(sock, pack->buffer, size);
    if (r != (int)size) {
        fprintf(stderr, "Error to receive buffer\n");
        return -4;
    }

    return (int)size;
}

size_t gs_fileSize(FILE* file){

    if(file == NULL)
        return 0;

    long pos = ftell(file);
    if(pos == -1L)
        return 0;

    if(fseek(file, 0, SEEK_END) != 0)
        return 0;

    long tam = ftell(file);
    if(tam == -1L)
        return 0;

    if(fseek(file, pos, SEEK_SET) != 0)
        return 0;

    return (size_t)tam;
}

