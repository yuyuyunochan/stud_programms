#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    int sock, N;
    struct sockaddr_in servAddr;
    char buf[64];

    if (argc != 4) {
        fprintf(stderr, "Использование: %s <IP> <порт> <N>\n", argv[0]);
        exit(1);
    }

    N = atoi(argv[3]);
    if (N <= 0) {
        fprintf(stderr, "N должно быть положительным числом\n");
        exit(1);
    }

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    memset(&servAddr, 0, sizeof(servAddr));
    servAddr.sin_family = AF_INET;
    servAddr.sin_port = htons(atoi(argv[2]));

    if (inet_pton(AF_INET, argv[1], &servAddr.sin_addr) <= 0) {
        fprintf(stderr, "Неверный IP-адрес: %s\n", argv[1]);
        exit(1);
    }

    if (connect(sock, (struct sockaddr *)&servAddr, sizeof(servAddr)) < 0) {
        perror("connect");
        exit(1);
    }

    printf("CLIENT: соединение установлено, N = %d\n", N);

    for (;;) {
        int len = snprintf(buf, sizeof(buf), "%d", N);

        if (send(sock, buf, len, 0) < 0) {
            perror("send");
            break;
        }

        printf("CLIENT: отправлено: %s\n", buf);
        sleep(N);
    }

    close(sock);
    return 0;
}