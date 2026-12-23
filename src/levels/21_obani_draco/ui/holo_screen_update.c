#include "common.h"

/* localdecomp:start func_L21_003AA740 */
extern s32 func_L01_004561B8(void *);
extern s32 func_00382498(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00445188(u8 *, u8);
extern s32 func_00382468(s32);
extern s32 func_0038CAD0(void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L21_003AABA0(void *);
extern s32 D_L21_001DE120[] __attribute__((section(".sdata")));
__asm__(".extern D_L21_001DE120, 4");
extern s32 D_L21_001D6694;

typedef struct {
    s32 timer;
    s32 pad4;
    f32 scroll_speed;
    s32 count;
    s32 texture_id;
    f32 v_start;
    f32 v_end;
} S_003AA740;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x31 - 0x21];
    u8 b31;
    u8 pad32[0x68 - 0x32];
    S_003AA740 *pvars;
    u8 pad6C[0x96 - 0x6C];
    u16 state_frames;
    u8 pad98[0xBC - 0x98];
    u8 phase;
} M_003AA740;

/* Update of a display screen moby (probably a hologram): each state picks which texture is shown
   and how it scrolls, some flickering between pictures on a timer. Queues the screen's draw
   callback when the moby byte +0x31 is set. */
void func_L21_003AA740(M_003AA740 *moby) {
    u8 *moby_bytes = (u8 *)moby;
    S_003AA740 *pvars = moby->pvars;
    s32 texture_id;

    switch (moby->state) {
    case 0:
        if (func_L01_004561B8(moby_bytes) != 0) {
            func_L01_004450F0(moby_bytes, func_00382498(1, 5), -1);
            pvars->scroll_speed = func_003824E0(0.4f, 0.01f);
            pvars->timer = 0;
            func_L01_00445188(moby_bytes, 0);
            pvars->v_start = 0.0f;
            pvars->v_end = 1.0f;
            func_L01_004561B8(moby_bytes);
        }
        break;
    case 1:
    case 2:
        if (func_L01_004561B8(moby_bytes) != 0) {
            pvars->timer = (func_00382468(0x5A) * 5 + 2) / 6;
        }
        if (func_0038CAD0(pvars) != 0) {
            pvars->texture_id = -6;
            pvars->v_end = 0.81f;
            pvars->v_start = 0.0f;
        }
        break;
    case 3:
    case 4:
        if (func_L01_004561B8(moby_bytes) != 0) {
            pvars->timer = (func_00382468(0x5A) * 5 + 2) / 6;
        }
        if (func_0038CAD0(pvars) != 0) {
            pvars->v_start = 0.0f;
            pvars->v_end = 1.0f;
            pvars->texture_id = (moby->state == 3) ? 0x67 : 0x68;
        }
        break;
    case 5:
        if (func_L01_004561B8(moby_bytes) != 0) {
            pvars->timer = (func_00382468(0x5A) * 5 + 2) / 6;
            func_L01_00445188(moby_bytes, 0);
        }
        if (moby->phase == 0) {
            if (func_0038CAD0(pvars) != 0) {
                pvars->v_start = 0.0f;
                pvars->v_end = 1.0f;
                pvars->texture_id = 0x69;
                pvars->timer = 0x7D;
                pvars->count = 0;
                func_L01_00445188(moby_bytes, 1);
            }
        } else if (moby->phase == 1) {
            if (func_0038CAD0(pvars) != 0) {
                pvars->texture_id = 0x6A;
                pvars->timer = 8;
                func_L01_00445188(moby_bytes, 2);
            }
        } else if (moby->phase == 2) {
            if (func_0038CAD0(pvars) != 0) {
                pvars->texture_id = (pvars->texture_id == 0x69) ? 0x6A : 0x69;
                pvars->timer = 8;
                pvars->count++;
                if (pvars->count >= 11) {
                    pvars->texture_id = 0x6A;
                    pvars->timer = 0xFA;
                    func_L01_00445188(moby_bytes, 3);
                }
            }
        } else if (moby->phase == 3) {
            if (func_0038CAD0(pvars) != 0) {
                pvars->v_start = 0.0f;
                pvars->v_end = 0.81f;
                pvars->texture_id = -6;
                pvars->timer = 0x1F4;
                func_L01_00445188(moby_bytes, 4);
            }
        } else {
            if (func_0038CAD0(pvars) != 0) {
                func_L01_004450F0(moby_bytes, 5, -1);
            }
        }
        break;
    case 6:
        if (func_L01_004561B8(moby_bytes) != 0) {
            pvars->v_start = 0.0f;
            pvars->v_end = 1.0f;
        }
        do {
            texture_id = func_00382498(0x6B, 0x6D);
        } while (texture_id == pvars->texture_id);
        pvars->v_start = func_003824E0(0.0f, 0.2f);
        pvars->v_end = func_003824E0(0.8f, 1.0f);
        pvars->texture_id = texture_id;
        break;
    case 7:
        if (moby->state_frames == 0) {
            pvars->v_start = 0.0f;
            pvars->v_end = 1.0f;
            pvars->texture_id = D_L21_001DE120[func_00382468(7)];
            moby->state_frames = ((func_00382468(0x28) + 0x28) * 5 + 2) / 6;
        }
        moby->state_frames -= 1;
        if (D_L21_001D6694 == 0) {
            func_L01_004450F0(moby_bytes, 0, -1);
        }
        break;
    }
    if (moby->b31 != 0) {
        /* The draw callback reads the texture and scroll settings from the same pvars. */
        func_L01_00404A10(func_L21_003AABA0, moby_bytes);
    }
}
/* localdecomp:end func_L21_003AA740 */
