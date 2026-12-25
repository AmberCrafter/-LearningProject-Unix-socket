#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>

// #include <sys/un.h>
#include <sys/socket.h>
#include <sys/select.h>

#include "ipc.h"

static volatile sig_atomic_t f_running = 1;
static void handle_exit_signal(int sig)
{
    (void)sig;
    f_running = 0;
    printf("Shutdown the server...\n");
}

int main()
{
    int res = 0;
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handle_exit_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    res = 0;
    res |= sigaction(SIGINT, &sa, NULL);
    res |= sigaction(SIGTERM, &sa, NULL);
    if (res > 0)
    {
        perror("System Error: signal not handle");
        exit(-1);
    }

    res = 0;
    ssize_t n;
    struct IpcService *server = NULL;
    char buf[BUF_SIZE] = {0};

    int maxfd = 0;
    fd_set readfds;
    struct timeval timeout;
    int n_ready = 0;

    server = Server(SOCKET_PATH);
    if (!server)
    {
        perror("System Error.");
        exit(-1);
    }

    while (f_running)
    {
        FD_ZERO(&readfds);
        FD_SET(server->client_fd, &readfds);
        maxfd = MAX(maxfd, server->client_fd);
        timeout.tv_sec = 5;
        timeout.tv_usec = 0;

        n_ready = select(maxfd + 1, &readfds, NULL, NULL, &timeout);
        if (n_ready < 0)
        {
            if (errno == EINTR)
            {
                // interrupt
                continue;
            }
            fprintf(stderr, "System Error: %s\n", strerror(errno));
            fflush(NULL);
            continue;
        }
        else if (n_ready == 0)
        {
            // printf("Timeout: no data receive within 5 sec.\n");
            // fflush(NULL);
            continue;
        }

        if (!FD_ISSET(server->client_fd, &readfds)) continue;

        memset(buf, 0, sizeof(buf));
        n = ipc_read(server, buf, sizeof(buf));
        if (n <= 0) continue;

        printf("Receive: %s\n", buf);

        if (!strncmp(buf, "Ping", strlen("Ping")))
        {
            ipc_pong(server);
        }
        else
        {
            ipc_ack(server);
        }
        fflush(NULL);
    }

    ipc_stop(server);
    printf("Server END\n");
    ipc_close(server);

    return res;
}