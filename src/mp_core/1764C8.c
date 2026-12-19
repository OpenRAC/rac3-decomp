#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001764C8 */
/* The connect fields of a PeerState: the state at 0xBC (1 while connecting) and, after the
   host name and port, whether the caller waits for the result (0) or not. */
typedef struct {
    u8 pad00[0x8C];
    void *handle;
    u8 pad90[0x2C];
    s32 state;
    char address[16];
    u32 port;
    s32 async;
} PeerConnect_1764C8;

/* The PeerTransportApi entry at 0x20 (inside its padding). */
typedef struct {
    u8 pad00[0x20];
    s32 (*connect)(void *handle, void *address);
} PeerConnectApi_1764C8;

/* Aligned to 8 (like GameOptions in 19AE60.c): retail clears it with one sd. */
typedef struct {
    u32 address;
    u32 port;
} PeerAddress_1764C8 __attribute__((aligned(8)));

extern PeerConnectApi_1764C8 *D_001A1B78;
extern s32 func_00120884();
extern char *func_00120D28(char *, const char *, u32);
extern u32 func_00151FA8(const char *);
extern void func_0017C480(u32);
/* s32 as in 17C2B8.c: the call then sets $v0, which steers the loop load to $v1. */
extern s32 func_001767C8(void *);

/* Connect `peer` to host:port; unless `async`, poll every 20 ms until the connect settles. */
s32 func_001764C8(PeerConnect_1764C8 *peer, const char *host, u32 port, s32 async) {
    PeerAddress_1764C8 address;

    if (peer == 0 || host == 0 || func_00120884(host) == 0 || port == 0) {
        return -1;
    }
    func_00120D28(peer->address, host, sizeof(peer->address));
    peer->port = port;
    peer->async = async;
    peer->state = 1;
    address = (PeerAddress_1764C8){0, 0};
    address.address = func_00151FA8(host);
    address.port = (u16)port;
    if (D_001A1B78->connect(peer->handle, &address) != 0) {
        return -1;
    }
    while (peer->state == 1 && peer->async == 0) {
        func_0017C480(20);
        func_001767C8(peer);
    }
    return 0;
}
/* localdecomp:end func_001764C8 */
