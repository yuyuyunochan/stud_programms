#include <stdio.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#pragma comment(lib, "ws2_32.lib")

#define BUFFER_SIZE 1024

int main()
{
    WSADATA wsaData;
    SOCKET server_fd;
    struct sockaddr_in serv_addr, cli_addr;
    int addrlen = sizeof(cli_addr);
    char buffer[BUFFER_SIZE];
    int new_port;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        printf("WSAStartup failed.\n");
        return -1;
    }

    if ((server_fd = socket(AF_INET, SOCK_DGRAM, 0)) == INVALID_SOCKET)
    {
        printf("Socket creation error.\n");
        WSACleanup();
        return -1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(0);

    if (bind(server_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == SOCKET_ERROR)
    {
        printf("Bind failed.\n");
        closesocket(server_fd);
        WSACleanup();
        return -1;
    }

    int len = sizeof(serv_addr);
    if (getsockname(server_fd, (struct sockaddr *)&serv_addr, &len) == SOCKET_ERROR)
    {
        printf("getsockname failed.\n");
        closesocket(server_fd);
        WSACleanup();
        return -1;
    }
    new_port = ntohs(serv_addr.sin_port);
    printf("Server listening on port: %d\n", new_port);

    while (1)
    {
        int n = recvfrom(server_fd, buffer, BUFFER_SIZE - 1, 0,
                         (struct sockaddr *)&cli_addr, &addrlen);
        if (n > 0)
        {
            buffer[n] = '\0';
            printf("Received from %s:%d -> %s\n",
                   inet_ntoa(cli_addr.sin_addr),
                   ntohs(cli_addr.sin_port),
                   buffer);

            int num = atoi(buffer);
            sprintf_s(buffer, BUFFER_SIZE, "%d", num + 1);

            sendto(server_fd, buffer, strlen(buffer), 0,
                   (struct sockaddr *)&cli_addr, addrlen);
        }
    }

    closesocket(server_fd);
    WSACleanup();
    return 0;
}