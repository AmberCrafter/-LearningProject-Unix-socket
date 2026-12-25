#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <sys/socket.h>
// #include <sys/un.h>

#include "ipc.h"

struct IpcService * Client(const char *path)
{
    struct IpcService *service = NULL;
    int client_fd;
    struct sockaddr_un addr;
    char buf[BUF_SIZE];

    client_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (client_fd < 0)
    {
        perror("System Error: Invalid socket.\n");
        goto error_socket;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, path, strlen(path));

    if (connect(client_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("System Error: Connection failure.\n");
        goto error_connect;
    }

    service = (struct IpcService *)malloc(sizeof(struct IpcService));
    if (!service)
    {
        perror("System Error: Non enough memory");
        goto error_connect;
    }
    memset(service, 0, sizeof(struct IpcService));
    service->client_fd = client_fd;
    strncpy(service->path, addr.sun_path, strlen(addr.sun_path));

    return service;

exit_noraml:
error_connect:
    close(client_fd);
error_socket:
    return service;
}

ssize_t ipc_ping(struct IpcService *service)
{
    const char *msg = "Ping...";
    write(service->client_fd, msg, strlen(msg));
    return 0;
}
