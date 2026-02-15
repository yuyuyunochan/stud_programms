#include <stdio.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#pragma comment(lib, "ws2_32.lib")

#define BUFFER_SIZE 1024

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Usage: %s <server_ip> <port>\n", argv[0]);
        return -1;
    }

    WSADATA wsaData;
    SOCKET sock;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        printf("WSAStartup failed.\n");
        return -1;
    }

    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) == INVALID_SOCKET)
    {
        printf("Socket creation error.\n");
        WSACleanup();
        return -1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(atoi(argv[2]));
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);

    for (int i = 1; i <= 10; i++)
    {
        sprintf_s(buffer, BUFFER_SIZE, "%d", i);
        sendto(sock, buffer, strlen(buffer), 0,
               (struct sockaddr *)&serv_addr, sizeof(serv_addr));

        Sleep(i * 1000);

        int n = recvfrom(sock, buffer, BUFFER_SIZE - 1, 0, NULL, NULL);
        if (n > 0)
        {
            buffer[n] = '\0';
            printf("Server replied: %s\n", buffer);
        }
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}