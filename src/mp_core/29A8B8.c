#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0029A8B8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 p10[0x10]; u8 n; u8 f11; } Seq_0029A8B8;
typedef struct { u8 p0[0x48]; Seq_0029A8B8 *e[1]; } Set_0029A8B8;
typedef struct {
    u8 p0[0x24]; Set_0029A8B8 *f24; u8 p28[0x18];
    u8 f40; u8 f41; u8 f42; u8 f43; f32 f44; f32 f48; f32 f4C; void *f50; void *f54; u8 p58[8]; u8 f60; u8 p61[0xB]; u8 f6C;
    u8 p6D[0x13]; u128_t f80; u8 p90[0x19]; u8 fA9;
} Anim_0029A8B8;
extern u128_t D_002570C0[];
extern void func_0029A7E0();
extern void func_0029C348_0029A8B8(void *, s32, u16);
extern s32 func_0029C560();
extern void func_0029C6F0();
extern void func_0029C440();

/* Port of frontbin's func_003C3A10. */
void func_0029A8B8(Anim_0029A8B8 *p, s32 idx, s32 lim, s32 frames) {
    s32 r;
    if (lim >= p->f24->e[idx]->n) lim = p->f24->e[idx]->n - 1;
    if (frames <= 0) {
        func_0029A7E0(p, idx, lim);
        return;
    }
    if (p->f42 == p->f43) {
        if (p->f60 & 2) p->f44 = 0.0f;
    }
    if (lim >= 1 && lim <= 11) func_0029C348_0029A8B8(p, idx, lim);
    if (p->f44 > 0.025f || p->f50 != 0 || p->f54 != 0) {
        r = func_0029C560(p);
        if (r >= 0) {
            func_0029C6F0(p, r | 0x300);
            D_002570C0[r] = p->f80;
            if (p->f42 != 0xFF) p->fA9 = p->f42;
            p->f42 = 0xFF;
            p->f40 = r;
        }
    }
    p->f41 = lim;
    p->f43 = idx;
    func_0029C440(p);
    p->f48 = 1.0f;
    p->f44 = 0.0f;
    p->f4C = 1.0f / (f32)frames;
    p->f60 &= 0xFD;
    p->f6C = p->f24->e[idx]->f11;
}
/* localdecomp:end func_0029A8B8 */
TEXT_PADDING(4);
LINKER_REMNANT("asm/mp_core/remnants", func_0029AA70);
