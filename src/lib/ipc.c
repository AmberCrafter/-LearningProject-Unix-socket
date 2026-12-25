
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "ipc.h"

int ipc_ack(struct IpcService *service)
{
    const char *reply = "ACK";
    write(service->client_fd, reply, strlen(reply));
    return 0;
}

int ipc_stop(struct IpcService *service)
{
    const char *reply = "Stop";
    write(service->client_fd, reply, strlen(reply));
    return 0;
}

ssize_t ipc_read(struct IpcService *service, char *buf, int len)
{
    char *tmp = NULL;
    
    if (!buf)
    {
        tmp = (char *)malloc(sizeof(char) * len);
        if (!tmp)
        {
            perror("System Error: Not enough memory.");
            return 0;
        }
    }
    else
    {
        tmp = buf;
    }

    ssize_t n = read(service->client_fd, tmp, len - 1);
    if (n > 0)
    {
        tmp[n] = '\0';
        // printf("Received: %s\n", tmp);
    }

    if (!buf)
        free(tmp);
    return n;
}

void ipc_write(struct IpcService *service, const char* buf)
{
    write(service->client_fd, buf, strlen(buf));
}

void ipc_close(struct IpcService *service)
{
    if (!service)
        return;

    if (service->client_fd >= 0)
    {
        close(service->client_fd);
        service->client_fd = -1;
    }
    unlink(service->path);
    
    if (service->server_fd >= 0)
    {
        close(service->server_fd);
        service->server_fd = -1;
    }
    free(service);
}