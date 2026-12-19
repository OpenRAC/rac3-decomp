#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00293170 */
typedef struct { u16 pad; u16 flags; } Q_293170;
typedef struct { u8 pad[0x10]; u8 *base; s16 h14; s16 h16; s16 h18; s16 h1A; s16 h1C; s16 h1E; } E_3C8ED0;
typedef struct { s16 n; u16 flags; u8 pad[0xC]; E_3C8ED0 items[1]; } S_3C8ED0;
extern u32 *D_002446A8_00293170;
extern s32 D_00242660;
extern u8 D_001A4370[];
extern u8 D_001A4300[];
extern void func_00293A38(E_3C8ED0 *, s32, u8 *);
extern void func_002934B0(void);
extern s32 func_00293558(u8 *, u8 *, s32);
extern s32 func_00293750(s32, u8 *, u8 *, u8 *, s32);
/* from rac3-uya-decomp's func_003CE690 */
void func_00293170(Q_293170 *arg) {
    S_3C8ED0 *q = (S_3C8ED0 *)arg;
    E_3C8ED0 *e;
    u8 *fl;
    s32 i;
    s32 alt;
    s32 drawn;
    s32 prev;
    if (q->n != 0) {
        func_00293A38(q->items, q->n, (u8 *)0x70003F00);
        func_002934B0();
        fl = (u8 *)0x70003F00;
        alt = (q->flags >> 1) & 1;
        D_002446A8_00293170[0] = 0x30000007;
        drawn = 0;
        D_002446A8_00293170[2] = 0;
        D_002446A8_00293170[3] = 0x50000007;
        if (alt) D_002446A8_00293170[1] = (u32)D_001A4370;
        else D_002446A8_00293170[1] = (u32)D_001A4300;
        prev = -1;
        D_002446A8_00293170 += 4;
        for (i = 0, e = q->items; i < q->n; i++, e++, fl++) {
            if (*fl == 0) {
                u8 *b = e->base;
                u8 *c = b + e->h1C;
                u8 *a0 = b + e->h18;
                u8 *d = b + e->h1A;
                if (func_00293558(a0, (u8 *)0x70000000, e->h14) == 0) {
                    drawn = 1;
                    prev = func_00293750(e->h16, c, d, (u8 *)0x70000000, prev);
                }
            }
        }
        if (alt && drawn) D_00242660 |= 4;
    }
}
/* localdecomp:end func_00293170 */

/* localdecomp:start func_00293318 */
typedef E_3C8ED0 E_3C9078;
typedef struct { s16 n; u16 flags; u8 pad[0xC]; E_3C9078 items[1]; } S_3C9078;
extern u32 *D_002446A8_00293318;
extern u8 D_001A4290[];
extern s32 D_001FC450[];
extern void func_00293A38(E_3C9078 *, s32, u8 *);
extern void func_00293650(s32, u8 *, u8 *, u8 *);
extern void func_00299158(s32, unsigned long);
void func_00293318(Q_293170 *arg) {
    S_3C9078 *q = (S_3C9078 *)arg;
    E_3C9078 *e;
    u8 *fl;
    s32 i;
    if (q->n != 0) {
        func_00293A38(q->items, q->n, (u8 *)0x70003F00);
        func_002934B0();
        fl = (u8 *)0x70003F00;
        e = q->items;
        D_002446A8_00293318[0] = 0x30000007;
        D_002446A8_00293318[1] = (u32)D_001A4290;
        D_002446A8_00293318[2] = 0;
        D_002446A8_00293318[3] = 0x50000007;
        D_002446A8_00293318 += 4;
        for (i = 0; i < q->n; i++, e++, fl++) {
            if (*fl == 0) {
                u8 *b = e->base;
                u8 *c = b + e->h1C;
                u8 *a0 = b + e->h18;
                u8 *d = b + e->h1A;
                if (func_00293558(a0, (u8 *)0x70000000, e->h14) == 0) {
                    func_00293650(q->items[i].h16, c, d, (u8 *)0x70000000);
                }
            }
        }
        func_00299158(0x47, 0x3180B);
        func_00299158(0x4E, ((D_001FC450[2] >> 13) | 0x1000000) | 0x100000000L);
    }
}
/* localdecomp:end func_00293318 */
