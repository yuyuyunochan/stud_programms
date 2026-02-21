#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <signal.h>
#include <sys/wait.h>
#include <errno.h>

#define BUFLEN 256
#define BACKLOG 5

void sigchld_handler(int sig)
{
    (void)sig;
    while (waitpid(-1, NULL, WNOHANG) > 0)
        ;
}

void handle_client(int sockClient)
{
    char buf[BUFLEN];
    int n;

    printf("SERVER [pid %d]: обслуживаю клиента\n", getpid());

    while ((n = recv(sockClient, buf, BUFLEN - 1, 0)) > 0) {
        buf[n] = '\0';
        printf("SERVER [pid %d]: получено %d байт: %s\n", getpid(), n, buf);
    }

    if (n == 0)
        printf("SERVER [pid %d]: клиент отключился\n", getpid());
    else
        perror("recv");
}

int main(void)
{
    int sockMain, sockClient;
    struct sockaddr_in servAddr, clientAddr;
    socklen_t length;
    pid_t child;

    if ((sockMain = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    memset(&servAddr, 0, sizeof(servAddr));
    servAddr.sin_family = AF_INET;
    servAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servAddr.sin_port = 0;

    if (bind(sockMain, (struct sockaddr *)&servAddr, sizeof(servAddr)) < 0) {
        perror("bind");
        exit(1);
    }

    length = sizeof(servAddr);
    if (getsockname(sockMain, (struct sockaddr *)&servAddr, &length) < 0) {
        perror("getsockname");
        exit(1);
    }
    printf("SERVER: запущен, порт = %d\n", ntohs(servAddr.sin_port));

    if (listen(sockMain, BACKLOG) < 0) {
        perror("listen");
        exit(1);
    }

    signal(SIGCHLD, sigchld_handler);

    for (;;) {
        length = sizeof(clientAddr);
        sockClient = accept(sockMain, (struct sockaddr *)&clientAddr, &length);

        if (sockClient < 0) {
            if (errno == EINTR)
                continue;
            perror("accept");
            exit(1);
        }

        printf("SERVER: новое соединение, sockClient = %d\n", sockClient);

        child = fork();

        if (child < 0) {
            perror("fork");
            close(sockClient);
            continue;
        }

        if (child == 0) {
            close(sockMain);
            handle_client(sockClient);
            close(sockClient);
            exit(0);
        }

        close(sockClient);
    }

    close(sockMain);
    return 0;
}