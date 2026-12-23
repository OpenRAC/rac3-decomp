#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L10_003B64C8 (src/levels/10_zeldrin_starport/L10_003B5B48.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L10_003B4458 */
typedef int u128_t __attribute__((mode(TI)));
typedef union Mo_ { u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; void *p[0x40]; long d[0x20]; u128_t q[0x10]; } Mo;
typedef union Pv_ { u8 b[0x1000]; s8 c[0x1000]; s16 h[0x800]; u16 uh[0x800]; s32 i[0x400]; u32 u[0x400]; f32 f[0x400]; void *p[0x400]; long d[0x200]; u128_t q[0x100]; } Pv;
typedef union G_ { u8 b[0x4000]; s8 c[0x4000]; s16 h[0x2000]; u16 uh[0x2000]; s32 i[0x1000]; u32 u[0x1000]; f32 f[0x1000]; void *p[0x1000]; long d[0x800]; u128_t q[0x400]; } G;
typedef union { f32 f[4]; s32 i[4]; s8 c[16]; u8 b[16]; s16 h[8]; u16 uh[8]; u128_t q; } __attribute__((aligned(16))) U16;
extern s32 *D_L10_0021D240_003B4458[];
extern f32 D_L10_001DE78C_003B4458;
__asm__(".extern D_L10_001DE78C_003B4458, 4");
extern f32 D_L10_001DE794_003B4458;
__asm__(".extern D_L10_001DE794_003B4458, 4");
extern f32 D_L10_001DE798_003B4458;
__asm__(".extern D_L10_001DE798_003B4458, 4");
extern f32 D_L10_001DE79C_003B4458;
__asm__(".extern D_L10_001DE79C_003B4458, 4");
extern s32 func_0037E208(s32, s32);
extern s32 func_003883C8(void *);
extern f32 func_003887C8(void *, void *);
extern f32 func_00388800(void *, void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_003BD360(void *);
extern void func_003BDA38(void *, s32, void *);
extern void func_003BE4F0(u8 *, s32, s32, s32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern void func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern void game_spring(void *, f32, void *, f32, f32, f32);
extern void func_L01_00445208_003B4458(void *, void *, void *, f32, f32, f32);
extern void angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void walker_step_facing_point(void *, void *);
extern void walker_step(void *, void *, f32);
extern void walker_step_in_place(void *);
extern void walker_turn_towards(void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void walker_set_path(void *, void *, s32, s32);
extern s32 walker_jump_step(void *, f32, f32, f32);
extern void spawn_lobbed_projectile(void *, void *, void *, f32);
extern s32 armed_walker_common_update(u8 *);
extern void armed_walker_remove_weapon(void *, s32);
extern void armed_walker_tick(u8 *);
extern void armed_walker_anim_blend(void *, s32, s32, s32);
extern s32 armed_walker_has_line_of_fire(void *);
#include "vu0.h"
void armed_walker_update(Mo *m) {
    U16 sp90;
    U16 spA0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f20_2;
    void *temp_16_3;
    s32 *temp_16_6;
    s32 *temp_17_11;
    s32 *temp_17_3;
    s32 *temp_17_4;
    s32 *temp_17_5;
    s32 *temp_17_6;
    s32 temp_2_10;
    s32 temp_2_3;
    s32 temp_2_5;
    s32 temp_2_6;
    s32 temp_3_2;
    s32 temp_3_3;
    s32 temp_5;
    void *temp_16;
    void *temp_16_10;
    void *temp_16_11;
    void *temp_16_12;
    void *temp_16_13;
    void *temp_16_14;
    void *temp_16_16;
    void *temp_16_17;
    void *temp_16_18;
    void *temp_16_19;
    void *temp_16_22;
    void *temp_16_2;
    void *temp_16_4;
    void *temp_16_5;
    void *temp_16_7;
    void *temp_16_8;
    void *temp_17_2;
    void *temp_17_7;
    void *temp_17_8;
    void *temp_17_9;
    Pv *pv;
    void *temp_2_8;
    void *temp_2_9;
    void *temp_3_4;
    void *temp_4_3;
    void *temp_4_4;
    void *temp_4_5;
    void *temp_4_6;
    void *temp_4_7;
    void *temp_4_8;
    void *temp_4_9;
    void *temp_6;
    void *var_21;
    void *var_21_2;

    pv = m->p[0x68/4];
    if ((pv->i[0x33C/4] != 0) && (m->b[0x20] == 0x1D)) {
        return;
    }
    if (armed_walker_common_update(m->b) != 0) {
        return;
    }
    switch (m->b[0x95]) {
    case 0:
        if (moby_substate_entered(m) != 0) {
            pv->h[0x2D6/2] = func_0037E208(0, 0x1E);
        }
        if (pv->h[0x234/2] == 1) {
                armed_walker_anim_blend(m, 6, 0, 10);
                moby_set_state(m, 9, 2);
                temp_3_2 = pv->i[0x310/4];
                if (temp_3_2 != -1) {
                    moby_set_state(m, 0xC, 2);
                    armed_walker_anim_blend(m, 6, 0, 10);
                    if (pv->i[0x320/4] != 0) {
                        func_003BE4F0(pv->p[0x2DC/4], 9, 0, 10);
                        if (m->b[0x43] != 6) {
                            func_003BE4F0(m->b, 6, 0, 10);
                        }
                        moby_set_state(m, 0x11, -1);
                    }
                } else if (pv->i[0x314/4] != temp_3_2) {
                    moby_set_state(m, 0xD, 2);
                    armed_walker_anim_blend(m, 6, 0, 10);
                    if (pv->i[0x320/4] != 0) {
                        func_003BE4F0(pv->p[0x2DC/4], 9, 0, 10);
                        if (m->b[0x43] != 6) {
                            func_003BE4F0(m->b, 6, 0, 10);
                        }
                        moby_set_state(m, 0xF, -1);
                    }
                }
                if (pv->i[0x328/4] != 0) {
                    moby_set_state(m, 0xE, -1);
                    armed_walker_anim_blend(m, 0xD, 0, 3);
                    func_003BE4F0(pv->p[0x2DC/4], 2, 0, 10);
                    if (pv->i[0x320/4] != 0) {
                        func_003BE4F0(pv->p[0x2DC/4], 9, 0, 10);
                        moby_set_state(m, 0x10, -1);
                    }
                    if (pv->i[0x310/4] != -1) {
                        func_003BE4F0(pv->p[0x2DC/4], 2, 0, 10);
                        moby_set_state(m, 0x10, -1);
                    }
                }
        } else if ((pv->i[0x2D8/4] != 0) && (func_003883C8(pv->b + 0x2D6) != 0)) {
            pv->i[0x2D8/4] = 0;
            if (pv->i[0x2D0/4] < 0x12C) {
                pv->i[0x2D0/4] = func_0037E208(0x1E0, 0x258);
            }
        }
        break;
    case 1:
        if (pv->h[0x234/2] == 1) {
            moby_set_state(m, 9, 2);
        } else if (pv->i[0x2D0/4] == 0) {
            moby_set_state(m, 1, 0);
        }
        break;
    case 2:
        if ((pv->h[0x234/2] != 1) && (m->b[0x20] != 0x10) && (m->b[0x20] != 0xE)) {
            armed_walker_anim_blend(m, 0, 0, 10);
            moby_set_state(m, 2, 1);
            pv->i[0x2D0/4] = func_0037E208(0x244, 0x258);
        }
        break;
    case 3:
        {
            s32 r = enemy_knockback_update(m, pv->b + 0x160);
            if (pv->f[0x30/4] <= 0.0f) {
                armed_walker_remove_weapon(m, 0);
                func_0039FE80(4, 0, m);
                func_L01_0032FE90(m->b + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f, 1, 1, 1, 0, 1, 0, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                func_003BD360(m);
                return;
            }
            if (r & 2) {
                if (pv->h[0x234/2] == 1) {
                    armed_walker_anim_blend(m, 6, 0, 10);
                    moby_set_state(m, 9, 2);
                } else {
                    armed_walker_anim_blend(m, 0, 0, 10);
                    moby_set_state(m, 2, 1);
                    pv->i[0x2D0/4] = func_0037E208(0x244, 0x258);
                }
            }
        }
        break;
    case 5:
        break;
    }
                switch (m->b[0x20]) {                   /* switch 2 */
                case 1:
                    break;
                case 12:                            /* switch 2 */
                    angle_spring(pv->p[0x2DC/4] + 0xF8, m->f[0xF8/4], pv->b + 0x330, 0.002133180154f, 0.0005817764322f, 0.1279908121f, 0);
                    if (moby_state_entered(m) != 0) {
                        pv->i[0x2D8/4] = 0;
                    }
                    if (walker_follow_path_by_index(m, pv->i[0x310/4]) != 0) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    if ((func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) < 10.0f) && ((u16) m->uh[0x96/2] >= 5U) && (pv->i[0x348/4] == 0)) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    break;
                case 17:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        pv->i[0x2D8/4] = 0;
                    }
                    temp_16 = pv->p[0x2DC/4] + 0xF8;
                    { f32 ang = func_00388A28(pv->f[0x220/4] - m->f[0x10/4], pv->f[0x224/4] - m->f[0x14/4]); angle_spring(temp_16, ang, pv->b + 0x330, 0.002133180154f, 0.0005817764322f, 0.1279908121f, 0); }
                    if (walker_follow_path_by_index(m, pv->i[0x310/4]) != 0) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    if (func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) < 8.0f) {
                        if ((u16) m->uh[0x96/2] >= 5U) {
                            armed_walker_anim_blend(m, 9, 0, 10);
                            moby_set_state(m, 0x1B, 2);
                        }
                    }
                    if ((m->uh[0x96/2] >= 0x5BU) && (armed_walker_has_line_of_fire(m) != 0)) {
                        func_003BE4F0(pv->p[0x2DC/4], 0xA, 0, 6);
                        moby_set_state(m, 0x13, -1);
                    }
                    break;
                case 19:                            /* switch 2 */
                    temp_16_2 = pv->p[0x2DC/4] + 0xF8;
                    { f32 ang = func_00388A28(pv->f[0x220/4] - m->f[0x10/4], pv->f[0x224/4] - m->f[0x14/4]); angle_spring(temp_16_2, ang, pv->b + 0x330, 0.002133180154f, 0.0005817764322f, 0.1279908121f, 0); }
                    if (((G *)(pv->p[0x2DC/4]))->b[0x60] & 2) {
                        moby_set_state(m, 0x11, 2);
                        func_003BE4F0(pv->p[0x2DC/4], 9, 0, 6);
                    }
                    if ((walker_follow_path_by_index(m, pv->i[0x310/4]) != 0) && (m->b[0x43] != 9)) {
                        func_003BE4F0(m->b, 9, 0, 10);
                    }
                    if (anim_frame_reached_us(pv->p[0x2DC/4], 0.5f) != 0) {
                        temp_4_3 = pv->p[0x2DC/4];
                        if (((G *)temp_4_3)->b[0x42] == 0xA) {
                            func_003BDA38(temp_4_3, 0, &sp90);
                            if (fabs_asm(m->f[0x18/4] - pv->f[0x228/4]) < 2.0f) {
                                u8 *src = pv->p[0x2DC/4] + 0xC0; U16 *dst = &spA0;
                                func_00388830(dst, src, (func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) / 1.3f) * 0.01666666754f);
                            } else {
                                u8 *src = pv->p[0x2DC/4] + 0xC0; U16 *dst = &spA0;
                                func_00388830(dst, src, (func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) / 1.3f) * 0.01666666754f);
                            }
                            spA0.f[2] = ballistic_launch_vz(&sp90, pv->b + 0x220, 0, func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) * 0.01666666754f, -0.003055555746f);
                            spawn_lobbed_projectile(&sp90, &spA0, m, 5.0f);
                        }
                    }
                    break;
                case 14:                            /* switch 2 */
                    temp_17_2 = m->b + 0x10;
                    temp_16_3 = (u8 *)D_L10_0021D240_003B4458[pv->i[0x314/4]] + 0x10;
                    func_L01_00445208_003B4458(temp_17_2, temp_16_3, pv->b + 0x2E8, 0.002222222276f, 0.009999999776f, 0.06666667014f);
                    if (func_003887C8(temp_17_2, temp_16_3) < 0.25f) {
                        if (pv->i[0x32C/4] == 0) {
                            armed_walker_anim_blend(m, 0xE, 0, 10);
                            moby_set_state(m, 8, -1);
                            pv->i[0x334/4] = 0;
                        } else {
                            func_003BE4F0(pv->p[0x2DC/4], 9, 0, 10);
                            moby_set_state(m, 0x1B, -1);
                        }
                    }
                    break;
                case 16:                            /* switch 2 */
                    temp_16_4 = m->b + 0x10;
                    temp_17_3 = D_L10_0021D240_003B4458[pv->i[0x310/4]];
                    func_L01_00445208_003B4458(temp_16_4, (u8 *)temp_17_3 + ((pv->i[0x334/4] * 0x10) + 0x10), pv->b + 0x2E8, 0.002222222276f, 0.009999999776f, 0.06666667014f);
                    if (func_003887C8(temp_16_4, (u8 *)temp_17_3 + ((pv->i[0x334/4] * 0x10) + 0x10)) < 0.25f) {
                        temp_2_3 = pv->i[0x334/4] + 1;
                        pv->i[0x334/4] = temp_2_3;
                        if (temp_2_3 >= *temp_17_3) {
                            if (pv->i[0x32C/4] == 0) {
                                armed_walker_anim_blend(m, 0xE, 0, 10);
                                moby_set_state(m, 8, -1);
                                pv->i[0x334/4] = 0;
                            } else {
                                func_003BE4F0(pv->p[0x2DC/4], 9, 0, 10);
                                moby_set_state(m, 0x1B, -1);
                            }
                        }
                    }
                    if (((u16) m->uh[0x96/2] >= 0x5BU) && (armed_walker_has_line_of_fire(m) != 0) && (((G *)(pv->p[0x2DC/4]))->b[0x42] == 9)) {
                        moby_set_state(m, 0x14, -1);
                        func_003BE4F0(pv->p[0x2DC/4], 0xA, 0, 4);
                    }
                    break;
                case 20:                            /* switch 2 */
                    temp_16_5 = m->b + 0x10;
                    temp_17_4 = D_L10_0021D240_003B4458[pv->i[0x310/4]];
                    var_21_2 = temp_16_5;
                    func_L01_00445208_003B4458(temp_16_5, (u8 *)temp_17_4 + ((pv->i[0x334/4] * 0x10) + 0x10), pv->b + 0x2E8, 0.002222222276f, 0.009999999776f, 0.06666667014f);
                    if (func_003887C8(temp_16_5, (u8 *)temp_17_4 + ((pv->i[0x334/4] * 0x10) + 0x10)) < 0.25f) {
                        temp_2_10 = pv->i[0x334/4] + 1;
                        pv->i[0x334/4] = temp_2_10;
                        temp_3_3 = *temp_17_4;
                        if (temp_2_10 >= temp_3_3) {
                            pv->i[0x334/4] = (s32) (temp_3_3 - 1);
                        }
                    }
                    if (anim_frame_reached_us(pv->p[0x2DC/4], 0.5f) != 0) {
                        temp_4_4 = pv->p[0x2DC/4];
                        if (((G *)temp_4_4)->b[0x42] == 0xA) {
                            func_003BDA38(temp_4_4, 0, &sp90);
                            if (fabs_asm(m->f[0x18/4] - pv->f[0x228/4]) < 2.0f) {
                                u8 *src = pv->p[0x2DC/4] + 0xC0; U16 *dst = &spA0;
                                func_00388830(dst, src, (func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) / 1.3f) * 0.01666666754f);
                            } else {
                                u8 *src = pv->p[0x2DC/4] + 0xC0; U16 *dst = &spA0;
                                func_00388830(dst, src, (func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) / 1.3f) * 0.01666666754f);
                            }
                            spA0.f[2] = ballistic_launch_vz(&sp90, pv->b + 0x220, 0, func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) * 0.01666666754f, -0.003055555746f);
                            spawn_lobbed_projectile(&sp90, &spA0, m, 5.0f);
                        }
                    }
                    if (((G *)(pv->p[0x2DC/4]))->b[0x60] & 2) {
                        moby_set_state(m, 0x10, 2);
                        func_003BE4F0(pv->p[0x2DC/4], 9, 0, 6);
                    }
                    break;
                case 24:                            /* switch 2 */
                    pv->i[0xA8/4] = (s32) (pv->i[0xA8/4] | 4);
                    temp_16_6 = D_L10_0021D240_003B4458[pv->i[0x314/4]];
                    temp_6 = (u8 *)temp_16_6 + (pv->i[0x334/4] * 0x10);
                    game_spring(m->b + 0x18, ((G *)temp_6)->f[0x18/4], pv->b + 0x2E8, 0.002222222276f, 0.009999999776f, 0.06666667014f);
                    if (walker_follow_path_by_index(m, pv->i[0x314/4]) != 0) {
                        temp_2_5 = pv->i[0x334/4] + 1;
                        pv->i[0x334/4] = temp_2_5;
                        if (temp_2_5 >= *temp_16_6) {
                            func_003BE4F0(pv->p[0x2DC/4], 9, 0, 10);
                            moby_set_state(m, 0x1B, -1);
                        }
                    }
                    break;
                case 25:                            /* switch 2 */
                    game_spring(m->b + 0x18, ((G *)((u8 *)D_L10_0021D240_003B4458[pv->i[0x314/4]] + (pv->i[0x334/4] << 4)))->f[0x18/4], pv->b + 0x2E8, 0.002222222276f, 0.009999999776f, 0.06666667014f);
                    pv->i[0xA8/4] = (s32) (pv->i[0xA8/4] | 4);
                    if (walker_follow_path_by_index(m, pv->i[0x314/4]) != 0) {
                        temp_16_7 = m->b + 0x10;
                        temp_17_5 = D_L10_0021D240_003B4458[pv->i[0x314/4]];
                        temp_f20 = func_00388800(temp_16_7, (u8 *)temp_17_5 + 0x10);
                        if (func_00388800(temp_16_7, (u8 *)temp_17_5 + (*temp_17_5 * 0x10)) < temp_f20) {
                            walker_set_path(m, D_L10_0021D240_003B4458[pv->i[0x314/4]], 0, *temp_17_5 - 1);
                        } else {
                            walker_set_path(m, D_L10_0021D240_003B4458[pv->i[0x314/4]], *temp_17_5 - 1, 0);
                        }
                    }
                    if (((u16) m->uh[0x96/2] >= 0x5BU) && (armed_walker_has_line_of_fire(m) != 0)) {
                        moby_set_state(m, 0x1A, -1);
                        func_003BE4F0(pv->p[0x2DC/4], 0xA, 0, 4);
                    }
                    break;
                case 26:                            /* switch 2 */
                    pv->i[0xA8/4] = (s32) (pv->i[0xA8/4] | 4);
                    temp_17_6 = D_L10_0021D240_003B4458[pv->i[0x314/4]];
                    temp_16_8 = m->b + 0x10;
                    var_21_2 = temp_16_8;
                    func_L01_00445208_003B4458(temp_16_8, (u8 *)temp_17_6 + ((pv->i[0x334/4] * 0x10) + 0x10), pv->b + 0x2E8, 0.002222222276f, 0.009999999776f, 0.06666667014f);
                    if (func_003887C8(temp_16_8, (u8 *)temp_17_6 + ((pv->i[0x334/4] * 0x10) + 0x10)) < 0.25f) {
                        temp_2_6 = pv->i[0x334/4] + 1;
                        pv->i[0x334/4] = temp_2_6;
                        temp_5 = *temp_17_6;
                        if (temp_2_6 >= temp_5) {
                            pv->i[0x334/4] = (s32) (temp_5 - 1);
                        }
                    }
                    if (anim_frame_reached_us(pv->p[0x2DC/4], 0.5f) != 0) {
                        temp_4_5 = pv->p[0x2DC/4];
                        if (((G *)temp_4_5)->b[0x42] == 0xA) {
                            func_003BDA38(temp_4_5, 0, &sp90);
                            if (fabs_asm(m->f[0x18/4] - pv->f[0x228/4]) < 2.0f) {
                                u8 *src = pv->p[0x2DC/4] + 0xC0; U16 *dst = &spA0;
                                func_00388830(dst, src, (func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) / 1.3f) * 0.01666666754f);
                            } else {
                                u8 *src = pv->p[0x2DC/4] + 0xC0; U16 *dst = &spA0;
                                func_00388830(dst, src, (func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) / 1.3f) * 0.01666666754f);
                            }
                            spA0.f[2] = ballistic_launch_vz(&sp90, pv->b + 0x220, 0, func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) * 0.01666666754f, -0.003055555746f);
                            spawn_lobbed_projectile(&sp90, &spA0, m, 5.0f);
                        }
                    }
                    if (((G *)(pv->p[0x2DC/4]))->b[0x60] & 2) {
                        moby_set_state(m, 0x10, 2);
                        func_003BE4F0(pv->p[0x2DC/4], 9, 0, 6);
                    }
                    break;
                case 3:                             /* switch 2 */
                    if (m->b[0x60] & 2) {
                        pv->i[0x338/4] = 1;
                        if (pv->i[0x314/4] != -1) {
                            moby_set_state(m, 0x18, -1);
                            armed_walker_anim_blend(m, 0xD, 0, 6);
                            pv->i[0x334/4] = 1;
                        }
                    }
                    break;
                case 8:                             /* switch 2 */
                    if (anim_frame_reached_us(m, 8.0f) != 0) {
                        pv->i[0x338/4] = 0;
                        moby_set_state(m, 0x1B, -1);
                        armed_walker_anim_blend(m, 9, 0, 10);
                    }
                    if (moby_anim_frame_number(m) > 4.0f) {
                        temp_f0 = func_003BE7F0((m->b + 0x10), 0, 0, 0.5f);
                        sp90.q = m->q[0x10/16];
                        sp90.f[2] = temp_f0;
                        func_L01_00445208_003B4458((m->b + 0x10), &sp90, pv->b + 0x2E8, 0.004999999888f, 0.007222222164f, 0.2333333492f);
                    }
                    break;
                case 13:                            /* switch 2 */
                    angle_spring(pv->p[0x2DC/4] + 0xF8, m->f[0xF8/4], pv->b + 0x330, 0.002133180154f, 0.0005817764322f, 0.1279908121f, 0);
                    if (moby_state_entered(m) != 0) {
                        pv->i[0x2D8/4] = 0;
                    }
                    temp_17_7 = m->b + 0x10;
                    temp_16_10 = (u8 *)D_L10_0021D240_003B4458[pv->i[0x314/4]] + 0x10;
                    walker_step_facing_point(m, temp_16_10);
                    if (func_00388800(temp_17_7, temp_16_10) < 0.5f) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    if ((func_00388800(temp_17_7, ((G *)pv->p[0x230/4])->b + 0x10) < 10.0f) && ((u16) m->uh[0x96/2] >= 5U)) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    break;
                case 15:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        pv->i[0x2D8/4] = 0;
                    }
                    temp_17_8 = m->b + 0x10;
                    temp_16_11 = pv->p[0x2DC/4] + 0xF8;
                    { f32 ang = func_00388A28(pv->f[0x220/4] - m->f[0x10/4], pv->f[0x224/4] - m->f[0x14/4]); angle_spring(temp_16_11, ang, pv->b + 0x330, 0.002133180154f, 0.0005817764322f, 0.1279908121f, 0); }
                    temp_16_12 = (u8 *)D_L10_0021D240_003B4458[pv->i[0x314/4]] + 0x10;
                    walker_step_facing_point(m, temp_16_12);
                    if (func_00388800(temp_17_8, temp_16_12) < 0.5f) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    if (func_00388800(temp_17_8, ((G *)pv->p[0x230/4])->b + 0x10) < 8.0f) {
                        if ((u16) m->uh[0x96/2] >= 5U) {
                            armed_walker_anim_blend(m, 9, 0, 10);
                            moby_set_state(m, 0x1B, 2);
                        }
                    }
                    if ((m->uh[0x96/2] >= 0x5BU) && (armed_walker_has_line_of_fire(m) != 0)) {
                        func_003BE4F0(pv->p[0x2DC/4], 0xA, 0, 6);
                        moby_set_state(m, 0x12, -1);
                    }
                    break;
                case 18:                            /* switch 2 */
                    temp_16_13 = pv->p[0x2DC/4] + 0xF8;
                    { f32 ang = func_00388A28(pv->f[0x220/4] - m->f[0x10/4], pv->f[0x224/4] - m->f[0x14/4]); angle_spring(temp_16_13, ang, pv->b + 0x330, 0.002133180154f, 0.0005817764322f, 0.1279908121f, 0); }
                    if (((G *)(pv->p[0x2DC/4]))->b[0x60] & 2) {
                        moby_set_state(m, 0xF, 2);
                        func_003BE4F0(pv->p[0x2DC/4], 9, 0, 6);
                    }
                    temp_17_9 = m->b + 0x10;
                    var_21 = temp_17_9;
                    temp_16_14 = (u8 *)D_L10_0021D240_003B4458[pv->i[0x314/4]] + 0x10;
                    walker_step_facing_point(m, temp_16_14);
                    if ((func_00388800(temp_17_9, temp_16_14) < 0.5f) && (m->b[0x43] != 9)) {
                        func_003BE4F0(m->b, 9, 0, 10);
                    }
                    if (anim_frame_reached_us(pv->p[0x2DC/4], 0.5f) != 0) {
                        temp_4_6 = pv->p[0x2DC/4];
                        if (((G *)temp_4_6)->b[0x42] == 0xA) {
                            func_003BDA38(temp_4_6, 0, &sp90);
                            if (fabs_asm(m->f[0x18/4] - pv->f[0x228/4]) < 2.0f) {
                                u8 *src = pv->p[0x2DC/4] + 0xC0; U16 *dst = &spA0;
                                func_00388830(dst, src, (func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) / 1.3f) * 0.01666666754f);
                            } else {
                                u8 *src = pv->p[0x2DC/4] + 0xC0; U16 *dst = &spA0;
                                func_00388830(dst, src, (func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) / 1.3f) * 0.01666666754f);
                            }
                            spA0.f[2] = ballistic_launch_vz(&sp90, pv->b + 0x220, 0, func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) * 0.01666666754f, -0.003055555746f);
                            spawn_lobbed_projectile(&sp90, &spA0, m, 5.0f);
                        }
                    }
                    break;
                case 21:                            /* switch 2 */
                    angle_spring(pv->p[0x2DC/4] + 0xF8, m->f[0xF8/4], pv->b + 0x330, 0.002133180154f, 0.0005817764322f, 0.1279908121f, 0);
                    if (moby_state_entered(m) != 0) {
                        pv->i[0x2D8/4] = 0;
                    }
                    func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10);
                    if (walker_follow_path_by_index(m, pv->i[0x314/4]) != 0) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    break;
                case 22:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        pv->i[0x2D8/4] = 0;
                    }
                    temp_16_16 = pv->p[0x2DC/4] + 0xF8;
                    { f32 ang = func_00388A28(pv->f[0x220/4] - m->f[0x10/4], pv->f[0x224/4] - m->f[0x14/4]); angle_spring(temp_16_16, ang, pv->b + 0x330, 0.002133180154f, 0.0005817764322f, 0.1279908121f, 0); }
                    if (walker_follow_path_by_index(m, pv->i[0x314/4]) != 0) {
                        armed_walker_anim_blend(m, 9, 0, 10);
                        moby_set_state(m, 0x1B, 2);
                    }
                    if (((u16) m->uh[0x96/2] >= 0x5BU) && (armed_walker_has_line_of_fire(m) != 0)) {
                        func_003BE4F0(pv->p[0x2DC/4], 0xA, 0, 6);
                        moby_set_state(m, 0x17, -1);
                    }
                    break;
                case 23:                            /* switch 2 */
                    temp_16_17 = pv->p[0x2DC/4] + 0xF8;
                    { f32 ang = func_00388A28(pv->f[0x220/4] - m->f[0x10/4], pv->f[0x224/4] - m->f[0x14/4]); angle_spring(temp_16_17, ang, pv->b + 0x330, 0.002133180154f, 0.0005817764322f, 0.1279908121f, 0); }
                    if (((G *)(pv->p[0x2DC/4]))->b[0x60] & 2) {
                        moby_set_state(m, 0x16, 2);
                        func_003BE4F0(pv->p[0x2DC/4], 9, 0, 6);
                    }
                    if ((walker_follow_path_by_index(m, pv->i[0x314/4]) != 0) && (m->b[0x43] != 9)) {
                        func_003BE4F0(m->b, 9, 0, 10);
                    }
                    if (anim_frame_reached_us(pv->p[0x2DC/4], 0.5f) != 0) {
                        temp_4_7 = pv->p[0x2DC/4];
                        if (((G *)temp_4_7)->b[0x42] == 0xA) {
                            func_003BDA38(temp_4_7, 0, &sp90);
                            if (fabs_asm(m->f[0x18/4] - pv->f[0x228/4]) < 2.0f) {
                                u8 *src = pv->p[0x2DC/4] + 0xC0; U16 *dst = &spA0;
                                func_00388830(dst, src, (func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) / 1.3f) * 0.01666666754f);
                            } else {
                                u8 *src = pv->p[0x2DC/4] + 0xC0; U16 *dst = &spA0;
                                func_00388830(dst, src, (func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) / 1.3f) * 0.01666666754f);
                            }
                            spA0.f[2] = ballistic_launch_vz(&sp90, pv->b + 0x220, 0, func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) * 0.01666666754f, -0.003055555746f);
                            spawn_lobbed_projectile(&sp90, &spA0, m, 5.0f);
                        }
                    }
                    break;
                case 27:                            /* switch 2 */
                    temp_16_18 = pv->p[0x2DC/4] + 0xF8;
                    { f32 ang = func_00388A28(pv->f[0x220/4] - m->f[0x10/4], pv->f[0x224/4] - m->f[0x14/4]); angle_spring(temp_16_18, ang, pv->b + 0x330, 0.00349065871f, 0.00349065871f, 0.209439531f, 0); }
                    if (((u16) m->uh[0x96/2] >= 0x5BU) && (armed_walker_has_line_of_fire(m) != 0)) {
                        if (m->b[0x42] == 0xD) {
                            func_003BE4F0(pv->p[0x2DC/4], 0xA, 0, 10);
                            moby_set_state(m, 0xA, -1);
                        } else {
                            armed_walker_anim_blend(m, 0xA, 0, 10);
                            moby_set_state(m, 0xA, -1);
                        }
                    }
                    break;
                case 9:                             /* switch 2 */
                    armed_walker_anim_blend(m, 6, 0, 10);
                    angle_spring(pv->p[0x2DC/4] + 0xF8, m->f[0xF8/4], pv->b + 0x330, 0.002133180154f, 0.0005817764322f, 0.1279908121f, 0);
                    walker_step_facing_point(m, pv->b + 0x220);
                    if (((func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) < 14.0f) || (fabs_asm(m->f[0x18/4] - pv->f[0x228/4]) > 3.0f)) && (func_00389468(m->f[0xF8/4], func_00388A28(pv->f[0x220/4] - m->f[0x10/4], pv->f[0x224/4] - m->f[0x14/4])) < 0.5235988f)) {
                        armed_walker_anim_blend(m, 0xA, 0, 10);
                        moby_set_state(m, 0xA, -1);
                    }
                    break;
                case 10:                            /* switch 2 */
                    temp_16_19 = pv->p[0x2DC/4] + 0xF8;
                    { f32 ang = func_00388A28(pv->f[0x220/4] - m->f[0x10/4], pv->f[0x224/4] - m->f[0x14/4]); angle_spring(temp_16_19, ang, pv->b + 0x330, 0.00349065871f, 0.00349065871f, 0.209439531f, 0); }
                    if (anim_frame_reached_us(pv->p[0x2DC/4], 5.0f) != 0) {
                        func_003BDA38(pv->p[0x2DC/4], 0, &sp90);
                        if (fabs_asm(m->f[0x18/4] - pv->f[0x228/4]) < 2.0f) {
                            u8 *src = pv->p[0x2DC/4] + 0xC0; U16 *dst = &spA0;
                            func_00388830(dst, src, (func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) / 1.3f) * 0.01666666754f);
                        } else {
                            u8 *src = pv->p[0x2DC/4] + 0xC0; U16 *dst = &spA0;
                            func_00388830(dst, src, (func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) / 1.3f) * 0.01666666754f);
                        }
                        spA0.f[2] = ballistic_launch_vz(&sp90, pv->b + 0x220, 0, func_00388800(m->b + 0x10, ((G *)pv->p[0x230/4])->b + 0x10) * 0.01666666754f, -0.003055555746f);
                        spawn_lobbed_projectile(&sp90, &spA0, m, 5.0f);
                    }
                    temp_4_8 = pv->p[0x2DC/4];
                    if (((G *)temp_4_8)->b[0x60] & 2) {
                        if (pv->i[0x32C/4] == 0) {
                            armed_walker_anim_blend(m, 9, 0, 10);
                            moby_set_state(m, 0x1B, 2);
                        } else {
                            func_003BE4F0(temp_4_8, 9, 0, 10);
                            moby_set_state(m, 0x1B, 2);
                        }
                        if (pv->i[0x314/4] != -1) {
                            temp_16_22 = m->b + 0x10;
                            moby_set_state(m, 0x15, -1);
                            armed_walker_anim_blend(m, 6, 0, 10);
                            temp_17_11 = D_L10_0021D240_003B4458[pv->i[0x314/4]];
                            temp_f20_2 = func_00388800(temp_16_22, (u8 *)temp_17_11 + 0x10);
                            if (func_00388800(temp_16_22, (u8 *)temp_17_11 + (*temp_17_11 * 0x10)) < temp_f20_2) {
                                walker_set_path(m, D_L10_0021D240_003B4458[pv->i[0x314/4]], 0, *temp_17_11 - 1);
                            } else {
                                walker_set_path(m, D_L10_0021D240_003B4458[pv->i[0x314/4]], *temp_17_11 - 1, 0);
                            }
                            if (pv->i[0x324/4] != 0) {
                                func_003BE4F0(pv->p[0x2DC/4], 9, 0, 10);
                                moby_set_state(m, 0x16, -1);
                            }
                            if (pv->i[0x32C/4] != 0) {
                                if (pv->i[0x338/4] == 0) {
                                    moby_set_state(m, 3, -1);
                                    armed_walker_anim_blend(m, 0xC, 0, 6);
                                    pv->i[0x334/4] = 1;
                                } else {
                                    moby_set_state(m, 0x18, -1);
                                    armed_walker_anim_blend(m, 0xD, 0, 6);
                                    pv->i[0x334/4] = 1;
                                }
                            }
                        }
                    }
                    break;
                case 30:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        pv->f[0x1B8/4] = 2.0f;
                        pv->f[0x1BC/4] = 2.0f;
                    }
                    temp_f1 = pv->f[0x2F8/4];
                    if (temp_f1 < 1.0f) {
                        temp_f0_2 = temp_f1 + D_L10_001DE78C_003B4458;
                        pv->f[0x2F8/4] = temp_f0_2;
                        if (temp_f0_2 > 1.0f) {
                            pv->f[0x2F8/4] = 1.0f;
                        }
                        m->f[0x2C/4] = (f32) (((G *)(m->p[0x24/4]))->f[0x24/4] * pv->f[0x2F8/4]);
                        temp_3_4 = pv->p[0x2DC/4];
                        ((G *)temp_3_4)->f[0x2C/4] = (f32) (((G *)(((G *)temp_3_4)->p[0x24/4]))->f[0x24/4] * pv->f[0x2F8/4]);
                    }
                    temp_2_8 = pv->p[0x2F4/4];
                    if (temp_2_8 != 0) {
                        ((G *)temp_2_8)->i[0x98/4] = 0;
                    }
                    if (walker_jump_step(m, D_L10_001DE794_003B4458, D_L10_001DE798_003B4458, D_L10_001DE79C_003B4458) != 0) {
                        m->f[0x48/4] = 1.0f;
                        ((G *)(pv->p[0x2DC/4]))->f[0x48/4] = 1.0f;
                        walker_step_in_place(m);
                        pv->f[0x1BC/4] = 0.75f;
                        pv->f[0x1B8/4] = 0.2f;
                        if (pv->i[0x2F0/4] != 0) {
                            moby_set_state(m, 0x1F, 5);
                            armed_walker_anim_blend(m, 4, 0, 10);
                        } else {
                            moby_set_state(m, 1, 0);
                            armed_walker_anim_blend(m, 0, 0, 10);
                        }
                    } else {
                        temp_2_9 = pv->p[0x2DC/4];
                        if (temp_2_9 != 0) {
                            ((G *)temp_2_9)->f[0x48/4] = (f32) m->f[0x48/4];
                        }
                    }
                    temp_4_9 = pv->p[0x2F4/4];
                    if (temp_4_9 != 0) {
                        ((G *)temp_4_9)->i[0x98/4] = (s32) ((G *)(((G *)temp_4_9)->p[0x24/4]))->i[0x10/4];
                    }
                    break;
                case 31:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        walker_set_params(m, 0.004444444552f, 0.05000000447f, 0.00698131742f, 0.209439531f);
                    }
                    if (func_00388800(m->b + 0x10, (pv->b + 0x300)) > 0.5f) {
                        walker_step_facing_point(m, (pv->b + 0x300));
                    } else {
                        walker_step(m, (pv->b + 0x300), pv->f[0x2FC/4]);
                    }
                    if (pv->h[0x234/2] == 1) {
                        walker_set_params(m, 0.004444444552f, 0.1000000089f, 0.00698131742f, 0.209439531f);
                        moby_set_state(m, 2, 1);
                        armed_walker_anim_blend(m, 0, 0, 10);
                        pv->i[0x2D0/4] = func_0037E208(0x244, 0x258);
                    } else if (func_00388800(m->b + 0x10, (pv->b + 0x300)) <= pv->f[0xA4/4]) {
                        if (pv->f[0xA0/4] < fabs_asm(func_00389468(m->f[0xF8/4], pv->f[0x2FC/4]))) {
                            walker_turn_towards(m, pv->f[0x2FC/4]);
                        } else {
                            walker_set_params(m, 0.004444444552f, 0.1000000089f, 0.00698131742f, 0.209439531f);
                            moby_set_state(m, 1, 0);
                            armed_walker_anim_blend(m, 0, 0, 10);
                        }
                    }
                    break;
                }
            armed_walker_tick(m->b);
}
/* localdecomp:end func_L10_003B4458 */
