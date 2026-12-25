#ifndef __H_IPC__
#define __H_IPC__

#include <linux/un.h>

#define SOCKET_PATH "/tmp/ipc.sock"
#define BUF_SIZE 1024

#define MAX(a, b) ((a) > (b) ? (a) : (b))

struct IpcService {
    int server_fd;
    int client_fd;
    char path[UNIX_PATH_MAX];
};

struct IpcService* Server();
ssize_t ipc_pong(struct IpcService *service);

struct IpcService* Client();
ssize_t ipc_ping(struct IpcService *service);

ssize_t ipc_read(struct IpcService *service, char *buf, int len);
void ipc_write(struct IpcService *service, const char* buf);
int ipc_ack(struct IpcService *service);
int ipc_stop(struct IpcService *service);
void ipc_close(struct IpcService *service);

#endif