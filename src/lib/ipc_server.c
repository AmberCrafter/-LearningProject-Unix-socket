#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// #include <sys/un.h>
#include <sys/socket.h>

#include "ipc.h"

struct IpcService * Server(const char *path)
{
    struct IpcService *ipc_server = NULL;
    int server_fd, client_fd;
    struct sockaddr_un addr;

    server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("System Error: Invalid socket.\n");
        goto error_socket;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, path, strlen(path));

    unlink(path);

    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0)
    {
        perror("System Error: bind failure.\n");
        goto error_bind;
    }

    if (listen(server_fd, 5) < 0)
    {
        perror("System Error: Listening failure.\n");
        goto error_listen;
    }

    printf("Server listening on %s ...\n", path);

    client_fd = accept(server_fd, NULL, NULL);
    if (client_fd < 0)
    {
        perror("System Error: Accept failure.\n");
        goto error_listen;
    }

    ipc_server = (struct IpcService *)malloc(sizeof(struct IpcService));
    if (!ipc_server)
    {
        perror("System Error: Not enough memory.\n");
        goto error_listen;
    }
    memset(ipc_server, 0, sizeof(struct IpcService));
    ipc_server->server_fd = server_fd;
    ipc_server->client_fd = client_fd;
    strncpy(ipc_server->path, addr.sun_path, strlen(addr.sun_path));

    return ipc_server;


exit_normal:
    close(client_fd);
error_listen:
    unlink(path);
error_bind:
    close(server_fd);
error_socket:
    return ipc_server;
}

ssize_t ipc_pong(struct IpcService *service)
{
    const char *msg = "Pong.";
    write(service->client_fd, msg, strlen(msg));
    return 0;
}

