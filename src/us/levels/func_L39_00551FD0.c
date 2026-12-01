/* NTSC-U counterpart of func_L39_00552920 (src/levels/shared/L39_00552750.c). */
#include "common.h"
#include "vu0.h"
extern void func_00388830(void *, void *, f32);

/* localdecomp:start func_L39_00551FD0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00552920;
typedef struct { u8 b[0x30]; } __attribute__((aligned(16))) B_00552920;

extern u8 D_L39_001FE1A0[];
extern u8 D_L39_0025F860[];
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern s32 func_00388398(void *);
extern u8 func_L39_005FC918(void *, void *, void *, s32, f32);
extern f32 func_L39_0062FE30(void *, void *);
extern s32 func_003CE740(void *, void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_L01_00443628(void *, void *, s32, void *, f32);
extern s32 func_003CF790(void *, s32, f32, void *, void *);
extern s32 func_L39_005BC958(void *, s32, f32);
extern void func_L01_004026A0(void *, void *);
extern void func_L39_00553F38(u8 *);
extern void func_L39_005527F8(u8 *);
extern void func_L39_00552E68(u8 *);
extern void func_L39_005532E0(u8 *);
extern void func_L39_00554120(void *, void *, void *);
extern s32 func_L39_00554480(s32);
extern void func_L39_00554440(void *, s32);
extern s32 func_L39_005F0CE0(s32, s32, void *);
extern s32 func_L39_005F08A0(void *, s32);
extern void func_L01_00421FE0(s32);
extern void func_L39_005F0988(s32);
extern void func_L39_005544C0(void *, s32);
extern void func_003C26C8(void *);
extern void func_003BD360(void *);

void func_L39_00551FD0(u8 *self) {
    u8 *state = *(u8 **)(self + 0x68);
    u8 *owner = *(u8 **)(state + 0x2C);
    V_00552920 prev;
    V_00552920 t10;
    V_00552920 t20;
    V_00552920 t30;
    B_00552920 buf;
    f32 s20;
    s32 hit;
    s32 cnt;
    s32 idx;
    u8 *rec;
    u8 *o2;

    switch (self[0x20]) {
    case 0:
        prev = *(V_00552920 *)(self + 0x10);
        func_00388830(&t10, state + 0x60, 0.2f);
        vec_add_ab(&t10, &t10, self + 0x10);
        state[0x70] = func_L39_005FC918(state + 0x60, &t10, state, state[0x70], 0.0033333334140479565f);
        vec_add_ab(self + 0x10, state, self + 0x10);
        if (*(f32 *)(self + 0x10) < 2.0f || *(f32 *)(self + 0x10) > 1021.0f ||
            *(f32 *)(self + 0x14) < 2.0f || *(f32 *)(self + 0x14) > 1021.0f ||
            *(f32 *)(self + 0x18) < 2.0f || *(f32 *)(self + 0x18) > 1021.0f) {
            goto cleanup;
        }
        hit = 0;
        if (++*(s32 *)(state + 0x14) >= 0x1F) {
            vec_sub_ab(&t20, self + 0x10, owner + 0xA0);
            if (func_L39_0062FE30(owner, &t20) < 0.5f) {
                func_00388830(&t20, owner + 0x40, -3.0f);
                vec_add_ab(&t20, &t20, &prev);
                if (func_003CE740(&prev, &t20, 2, 0, 0) == 0) {
                    hit = -1;
                }
            }
        }
        if (hit == 0) {
            *(s32 *)(*(u8 **)(owner + 0x2524) + 0x98) = 0;
            hit = func_003CE740(&prev, self + 0x10, 0x10, *(s32 *)(self + 0xB8), 0);
            o2 = *(u8 **)(owner + 0x2524);
            *(s32 *)(o2 + 0x98) = *(s32 *)(*(u8 **)(o2 + 0x24) + 0x10);
            if (hit == 0) {
                goto state0_check;
            }
        }
        if (hit != -1) {
            *(vu0_v4 *)(self + 0x10) = *(vu0_v4 *)D_L39_0025F860;
            *(vu0_v4 *)(state + 0x50) = *(vu0_v4 *)D_L39_0025F860;
        } else {
            *(V_00552920 *)(self + 0x10) = prev;
            *(V_00552920 *)(state + 0x50) = prev;
        }
        func_00388830(&t20, state + 0x60, 0.1f);
        vec_add_ab(self + 0x10, self + 0x10, &t20);
        *(s32 *)(state + 0x14) = 0;
        func_L01_00441FB8(self, 1, -1);
        func_00388830(self + 0xE0, state + 0x60, 1.0f);
        *(V_00552920 *)(self + 0xC0) = *(V_00552920 *)(*(u8 **)(owner + 0x2524) + 0xC0);
        func_00388758(self + 0xD0, self + 0xC0, self + 0xE0);
        func_00388758(self + 0xC0, self + 0xE0, self + 0xD0);
        func_00388830(self + 0xD0, self + 0xD0, *(f32 *)(state + 0x18));
        func_00388830(self + 0xE0, self + 0xE0, *(f32 *)(state + 0x1C));
        t30 = *(V_00552920 *)state;
        func_003886E8(&t30, &t30, 3.0f);
        t30.w = 5627.925f;
        func_L01_00443628(&buf, self, 0x10000, &t30, 5.0f);
        buf.b[0x19] = 1;
        *(u16 *)(buf.b + 0x1A) = *(u16 *)(self + 0xAA);
        buf.b[0x18] = 0;
        func_003CF790(self + 0x10, 0, 1.0f, self, &buf);
    state0_check:
        t20 = *(V_00552920 *)(self + 0x10);
        t20.w = 2.0f;
        if (func_L39_005BC958(&t20, 0, 96.0f) < 0) {
            goto draw;
        }
        func_L01_004026A0(func_L39_00553F38, self);
        t30 = *(V_00552920 *)(self + 0x10);
        func_L39_00554120(self, &t30, &prev);
        goto draw;
    case 1:
        if (func_L39_00554480(*(s32 *)(owner + 0x2544)) == 0) {
            func_L39_00554440(self, *(s32 *)(owner + 0x2544));
        }
        *(s32 *)(state + 0x44) = 0;
        *(s32 *)(state + 0x48) = 0;
        *(s32 *)(state + 0x4C) = 0;
        *(s32 *)(state + 0x34) = 0;
        *(s32 *)(state + 0x38) = 0;
        *(s32 *)(state + 0x3C) = 0;
        *(s32 *)(state + 0x40) = 0;
        func_L39_005F0CE0(1, 0, self);
        func_L01_00441FB8(self, 2, -1);
        goto draw;
    case 2:
        if (*(f32 *)(self + 0x10) < 2.0f || *(f32 *)(self + 0x10) > 1021.0f ||
            *(f32 *)(self + 0x14) < 2.0f || *(f32 *)(self + 0x14) > 1021.0f ||
            *(f32 *)(self + 0x18) < 2.0f || *(f32 *)(self + 0x18) > 1021.0f) {
            goto cleanup;
        }
        if (*(f32 *)(state + 0x18) < 2.2f) {
            *(f32 *)(state + 0x18) = *(f32 *)(state + 0x18) + 0.02f;
        }
        if (*(f32 *)(state + 0x1C) < 1.2f) {
            *(f32 *)(state + 0x1C) = *(f32 *)(state + 0x1C) + 0.02f;
        }
        if (2.2f <= *(f32 *)(state + 0x18)) {
            if (1.2f <= *(f32 *)(state + 0x1C)) {
                func_L01_00441FB8(self, 3, -1);
            }
        }
        func_00388830(self + 0xD0, self + 0xD0, *(f32 *)(state + 0x18));
        func_00388830(self + 0xE0, self + 0xE0, *(f32 *)(state + 0x1C));
        func_00388830(&t10, state + 0x60, 0.01f);
        vec_add_ab(self + 0x10, self + 0x10, &t10);
        t20 = *(V_00552920 *)(self + 0x10);
        t20.w = 2.0f;
        if (func_L39_005BC958(&t20, 0, 96.0f) < 0) {
            goto draw;
        }
        func_L01_004026A0(func_L39_005527F8, self);
        t30 = *(V_00552920 *)(self + 0x10);
        func_L39_00554120(self, &t30, &prev);
        goto draw;
    case 3:
        if (++*(s32 *)(state + 0x14) >= 0x709) {
            *(s32 *)(state + 0x14) = 0;
            func_L01_00441FB8(self, 5, -1);
        }
        if (func_L39_005F08A0(self, *(s32 *)(state + 0x20)) == 0) {
            *(s32 *)(state + 0x20) = func_L39_005F0CE0(0, 4, self);
        }
        t10 = *(V_00552920 *)(self + 0x10);
        t10.w = 2.0f;
        if (func_L39_005BC958(&t10, 0, 96.0f) < 0) {
            goto draw;
        }
        func_L01_004026A0(func_L39_005527F8, self);
        goto draw;
    case 4:
        if (++*(s32 *)(state + 0x14) >= 0x3E9) {
            *(s32 *)(state + 0x14) = 0;
            func_L01_00441FB8(self, 5, -1);
        }
        if (func_00388398(state + 0x30) != 0) {
            func_L01_00441FB8(self, 2, -1);
            *(s32 *)(state + 0x40) = 0;
            *(s32 *)(state + 0x30) = 0x1E;
        }
        t10 = *(V_00552920 *)(self + 0x10);
        t10.w = 2.0f;
        if (func_L39_005BC958(&t10, 0, 96.0f) < 0) {
            goto draw;
        }
        func_L01_004026A0(func_L39_00552E68, self);
        goto draw;
    case 5:
        if (++*(s32 *)(state + 0x14) >= 0x15) {
        cleanup:
            if (*(s32 *)(state + 0x24) != -1) {
                func_L01_00421FE0(*(s32 *)(state + 0x24));
            }
            *(s32 *)(state + 0x24) = -1;
            idx = *(s32 *)(state + 0x20);
            if (idx != -1) {
                rec = D_L39_001FE1A0 + (idx << 7);
                if (*(u8 **)(rec + 0xDC) == self && rec[0xD0] != 0) {
                    func_L39_005F0988(idx);
                }
            }
            *(s32 *)(state + 0x20) = -1;
            func_L39_005544C0(self, *(s32 *)(owner + 0x2544));
            func_003BD360(self);
            return;
        }
        func_L01_004026A0(func_L39_005532E0, self);
        goto draw;
    default:
        goto draw;
    }
draw:
    s20 = *(f32 *)(self + 0x2C);
    *(f32 *)(self + 0x2C) = *(f32 *)(state + 0x18) * s20;
    self[0xA8] = 0xFF;
    *(s32 *)(self + 0x98) = *(s32 *)(*(u8 **)(self + 0x24) + 0x10);
    func_003C26C8(self);
    *(f32 *)(self + 0x2C) = s20;
    *(s32 *)(self + 0x98) = 0;
}
/* localdecomp:end func_L39_00551FD0 */
