#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00127570 */
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } R_120060;
typedef struct {
    s32 fd;
    volatile s32 count;
    volatile u32 len;
    volatile s32 xC;
    u8 *ptr;
    u8 *buf;
    R_120060 *ring;
} S_1200E0;

extern char D_001B4068[];
extern char D_001B4090[];
extern char D_001B40A8[];
extern char D_001B40C0[];
extern void func_001274F0_00127570();
extern void func_00128C70(const char *, ...);

void func_00127570(s32 type, s32 n, S_1200E0 *s) {
    s32 r;
    u32 t;
    u16 *hdr;

    switch (type) {
    case 1:
    case 2:
        if (n != 0) {
            if (s->len + n > 0x140) {
                func_00128C70(D_001B4068);
            }
            t = s->len;
            n = func_00127420(s->fd, (s32)(s->buf + t), n & 0xFFFF);
            if (n < 0) {
                func_00128C70(D_001B4090);
            }
            s->len += n;
        } else {
            hdr = (u16 *)s->buf;
            for (n = 0xC; n < hdr[0]; n++) {
                *s->ring->wr = s->buf[n];
                func_001274F0_00127570(s->ring);
            }
            s->len = 0;
        }
        break;
    case 3:
        r = func_00127458(s->fd, (s32)s->ptr, s->count & 0xFFFF);
        if (r < 0) {
            func_00128C70(D_001B40A8, r);
            goto end;
        }
        s->ptr += r;
        s->count -= r;
        break;
    case 4:
        if (s->count != 0) {
            func_00128C70(D_001B40C0, s->count);
        }
    end:
        s->xC = 0;
        break;
    }
}
/* localdecomp:end func_00127570 */

/* localdecomp:start func_00127708 */
typedef struct {
    s32 sock;
    volatile s32 len;
    s32 pad8;
    volatile s32 busy;
    s8 *pkt;
} St_120278;

extern volatile St_120278 D_001C3450;
extern u8 D_001C3480[];
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 func_001273C0(s32, s8);
extern s32 func_001273F0(s32);

s32 func_00127708(s8 *buf, s32 len)
{
    s32 count = 0;
    s32 i = 0;
    s32 r;
    s8 *pkt;
    s8 *dst;

    if (D_001C3450.busy != 0) {
        return -1;
    }
    r = func_0012CD60();
    pkt = (s8 *)((u32)D_001C3480 | 0x20000000);
    D_001C3450.busy = 1;
    D_001C3450.pkt = pkt;
    dst = pkt + 0xC;
    while (--len != -1) {
        if (*buf == '\n') {
            *dst++ = '\r';
            if (++i >= 0x100) {
                break;
            }
        }
        *dst++ = *buf++;
        count++;
        if (++i >= 0x100) {
            break;
        }
    }
    D_001C3450.len = i + 0xC;
    *(u16 *)pkt = D_001C3450.len;
    if (func_001273C0(D_001C3450.sock, pkt[7]) < 0) {
        D_001C3450.busy = 0;
        if (r != 0) {
            func_0012CDB0();
        }
        return -1;
    }
    while (D_001C3450.busy != 0) {
        ((void (*)(s32))func_001273F0)(D_001C3450.sock);
    }
    if (r != 0) {
        func_0012CDB0();
    }
    return count;
}
/* localdecomp:end func_00127708 */

/* localdecomp:start func_00127880 */
typedef struct {
    int f0;
    volatile int f4;
    u8 *f8;
} Ring_1203F0;
typedef struct {
    u8 pad0[0x18];
    Ring_1203F0 *f18;
} Sio_1203F0;
extern Sio_1203F0 D_001C3450_00127880;
extern void func_00127530();

int func_00127880(char *buf, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        while (D_001C3450_00127880.f18->f4 == 0) {
        }
        buf[i] = *D_001C3450_00127880.f18->f8;
        func_00127530(D_001C3450_00127880.f18);
        if (buf[i] == '\n' || buf[i] == '\r') {
            return i + 1;
        }
    }
    return i;
}
/* localdecomp:end func_00127880 */
