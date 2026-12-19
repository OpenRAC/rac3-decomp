#include "structs/mp_dme_transport.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0016C468(s32);
/* --- end of declarations from other files --- */

/* The buffer pointer at 0x34 of a TransportConnection (inside its padding). */
typedef struct {
    u8 pad00[0x34];
    void *buffer;
} TransportConnectionBuffer;

extern ClientApi *D_001A1DE0;
extern void **D_001A2AB0;
extern s32 func_001521C0(void *);
extern void func_0016B938(u32);
extern void func_0016C1B8(void *);
extern s32 func_0016C5D8(u32);
extern void *func_0016C630(u32);
extern s32 func_0016C6A0(s32);

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0016C1F8);
/* localdecomp:start func_0016C468 */
void func_0016C468(s32 id)
{
    TransportConnection *conn;
    u32 i;

    conn = func_0016C630(id);
    if (conn == 0) {
        return;
    }
    if (func_0016C5D8(id)) {
        func_0016B938(id);
    }
    for (i = 0; i < 2; i++) {
        func_0016C1B8(conn->peers[i]);
    }
    func_001521C0(&((TransportConnectionBuffer *)conn)->buffer);
    func_001521C0(&D_001A2AB0[id]);
    if (D_001A1DE0 != 0) {
        D_001A1DE0->stopFirst(id & 0x7FFFFFFF);
    }
}
/* localdecomp:end func_0016C468 */
/* localdecomp:start func_0016C530 */
s32 func_0016C530(TransportConnection *conn)
{
    u32 i;
    TransportPeer *peer;

    if (conn == 0) {
        return 0;
    }
    if ((u32)conn->state < 2) {
        return 0;
    }
    if (!func_0016C6A0((s32)conn->session)) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        peer = conn->peers[i];
        if (peer != 0) {
            if (conn->id != peer->id) {
                return 0;
            }
            if (!func_0016C6A0((s32)peer)) {
                return 0;
            }
        }
    }
    return 1;
}
/* localdecomp:end func_0016C530 */
