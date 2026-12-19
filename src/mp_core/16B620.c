#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016B620(void *, s32);
/* --- end of declarations from other files --- */

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0016B620);
/* localdecomp:start func_0016B938 */
/* A TransportConnection (structs/mp_dme_item.h) seen from its links: the peers and the session
   share one layout, the socket at 0x18 and the outgoing ring at 0x68 (0016C1B8 frees both rings). */
typedef struct {
    u8 pad00[0x18];
    DmeItem *handle;
    u8 pad1c[0x68 - 0x1C];
    DmeRing outgoing;
} TransportLink_16B938;

typedef struct {
    s32 id;
    s32 mode;
    s32 state;
    u8 pad0c[0x64];
    TransportLink_16B938 *peers[2];
    TransportLink_16B938 *session;
} TransportConnection_16B938;

extern SocketApi *D_001A1B6C;
extern u8 *D_001A2AB4;
extern void *func_0016C630(u32);
extern s32 func_00151B00(DmeRing *, u32 *);
extern s32 func_00151908(u8 *, DmeRing *, u32);
extern s32 func_0016E588(u32 size);
extern s32 func_0016E1E0(void *context, u8 *buffer, u32 remaining, u32 timeout);

/* Closes connection `slot`: in state 8 its session sends what is left in its ring (twice at
   most) and a 3-byte close message; then every peer's socket is closed. */
void func_0016B938(u32 slot) {
    struct {
        u8 type;
        u8 pad[3];
    } message;
    u32 length;
    TransportConnection_16B938 *conn;
    TransportLink_16B938 *link;
    u32 i;

    conn = func_0016C630(slot);
    if (conn == 0)
        return;
    if (conn->state == 1)
        return;
    if (conn->state == 8) {
        link = conn->session;
        if (link != 0) {
            length = 0;
            func_00151B00(&link->outgoing, &length);
            if (length != 0) {
                func_0016E588(length);
                if (func_00151908(D_001A2AB4, &link->outgoing, length) == 0) {
                    func_0016E1E0(link, D_001A2AB4, length, 10000);
                    if (func_00151B00(&link->outgoing, &length) == 0 && length != 0) {
                        func_0016E588(length);
                        if (func_00151908(D_001A2AB4, &link->outgoing, length) == 0)
                            func_0016E1E0(link, D_001A2AB4, length, 10000);
                    }
                }
            }
            conn->state = 9;
            *(u32 *)&message = 0;
            message.type = 1;
            func_0016E1E0(link, (u8 *)&message, 3, 10000);
        }
    }
    conn->state = 10;
    for (i = 0; i < 2; i++) {
        link = conn->peers[i];
        if (link != 0)
            D_001A1B6C->close(link->handle);
    }
    conn->state = 1;
}
/* localdecomp:end func_0016B938 */
