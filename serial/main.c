#include <windows.h>
#include <stdio.h>

int main() {
    HANDLE hSerial;
    DCB dcbSerialParams = {0};
    COMMTIMEOUTS timeouts = {0};
    DWORD bytesWritten, bytesRead;
    char readBuffer[256] = {0};

    // Abrir porta COM (ex: COM3)
    hSerial = CreateFile("COM6",
                         GENERIC_READ | GENERIC_WRITE,
                         0,
                         NULL,
                         OPEN_EXISTING,
                         0,
                         NULL);

    if (hSerial == INVALID_HANDLE_VALUE) {
        printf("Erro ao abrir a porta COM\n");
        return 1;
    }

    // Configurar parâmetros da serial
    dcbSerialParams.DCBlength = sizeof(dcbSerialParams);

    if (!GetCommState(hSerial, &dcbSerialParams)) {
        printf("Erro ao obter estado da serial\n");
        return 1;
    }

    dcbSerialParams.BaudRate = CBR_9600;  // Baud rate
    dcbSerialParams.ByteSize = 8;         // 8 bits
    dcbSerialParams.StopBits = ONESTOPBIT;
    dcbSerialParams.Parity   = NOPARITY;

    if (!SetCommState(hSerial, &dcbSerialParams)) {
        printf("Erro ao configurar a serial\n");
        return 1;
    }

    // Configurar timeouts
    timeouts.ReadIntervalTimeout = 50;
    timeouts.ReadTotalTimeoutConstant = 50;
    timeouts.ReadTotalTimeoutMultiplier = 10;
    timeouts.WriteTotalTimeoutConstant = 50;
    timeouts.WriteTotalTimeoutMultiplier = 10;

    SetCommTimeouts(hSerial, &timeouts);

    // --- Escrita ---
    char *msg1 = "set 3\n";
    char *msg2 = "commit\n";
    

    if (!WriteFile(hSerial, msg1, strlen(msg1), &bytesWritten, NULL)) {
        printf("Erro na escrita\n");
    } else {
        printf("Enviado: %s\n", msg1);
    }

    if (!WriteFile(hSerial, msg2, strlen(msg2), &bytesWritten, NULL)) {
        printf("Erro na escrita\n");
    } else {
        printf("Enviado: %s\n", msg2);
    }

    // --- Leitura ---
    if (ReadFile(hSerial, readBuffer, sizeof(readBuffer)-1, &bytesRead, NULL)) {
        if (bytesRead > 0) {
            readBuffer[bytesRead] = '\0';
            printf("Recebido: %s\n", readBuffer);
        } else {
            printf("Nenhum dado recebido\n");
        }
    } else {
        printf("Erro na leitura\n");
    }

    CloseHandle(hSerial);
    return 0;
}