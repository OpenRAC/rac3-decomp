#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016C710(TransportConnection *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0016C710 */
/* The connection as the hello sender reads it. */
typedef struct {
    u32 id;
    u32 mode;
    u8 pad08[0x10];
    u16 slot;
    u8 pad1a[0x1A];
    u8 *extra;
    u32 extraSize;
    u8 pad3c[0x3C];
    TransportStatus *session;
} HelloConnection_0016C710;

/* DmeHandshakeApi (structs/mp_dme_item.h) with the signer at 0x48 and the key reader at 0x78. */
typedef struct {
    u8 pad00[0x48];
    s32 (*sign)(u32, s32, u8 *, u8 *, u8 *);
    u8 pad4c[0x78 - 0x4C];
    void (*keys)(u8 *, u8 *);
} SignApi_0016C710;

extern SignApi_0016C710 *D_001A1DE0;
extern s32 func_0016C8F8(s32);
extern s32 func_00152150(void *, unsigned long);
extern s32 func_001521C0(void *);
extern void func_0016EA80(u8 *major, u8 *minor, u8 *revision);
extern s32 func_00152418(u8 *dst, u16 value);
extern s32 func_00152478(u8 *dst, u32 value);
extern s32 func_0014BD00(void);
extern s32 func_0016EA30(u32);
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_0016CA28(void *, s32, s32, const void *, u32, s32);

s32 func_0016C710(TransportConnection *connection) {
    HelloConnection_0016C710 *conn = (HelloConnection_0016C710 *)connection;
    u8 key[0x40];
    u8 nonce[0x40];
    u8 version[3];
    u8 signature[0x40];
    u8 *buffer = 0;
    /* FAKEMATCH: register pin: retail keeps extra in $s6 and size in $s5 (gcc swaps them) */
    register u8 *extra __asm__("$22") = conn->extra;
    u32 extraSize = conn->extraSize;
    u32 size;
    u8 *out;
    s32 result = 0;

    if (conn->mode >= 2) {
        return 2;
    }
    size = func_0016C8F8(extraSize);
    if (func_00152150(&buffer, size) != 0) {
        return 8;
    }
    out = buffer;
    func_0016EA80(&version[0], &version[1], &version[2]);
    out[0] = version[0];
    out[1] = version[1];
    out[2] = version[2];
    out += 3;
    func_00152418(out, conn->slot);
    out += 2;
    func_00152478(out, func_0014BD00());
    out += 4;
    if (func_0016EA30(conn->id)) {
        if (D_001A1DE0) {
            D_001A1DE0->keys(key, nonce);
        }
        result = D_001A1DE0->sign(conn->id & 0x7FFFFFFF, 0xFFFF, key, nonce, signature) ? 0x1B : 0;
        func_0011D380(out, signature, 0x40);
    } else {
        func_0011D534(out, 0, 0x40);
    }
    out += 0x40;
    if (extra && extraSize) {
        func_0011D380(out, extra, extraSize);
    }
    if (!result) {
        result = func_0016CA28(conn->session, conn->mode ? 0x15 : 0, 0xFFFF, buffer, size, 1);
    }
    if (buffer) {
        func_001521C0(&buffer);
    }
    return result;
}
/* localdecomp:end func_0016C710 */
