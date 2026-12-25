# Learning project

Topic: build a IPC base on unix socket.

Requirements:
 - ping-pong
 - server side echo and ACK
 - client side CLI

## How to build the project

```bash
cmake -B build
cmake --build build
```

## How to use

```bash
# Server side
./build/unixIPC_server

# Client side
./build/unixIPC_client
<type something and play>
```