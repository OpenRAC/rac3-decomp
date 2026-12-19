#ifndef STRUCTS_MP_SOCKET_H
#define STRUCTS_MP_SOCKET_H

#include "structs/mp_dme.h"

typedef struct DmeItem DmeItem;

typedef struct {
    u32 flags;
    s32 capacity;
    s32 field08;
} SocketOptions;


/* 0015F838 installs the socket methods. 0015FC18 closes without a result. */
typedef struct {
    u8 pad00[0x14];
    s32 (*connect)(DmeItem **socket, u32 address, s32 port, SocketOptions *options);
    void (*close)(DmeItem *socket);
    s32 (*send)(DmeItem *socket, const void *data, u32 length, u32 *sent);
    s32 (*sendTo)(DmeItem *socket, u32 address, s32 port, const void *data, u32 length, u32 *sent);
    u8 pad24[4];
    s32 (*receive)(DmeItem *socket, void *data, u32 length, u32 *received);
    s32 (*receiveFrom)(DmeItem *socket, u32 *address, s32 *port, void *data,
                       u32 length, u32 *received);
    u8 pad30[8];
    s32 (*getAddress)(u32 *address);
    s32 (*query)(u32 *value);
    s32 (*operation)(void *, s32);
    u8 pad44[8];
    s32 (*reset)(void);
    s32 (*operate)(void *, void *);
} SocketApi;

#endif
