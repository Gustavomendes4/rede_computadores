#ifndef COMM_H_INCLUDED
#define COMM_H_INCLUDED

#include <stdint.h>

#include "minisocket.h"

#define MAX_PAYLOAD_SIZE 1000

typedef struct{

    uint32_t buffer_size;

    uint8_t* buffer;

}Pack;


int send_pack(ms_socket_t sock, Pack* pack);

int recv_pack(ms_socket_t sock, Pack* pack);

size_t gs_fileSize(FILE* file);




#endif