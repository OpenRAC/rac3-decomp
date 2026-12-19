#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_0028DDE8(s32 a0, long a1);
extern void func_0028DD90(int, long);
extern void func_0028DD40(s32 a0, long a1);
extern void func_0028DE68(s32, long);
extern void func_0028DE80(s32, long);
extern void func_0028DE28(s32, long);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028DD40 */
#include "vu0.h"
extern s16 D_0022568C[];
void func_0028DD40(s32 a0, long a1) {
    u8 *p = (u8 *)(s32)a1;
    if (p != 0) {
        *(s32 *)p = a0;
        if (a0 != 0) {
            if (*(s16 *)(p + 0xA) == 1) {
                *(s16 *)(p + 0xA) = 4;
                if (*(s16 *)(p + 0x10) != 0) {
                    D_0022568C[0] = 1;
                }
            }
        } else {
            *(s16 *)(p + 0xA) = 0;
        }
    }
}
/* localdecomp:end func_0028DD40 */

/* localdecomp:start func_0028DD90 */
typedef struct { s32 x0; s16 pad4; s16 pad6; s16 pad8; s16 hA; s16 padC; s16 padE; s16 h10; } S_39D970;
extern s16 D_0022568C[];
void func_0028DD90(s32 a, long b) {
    S_39D970 *p = (S_39D970 *)(s32)b;
    if (p) {
        if (a < 0) p->x0 = a;
        if (a != 0) {
            if (p->hA == 9) {
                p->hA = 4;
                if (p->h10) D_0022568C[0] = 1;
            }
        } else {
            p->hA = 0;
        }
    }
}
/* localdecomp:end func_0028DD90 */

/* localdecomp:start func_0028DDE8 */
void func_0028DDE8(s32 a, long l) {
    u8 *p = (u8 *)(s32)l;
    if (p == 0) return;
    *(s32 *)p = a;
    if (a != 0) {
        if (*(s16 *)(p + 0xA) == 1) *(s16 *)(p + 0xA) = 8;
    } else {
        *(s16 *)(p + 0xA) = 0;
    }
}
/* localdecomp:end func_0028DDE8 */

/* localdecomp:start func_0028DE28 */
void func_0028DE28(s32 a, long l) {
    u8 *p = (u8 *)(s32)l;
    if (p == 0) return;
    if (*(u32 *)p == 0xFFFFFFFF) {
        *(s32 *)p = a;
        if (a == 0) *(s16 *)(p + 0xA) = 7;
    }
}
/* localdecomp:end func_0028DE28 */

/* localdecomp:start func_0028DE68 */
void func_0028DE68(s32 a0, long a1) {

    s32 *p = (s32 *)(u32)a1;
    if (p != 0) {
        p[5] = a0;
    }
}
/* localdecomp:end func_0028DE68 */

/* localdecomp:start func_0028DE80 */
typedef struct { u8 pad[0x10]; s16 h10; u8 pad2[6]; s32 x18; } S_39DA60;
typedef struct { u8 pad[0x2C]; s16 h2C; s16 pad2; s32 x30; s32 x34; } S2_39DA60;
extern S2_39DA60 D_00225660_0028DE80[];
void func_0028DE80(s32 a, long b) {
    S_39DA60 *p = (S_39DA60 *)(s32)b;
    if (p) {
        p->x18 = a;
        if (p->h10) {
            S2_39DA60 *d = D_00225660_0028DE80;
            if (d->h2C == 1 && a != 0) {
                d->h2C = 2;
                d->x30 = p->x18;
                d->x34 = p->x18 / 4;
            }
        }
    }
}
/* localdecomp:end func_0028DE80 */
