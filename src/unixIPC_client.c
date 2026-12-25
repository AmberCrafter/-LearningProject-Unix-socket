#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>

#include <sys/socket.h>
// #include <sys/un.h>
#include <sys/select.h>
#include <sys/wait.h>

#include "ipc.h"

static volatile sig_atomic_t f_running = 1;
static void handle_exit_signal(int sig)
{
    (void)sig;
    f_running = 0;
    printf("Shutdown the client...\n");
}

int thread_cli(struct IpcService *client)
{
    int maxfd = 0;
    fd_set readfds;
    struct timeval timeout;
    int n_ready = 0;
    volatile int f_promt = 1;

    char buf[BUF_SIZE] = {0};

    while (f_running)
    {
        FD_ZERO(&readfds);
        FD_SET(STDIN_FILENO, &readfds);
        FD_SET(client->client_fd, &readfds);
        maxfd = MAX(maxfd, STDIN_FILENO);
        maxfd = MAX(maxfd, client->client_fd);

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
            // printf("Timeout: no data receive within 5 sec.");
            // fflush(NULL);
            continue;
        }

        if (FD_ISSET(client->client_fd, &readfds))
        {
            memset(buf, 0, sizeof(buf));
            ipc_read(client, buf, BUF_SIZE);
            printf("Receive: %s\n", buf);
            fflush(NULL);
    
            if (!strcmp(buf, "Stop"))
            {
                f_running = 0;
            }
        }

        if (f_promt)
        {
            printf("Input your message: ");
            fflush(NULL);
            f_promt = 0;
        }

        if (FD_ISSET(STDIN_FILENO, &readfds))
        {
            memset(buf, 0, sizeof(buf));
            if (fgets(buf, sizeof(buf), stdin) != NULL)
            {
                ipc_write(client, buf);
                usleep(100);
            }
            f_promt = 1;
        }
    }

    return 0;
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
    struct IpcService *client = NULL;
    pid_t pid, wpid;
    int status = 0;
    char buf[256] = {0};

    client = Client(SOCKET_PATH);
    if (!client)
    {
        perror("System Error.");
        exit(-1);
    }

    pid = fork();
    if (pid < 0)
    {
        perror("System Error: Fork failure.");
        ipc_close(client);
        exit(-1);
    }
    else if (pid == 0)
    {
        // child process
        thread_cli(client);
        _exit(0);
    }

    ipc_ping(client);

    wpid = waitpid(pid, &status, 0);
    if (wpid > 0)
    {
        if (WIFEXITED(status))
        {
            printf("Read process exited with code %d\n", WEXITSTATUS(status));
        }
        else if (WIFSIGNALED(status))
        {
            printf("Read process kill by signal %d\n", WTERMSIG(status));
        }
    }

    printf("Client END\n");
    fflush(NULL);
    ipc_close(client);
    return res;
}
