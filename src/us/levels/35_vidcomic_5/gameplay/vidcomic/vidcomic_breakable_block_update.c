#include "common.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L35_003A2D30 (src/levels/35_vidcomic_5/L35_003A2D30.c) */
extern u8 hero_us[];

/* localdecomp:start func_L35_003A1480 */
#include "vu0.h"

extern u8 hero_us[];
extern u8 D_L35_001D66B0_003A1480[8];
extern s32 D_L35_001E1DE0;
__asm__(".extern D_L35_001E1DE0, 16");
extern f32 D_L35_001E1DE4;
__asm__(".extern D_L35_001E1DE4, 16");
extern u8 particle_type_textures_vidcomic_l35_us[];
extern s32 D_L35_001DE9E8_003A1480;
extern const f32 D_L35_001DE9D0_003A1480;
extern s32 D_L35_001DE9F8_003A1480;
extern s32 D_L35_001DEA04_003A1480;
extern s32 D_L35_001DEA00_003A1480;
extern f32 D_L35_001DE9EC_003A1480;
extern s32 D_L35_001DE9E0_003A1480;
__asm__(".extern D_L35_001DE9E8_003A1480, 4");
__asm__(".extern D_L35_001DE9D0_003A1480, 4");
__asm__(".extern D_L35_001DE9F8_003A1480, 4");
__asm__(".extern D_L35_001DEA04_003A1480, 4");
__asm__(".extern D_L35_001DEA00_003A1480, 4");
__asm__(".extern D_L35_001DE9EC_003A1480, 4");
__asm__(".extern D_L35_001DE9E0_003A1480, 4");
extern void vidcomic_block_init(u8 *);
extern void vidcomic_block_intact_update(u8 *);
extern void vidcomic_block_chain_break(u8 *);
extern void vidcomic_block_dispose(u8 *);
extern void moby_set_state(u8 *moby, s32 a, s32 b);
extern s32 moby_state_entered(u8 *);
extern void func_003BF838(void *, void *, void *, void *);
extern s32 class_sound_play(s32, s32, u8 *, s32);
extern void moby_set_triggered(void *, s32);
extern void moby_sounds_stop(void *, s32);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern s32 func_L30_0034C9F8_003A1480(void *, f32);
extern void particle_emitter_update(void *, void *);
extern void func_0037E2F0(void *, f32, f32);
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_00388398(void *);
extern s32 func_003894A0(s32, s32, f32);
extern void moby_set_colour_packed(void *, s32);

void vidcomic_breakable_block_update_us(u8 *a0) {
    u8 *s2 = *(u8 **)(a0 + 0x68);
    vu0_v4 pos = *(vu0_v4 *)(a0 + 0x10);
    vu0_v4 rot = *(vu0_v4 *)(a0 + 0xF0);
    vu0_v4 d;
    vu0_v4 v;
    vu0_v4 a;
    u8 *p;
    s32 i;
    f32 f;
    u8 *g;
    u8 *tbl;

    switch (a0[0x20]) {
    case 0:
        vidcomic_block_init(a0);
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (moby_state_entered(a0) != 0) {
            a0[0x23] = 0x80;
        }
        if (*(s32 *)(s2 + 0x98) != 0) {
            g = hero_us;
            if (*(f32 *)(g + 0x88) < *(f32 *)(a0 + 0x18) && *(u8 **)(g + 0x35C) != a0) {
                *(s32 *)(a0 + 0x98) = 0;
            } else {
                *(s32 *)(a0 + 0x98) = *(s32 *)(*(u8 **)(a0 + 0x24) + 0x10);
            }
        } else {
            *(s32 *)(a0 + 0x98) = *(s32 *)(*(u8 **)(a0 + 0x24) + 0x10);
        }
        vidcomic_block_intact_update(a0);
        vec_sub_ba(&d, a0 + 0x10, &pos);
        func_003BF838(s2 + 0x30, &d, &rot, a0 + 0xF0);
        break;
    case 2:
        if (moby_state_entered(a0) != 0) {
            class_sound_play(1, 0, a0, 0x1D64);
            if (*(void **)(s2 + 0xA4) != 0) {
                moby_set_triggered(*(void **)(s2 + 0xA4), 1);
            }
            *(s32 *)(s2 + 0xB0) = D_L35_001DE9E8_003A1480;
            D_L35_001E1DE4 = D_L35_001DE9D0_003A1480;
            *(s32 *)(a0 + 0x98) = 0;
            *(u16 *)(a0 + 0x34) = (*(u16 *)(a0 + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(a0, 1);
            func_L01_0044ED60(a0, 7, D_L35_001D66B0_003A1480, 3.0f, 5.0f, 3.0f, 5.0f, 0xFF, 25.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        }
        *(f32 *)(s2 + 0xB4) = cycle_phase_curve(1, 0, 0, (f32)*(s32 *)(s2 + 0xB0), (f32)D_L35_001DE9E8_003A1480, 1.0f);
        if (func_L30_0034C9F8_003A1480(a0 + 0x10, 1.2f) != 0) {
            particle_emitter_update(&D_L35_001E1DE0, a0);
        }
        tbl = particle_type_textures_vidcomic_l35_us;
        for (i = 0; i < 10; i++) {
            func_0037E2F0(&a, 0.02500000223517418f, 0.05000000447034836f);
            func_0037E2F0(&v, 0.0f, 1.5f);
            vec_add_ab(&v, &v, a0 + 0x10);
            p = particle_spawn_spinning_sprite(&v, &a, 0x1E, func_0037E208(-3, 3), 0x7FFFF38F, 0x10FFF38F, 63000.004f, 42000.0f, 20.0f, 0);
            if (p != 0) {
                p[2] = func_0037E1D8(3) != 0 ? (*(u8 **)(tbl + 0x1FC))[func_0037E208(1, 3)] : **(u8 **)(tbl + 0xD4);
                p[3] = func_0037E1D8(2) != 0 ? 0x44 : 0x48;
            }
        }
        if (*(s32 *)(s2 + 0x98) == 0 && *(s32 *)(s2 + 0xB0) < D_L35_001DE9E8_003A1480 - D_L35_001DE9F8_003A1480) {
            vidcomic_block_chain_break(a0);
        }
        if (func_00388398(s2 + 0xB0) != 0) {
            vidcomic_block_dispose(a0);
        }
        break;
    case 3:
        if (moby_state_entered(a0) != 0) {
            *(s32 *)(a0 + 0x98) = 0;
            *(u16 *)(a0 + 0x34) = (*(u16 *)(a0 + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(a0, 1);
            *(s32 *)(s2 + 0xB0) = D_L35_001DEA04_003A1480;
        }
        if (func_00388398(s2 + 0xB0) != 0) {
            moby_set_state(a0, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(a0) != 0) {
            u8 *m = *(u8 **)(a0 + 0x24);
            s32 n = D_L35_001DEA00_003A1480 - 1;
            *(u16 *)(a0 + 0x34) &= 0xFFBE;
            *(u16 *)(a0 + 0x34) |= *(u16 *)(m + 0x44) & 0x1000;
            *(s32 *)(a0 + 0x98) = *(s32 *)(m + 0x10);
            *(s32 *)(s2 + 0xB0) = n;
        }
        f = cycle_phase_curve(1, 0, 0, (f32)*(s32 *)(s2 + 0xB0), (f32)D_L35_001DEA00_003A1480, 1.0f);
        *(f32 *)(s2 + 0xB4) = f;
        a0[0x23] = (s32)(f * 128.0f);
        moby_set_colour_packed(a0, func_003894A0(0x8000C4C4, 0x80808080, *(f32 *)(s2 + 0xB4)));
        if (*(f32 *)(s2 + 0xB4) > D_L35_001DE9EC_003A1480) {
            *(s32 *)(a0 + 0x98) = *(s32 *)(*(u8 **)(a0 + 0x24) + 0x10);
        } else {
            *(s32 *)(a0 + 0x98) = 0;
        }
        if (func_00388398(s2 + 0xB0) != 0) {
            *(s32 *)(s2 + 0x90) = D_L35_001DE9E0_003A1480;
            moby_set_state(a0, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L35_003A1480 */
