/* NTSC-U counterpart of func_L04_003E20D0 (src/levels/shared/L04_003E20D0.c). */
#include "common.h"

/* localdecomp:start func_L04_003E0198 */
extern s32 func_L01_00452EC8(void *);
extern s32 func_00388398(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_003894A0(s32, s32, f32);
extern s32 func_L04_003E0618(s32, u8 *, s32);
extern f32 func_0037E2A8(void);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern void func_L04_003E0768(void *, u8 *);
extern s32 func_L01_0044AF40(void *, f32);
extern void func_L04_003E08B8(void *, u8 *);
extern void func_L04_003E06C0(void *, u8 *);
extern void func_L01_00441FB8(void *, s32, s32);
__asm__(".extern D_L04_001DF070, 4");
__asm__(".extern D_L04_001DF074, 4");
__asm__(".extern D_L04_001DF078, 4");
__asm__(".extern D_L04_001DF07C, 4");
__asm__(".extern D_L04_001DF084, 4");
__asm__(".extern D_L04_001DF088, 4");
__asm__(".extern D_L04_001DF09C, 4");
__asm__(".extern D_L04_001DF0A0, 4");
extern s32 D_L04_001DF070;
extern s32 D_L04_001DF074;
extern s32 D_L04_001DF078;
extern s32 D_L04_001DF07C;
extern s32 D_L04_001DF084;
extern s32 D_L04_001DF088;
extern f32 D_L04_001DF09C;
extern f32 D_L04_001DF0A0;

typedef struct {
    u8 pad_0[0x60];
    s32 timer;              /* 0x60 */
    f32 unk_64;                /* 0x64 */
    f32 unk_68;              /* 0x68 */
} V_003E20D0;

typedef struct {
    u8 pad_0[0x20];
    u8 state;               /* 0x20 */
    u8 pad_21[0x43 - 0x21];
    u8 cur_seq;             /* 0x43 */
    u8 pad_44[0x48 - 0x44];
    f32 anim_speed;         /* 0x48 */
    u8 pad_4C[0x60 - 0x4C];
    u8 anim_flags;          /* 0x60 */
    u8 pad_61[0x68 - 0x61];
    V_003E20D0 *pvar;       /* 0x68 */
    u8 pad_6C[0x78 - 0x6C];
    s32 unk_78;              /* 0x78 */
} M_003E20D0;

void func_L04_003E0198(M_003E20D0 *a0) {
    V_003E20D0 *p = a0->pvar;
    f32 t;

    switch (a0->state) {
    case 1:
        break;
    case 2:
        if (func_L01_00452EC8(a0))
            p->timer = D_L04_001DF078;
        if (func_00388398(&p->timer)) {
            func_L01_00441FB8(a0, 3, -1);
        }
        break;
    case 3:
        if (func_L01_00452EC8(a0)) {
            p->timer = D_L04_001DF07C;
            func_003BE4F0(a0, 1, 0, 0);
            a0->anim_speed = 0.25f;
        }
        if (a0->cur_seq == 1 && (a0->anim_flags & 2))
            func_003BE4F0(a0, 2, 0, 0);
        if (func_00388398(&p->timer) && a0->cur_seq != 1) {
            a0->unk_78 = D_L04_001DF074;
            p->unk_68 = D_L04_001DF0A0 * 0.017453292f;
            func_L01_00441FB8(a0, 4, -1);
        } else {
            t = 1.0f - (f32)p->timer / (f32)D_L04_001DF07C;
            a0->unk_78 = func_003894A0(D_L04_001DF070, D_L04_001DF074, t);
            p->unk_68 = t * (D_L04_001DF0A0 * 0.017453292f);
        }
        break;
    case 4:
        if (func_L01_00452EC8(a0)) {
            func_003BE4F0(a0, 2, 0, 6);
            p->timer = D_L04_001DF084;
        }
        if (func_L04_003E0618((s32)a0, (u8 *)p, 0)) {
            func_L01_00441FB8(a0, 6, -1);
        } else if (func_00388398(&p->timer)) {
            p->unk_64 = func_0037E2A8();
            p->unk_68 = func_0037E250(D_L04_001DF09C * 0.017453292f, D_L04_001DF0A0 * 0.017453292f);
            p->timer = func_0037E208(D_L04_001DF084, D_L04_001DF088);
        }
        break;
    case 5:
        break;
    case 6:
        if (func_L01_00452EC8(a0))
            func_003BE4F0(a0, 3, 5, 6);
        if (!func_L04_003E0618((s32)a0, (u8 *)p, 1)) {
            func_L01_00441FB8(a0, 4, -1);
        } else {
            func_L04_003E0768(a0, (u8 *)p);
            if (func_L01_0044AF40(a0, 0.5f))
                func_L04_003E08B8(a0, (u8 *)p);
        }
        break;
    }
    func_L04_003E06C0(a0, (u8 *)p);
}
/* localdecomp:end func_L04_003E0198 */
