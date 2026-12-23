#include "common.h"

/* localdecomp:start func_L08_003C7660 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C7660;
extern u8 D_001A30B0[];
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L08_003C73B8(void *, void *, void *);
extern s32 func_0038CAD0(void *);
extern void func_003A4F28(s32);

/* Updates a timed emitter: in state 1 it throws spinning sprites along the reverse of its +0xD0
   axis until its timer of 90 to 170 sixtieths of a second runs out. */
void func_L08_003C7660(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3C7660 origin;
    s32 slot;
    u8 *sound;

    switch (moby[0x20]) {
    case 0:
        *(f32 *)(pvars + 0x14) = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        func_0038CE20(pvars, moby + 0xD0, -1.0f);
        *(s32 *)(pvars + 0x10) = (func_00382498(0x5A, 0xAA) * 5 + 2) / 6;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1: {
        s32 i = *(s32 *)(pvars + 0x18);
        if (i == -1 || (sound = D_001A30B0 + (i << 7), *(void **)(sound + 0xDC) != moby) || sound[0xD0] == 0) {
            *(s32 *)(pvars + 0x18) = func_003A52A0(0, 4, moby);
        }
        func_0038CE20(&origin, moby + 0xD0, *(f32 *)(pvars + 0x14) * -0.75199997f);
        vec_add_ba(&origin, moby + 0x10, &origin);
        func_L08_003C73B8(moby, &origin, pvars);
        if (func_0038CAD0(pvars + 0x10) != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
    }
    /* State 1 falls through to here, so the sound it has just found or started is stopped in the
       same frame. */
    case 2:
        slot = *(s32 *)(pvars + 0x18);
        if (slot != -1) {
            sound = D_001A30B0 + (slot << 7);
            if (*(void **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                func_003A4F28(slot);
            }
        }
        *(s32 *)(pvars + 0x18) = -1;
        break;
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L08_003C7660 */

/* localdecomp:start func_L08_003C7828 */
#include "vu0.h"
#include "structs/hero.h"

typedef struct {
    u8 pad_0[0x68];
    s32 s68;
    u8 pad_6C[0x774 - 0x6C];
    s32 s774;
} G_003C7828;

typedef struct {
    u8 pad_0[0xBF4];
    u16 hBF4;
    u8 pad_BF6[0xC0C - 0xBF6];
    u16 hC0C;
    u8 pad_C0E[0xC18 - 0xC0E];
    u16 hC18;
    u8 pad_C1A[0xC24 - 0xC1A];
    u16 hC24;
    u8 pad_C26[0xD20 - 0xC26];
    u16 hD20;
} H_003C7828;

extern struct Hero D_001A4BE0;
extern G_003C7828 D_L08_00242140;
extern H_003C7828 D_001A7E18;
extern u8 *D_001D52FC;
__asm__(".extern D_001D52FC, 16");
extern f32 D_L08_001E1748;
extern f32 D_L08_001E174C;
__asm__(".extern D_L08_001E1748, 4");
__asm__(".extern D_L08_001E174C, 4");

extern void func_0038D308(void *, void *);
extern s32 func_0038CAD0(void *);
extern s32 func_L02_003E71A8(f32, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003A0EC0(s32, s32, s32, s32, u8 *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_0041A5B0(s32, s32);

/* Updates a terminal the hero can use from one side: it shows a prompt, opens a screen on the
   button press and then, while waiting, shows the first help message not yet seen. */
void func_L08_003C7828(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    f32 side;
    vu0_v4 to_hero;

    switch (moby[0x20]) {
    case 0:
        *(s32 *)(moby + 0xF8) = 0;
        func_0038D308(moby + 0xC0, moby + 0xF0);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_0038CAD0(pvars) == 0)
            break;
        if (func_L02_003E71A8(4.0f, &D_001A4BE0.pos, moby + 0x10) == 0)
            break;
        D_L08_001E1748 = func_0038CE68(moby + 0xD0, (u8 *)D_001A4BE0.hero_moby + 0xC0);
        vec_sub_ab(&to_hero, &D_001A4BE0.pos, moby + 0x10);
        func_0038CF68(&to_hero, &to_hero, 1.0f);
        side = func_0038CE68(moby + 0xD0, &to_hero);
        D_L08_001E174C = side;
        if (D_001A4BE0.body_kind != 0)
            break;
        if (D_001A4BE0.guise_timer != 0)
            break;
        if (D_L08_001E1748 > 0.25f && side < -0.25f) {
            if (*(s32 *)((u8 *)&D_001A4BE0 + 0x360) != 0) {
                func_L01_00452560(0, 1, 0x856, 1, 0, 0, 0);
                if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
                    func_003A0EC0(5, 1, 6, 0, 0);
                    pvars[0] = 0x19;
                    func_L01_004450F0(moby, 2, -1);
                }
            }
        }
        break;
    case 2:
        if (D_L08_00242140.s68 >= 0 && D_L08_00242140.s774 != 0) {
            if (D_001A7E18.hBF4 == 0) {
                if (func_L01_0041A5B0(0x13CB, 0xFF) != 0)
                    pvars[1] = 1;
            } else if (D_001A7E18.hD20 == 0) {
                if (func_L01_0041A5B0(0x149F, 0x118) != 0)
                    pvars[1] = 1;
            } else if (D_001A7E18.hC0C == 0) {
                if (func_L01_0041A5B0(0x13CD, 0x101) != 0)
                    pvars[1] = 1;
            } else if (D_001A7E18.hC18 == 0) {
                if (func_L01_0041A5B0(0x13CE, 0x102) != 0)
                    pvars[1] = 1;
            } else if (D_001A7E18.hC24 == 0) {
                if (func_L01_0041A5B0(0x13CF, 0x103) != 0)
                    pvars[1] = 1;
            }
        }
        if (func_0038CAD0(pvars) != 0 || pvars[1] != 0)
            func_L01_004450F0(moby, 1, -1);
        break;
    }
}
/* localdecomp:end func_L08_003C7828 */

/* localdecomp:start func_L08_003C7AC0 */
#include "vu0.h"
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 b20; u8 b21; u8 p22[0x74]; u16 h96; u8 p98[0x24]; u8 bBC; u8 pBD[3];
    vu0_v4 vC0; u8 pD0[0x10]; vu0_v4 vE0;
} M_003C7AC0;
extern u8 D_001A4C60[];
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00445BE0(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00456230(void *, s32);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);

/* Opens a sliding door: it waits for its group's signal (byte +0xBC), or for the hero to come
   within 7 units when it has no group, then slides for 30 frames. */
void func_L08_003C7AC0(M_003C7AC0 *moby) {
    vu0_v4 lift;
    vu0_v4 slide;

    if (moby->b20 == 0) {
        if (moby->b21 != 0xFF) {
            if (moby->bBC != 0) {
                if (moby->bBC != 2) {
                    func_003A52A0(0, 0, moby);
                    func_L01_00445BE0(moby->b21, 2);
                }
                func_L01_004450F0(moby, 1, -1);
                func_L01_00456230(moby, 1);
            }
        } else if (func_0038CF38(&moby->pos, D_001A4C60) < 7.0f) {
            func_003A52A0(0, 0, moby);
            func_L01_004450F0(moby, 1, -1);
            func_L01_00456230(moby, 1);
        }
    }
    if (moby->b20 == 1) {
        moby->h96++;
        func_0038CF68(&lift, &moby->vE0, 0.070000008f);
        func_0038CF68(&slide, &moby->vC0, -0.070000008f);
        vec_add_ab(&moby->pos, &moby->pos, &lift);
        vec_add_ab(&moby->pos, &moby->pos, &slide);
        if (moby->h96 > 30) {
            func_L01_004450F0(moby, 2, -1);
        }
    }
}
/* localdecomp:end func_L08_003C7AC0 */
