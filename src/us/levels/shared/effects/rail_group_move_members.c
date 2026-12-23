#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003B9BB8 (src/levels/shared/L01_003B84E8.c) */
/* localdecomp:start func_L01_003B8370 */
typedef int u128_t __attribute__((mode(TI)));
extern u16 *moby_groups_us[];
extern u8 *moby_array_base_veldin_us;
__asm__(".extern D_L01_001E009C, 16");
extern u8 D_001D5476;
__asm__(".extern D_001D5476, 16");
typedef struct { u8 p0[0x20]; f32 f20; u8 p24[4]; s32 f28; s32 f2C; } S_2AC0;
extern S_2AC0 camera_transform_us;
extern f32 D_001DE920_sda;
__asm__(".extern D_001DE920_sda, 4");
extern s32 D_001D545C_sda_003B8370;
__asm__(".extern D_001D545C_sda_003B8370, 4");
extern s32 D_001E00D8_sda;
__asm__(".extern D_001E00D8_sda, 4");

extern s32 moby_set_class(u8 *, s32);
extern void func_003BE4F0(u8 *, s32, s32, s32);
extern void func_003C26C8(u8 *);
extern f32 func_00388978(f32);
extern void spline_sample(s32 *, s32, u8 *, u8 *, s32, f32);
extern f32 func_00389380(f32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void skill_point_award(s32);
extern void moby_point_local(u8 *, void *, f32, f32, f32);
/* Int and float parameters are interleaved on purpose: the order they are listed in decides how the
   argument moves are scheduled (`blast_pieces_spawn_us`, `moby_break_apart`, `moby_explosion_bursts`). */
extern void blast_pieces_spawn_us(u8 *, void *, void *, f32, f32, s32, s32, f32, s32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern void func_0039FE80(s32, s32, u8 *);
extern void func_00388830(void *, void *, f32);
extern void moby_break_apart(u8 *, s32, void *, f32, f32, s32, f32, s32, f32, f32, f32, s32, f32, s32, s32);
extern void func_003BDA38(u8 *, s32, void *);
extern s32 sphere_in_view(void *, s32, f32);
extern void explosion_l01_burst_spawn_us(void *, s32, s32, s32, s32, f32);
extern s32 func_003883C8(void *);
extern s32 func_L01_0032FE90(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_explosion_bursts(u8 *, f32, f32, f32, f32, s32, s32, s32);
extern f32 func_003893C8(f32, f32);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void rail_group_member_glows_us(u8 *);
extern void rail_group_member_blink_us(u8 *);

/* Probably steps a chain of path-following mobs: advances each along its path with angle_add,
 * handles hits (blast_pieces_spawn, sounds, a timed explosion), tilts it toward its heading and
 * updates its bounds. */
void rail_group_move_members_us(u8 *obj) {
    u8 *st;
    u16 *cur;
    u16 *next;
    u8 *o2;
    u8 *c2;
    s32 *pp;
    s32 hh;
    s32 i;
    f32 *pv;
    f32 f20, f21, f22, f23, f24, f12, f0;
    f32 vA[4] __attribute__((aligned(16)));
    f32 vB[4] __attribute__((aligned(16)));
    f32 vC[4] __attribute__((aligned(16)));

    st = *(u8 **)(obj + 0x68);
    pp = *(s32 **)(st + 0x70);
    f21 = (f32)*pp;
    f24 = *(f32 *)(st + 0x14);
    hh = *(s16 *)(st + 0x80);
    cur = moby_groups_us[obj[0x21]];
    f23 = D_001DE920_sda * 0.017453292f * 0.016666668f;
    while (obj[0x21] != 0xFF && D_001E00D8_sda >= obj[0x21] && cur != 0 &&
           (((s16 *)cur)[-1] >= 0 || cur == moby_groups_us[obj[0x21]])) {
        o2 = moby_array_base_veldin_us + ((*cur & 0x7FFF) << 8);
        if (o2 == 0) {
            return;
        }
        c2 = *(u8 **)(o2 + 0x68);
        f22 = *(f32 *)(o2 + 0xF8);
        if (*(s16 *)(o2 + 0xAA) != 0x1D3E && D_001D5476 != 0) {
            moby_set_class(o2, 0x1D3E);
            *(f32 *)(o2 + 0x2C) = *(f32 *)(*(u8 **)(o2 + 0x24) + 0x24) * 1.5f;
            func_003BE4F0(o2, 5, 0, 0);
            func_003C26C8(o2);
        }
        f12 = *(f32 *)(c2 + 0x10) + *(f32 *)(c2 + 0x8C) * func_00388978(*(f32 *)(c2 + 0x90));
        if (f12 >= f21) {
            f12 = f12 - f21;
        } else if (f12 < 0.0f) {
            f12 = f12 + f21;
        }
        spline_sample(pp, hh, o2 + 0x10, o2 + 0xF0, 0, f12);
        *(f32 *)(c2 + 0x78) = func_00389380(*(f32 *)(c2 + 0x78), *(f32 *)(c2 + 0x7C));
        *(f32 *)(o2 + 0x18) = *(f32 *)(o2 + 0x18) + func_00388978(*(f32 *)(c2 + 0x78));
        f0 = *(f32 *)(c2 + 0x10) + f24;
        *(f32 *)(c2 + 0x10) = f0;
        if (f0 >= f21) {
            *(f32 *)(c2 + 0x10) = f0 - f21;
        }
        *(f32 *)(c2 + 0x90) = func_00389380(*(f32 *)(c2 + 0x90), *(f32 *)(c2 + 0x94));
        if (damage_queue_get(o2, 0x8010000, 0) != 0) {
            if (o2[0x31] != 0) {
                if (D_001D545C_sda_003B8370 == 0x10 && *(s16 *)(o2 + 0xAA) == 0x1C4E) {
                    skill_point_award(0x12);
                    *(s16 *)(c2 + 0xAE) = 5;
                    if (*(s16 *)(c2 + 0xAC) == 0) {
                        *(s16 *)(c2 + 0xAC) = 0x12C;
                    }
                } else {
                    o2[0x31] = 0;
                    *(u16 *)(o2 + 0x34) = *(u16 *)(o2 + 0x34) | 1;
                    *(s32 *)(o2 + 0x98) = 0;
                    *(u128_t *)vA = 0;
                    vA[2] = 0.050000004f;
                    moby_point_local(o2, vB, 0.0f, 0.0f, 0.0f);
                    blast_pieces_spawn_us(o2, vA, vB, 0.0f, 0.0f, 0x23, 8, 5.0f, 0x10, 2.5f, 0.0f, 3.0f, -1, 15.0f, 1, 10, -1, 0, 0x1010001);
                    if (*(s16 *)(o2 + 0xAA) == 0x1C46 || *(s16 *)(o2 + 0xAA) == 0x1C87) {
                        func_0039FE80(0, 0, o2);
                    }
                    if (*(s16 *)(o2 + 0xAA) == 0xB13) {
                        func_0039FE80(1, 0, o2);
                    }
                    func_00388830(vC, o2 + 0xC0, *(f32 *)(c2 + 8) * 0.016666668f * 0.6f);
                    moby_break_apart(o2, 0xFF, vC, 1.3f, 3.0f, 1, 6.0f, 0x23, 3.0f, 6.0f, -1.0f, 0xFF, -1.0f, 0xB4, 0);
                }
            }
        }
        o2[0xA8] = 0xFF;
        next = cur + 1;
        if (*(s16 *)(c2 + 0xAC) != 0) {
            if (*(s16 *)(o2 + 0xAA) == 0x1C4E) {
                for (i = 0; i < *(s16 *)(c2 + 0xAE); i++) {
                    func_003BDA38(o2, i, vA);
                    pv = vA;
                    *(u128_t *)vB = *(u128_t *)vA;
                    vB[3] = 5.0f;
                    if (sphere_in_view(vB, 0, 255.0f) >= 0) {
                        explosion_l01_burst_spawn_us(pv, 2, 0xFF, 0x5A, 0x32, 0.75f);
                    }
                }
                if (func_003883C8(c2 + 0xAC) != 0) {
                    o2[0x31] = 0;
                    *(s32 *)(o2 + 0x98) = 0;
                    *(u16 *)(o2 + 0x34) = *(u16 *)(o2 + 0x34) | 1;
                    f20 = *(f32 *)(o2 + 0x2C) / *(f32 *)(*(u8 **)(o2 + 0x24) + 0x24);
                    func_L01_0032FE90(o2 + 0x10, 0, 0x19, 0, 0x14, 3, 0xA, 2, f20 * 0.15f, 0.0f, 0.0f, 2.0f, 0, 1, 1, 1, 0, 0,
                                      0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF,
                                      0x3064FF, 0);
                    camera_transform_us.f20 = 1.0f;
                    camera_transform_us.f28 = 0x2D;
                    camera_transform_us.f2C = 0;
                    for (i = 0; i < 15; i++) {
                        moby_explosion_bursts(o2, 0.0f, 0.35f, 0.05f, f20, 3, 0xFF, 0);
                    }
                    func_00388830(vC, o2 + 0xC0, *(f32 *)(c2 + 8) * 0.016666668f * 0.6f);
                    moby_break_apart(o2, 0x3FF, vC, 1.3f, 6.0f, 1, 12.0f, 0x23, 3.0f, 6.0f, -1.0f, 0xFF, -1.0f, 0xB4, 0);
                }
            }
        }
        if (o2[0x31] != 0 && ((o2[0x34] ^ 1) & 1) != 0) {
            f12 = -func_003893C8(*(f32 *)(o2 + 0xF8), f22) * 50.0f;
            if (f12 > 0.7853982f) {
                f12 = 0.7853982f;
            }
            if (f12 < -0.7853982f) {
                f12 = -0.7853982f;
            }
            func_003BEBF8((f32 *)(o2 + 0xF0), f12, f23);
            if (*(s16 *)(c2 + 0x82) != 0) {
                rail_group_member_glows_us(o2);
            }
            rail_group_member_blink_us(o2);
        }
        func_003C26C8(o2);
        cur = next;
    }
}
/* localdecomp:end func_L01_003B8370 */
