cmake_minimum_required(VERSION 3.26)

set(SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(INCLUDE "${SOURCE}/include")


project(unixIPC LANGUAGES C)

add_library(ipc STATIC)
target_sources(ipc
    PRIVATE
        ${SOURCE}/lib/ipc.c
        ${SOURCE}/lib/ipc_client.c
        ${SOURCE}/lib/ipc_server.c
    PUBLIC
        FILE_SET rss_headers
        TYPE HEADERS
        BASE_DIRS
            src/include
        FILES
            ${INCLUDE}/ipc.h
)

add_executable(unixIPC_client)
target_sources(unixIPC_client
    PRIVATE
        ${SOURCE}/unixIPC_client.c
)
target_link_libraries(unixIPC_client
    PRIVATE
        ipc
)


add_executable(unixIPC_server)
target_sources(unixIPC_server
    PRIVATE
        ${SOURCE}/unixIPC_server.c
)
target_link_libraries(unixIPC_server
    PRIVATE
        ipc
)


