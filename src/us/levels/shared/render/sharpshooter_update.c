#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L05_0035B3F0 (src/levels/shared/L05_0035B308.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_0035A2B8 */
extern u8 *D_L05_001EA758_0035A2B8[];
extern u8 *D_L05_001DFD00_0035A2B8;
extern u8 *D_L05_0021EE00_0035A2B8[];
extern u8 D_L05_001D66B0_0035A2B8[8];
extern f32 D_L05_001DD760_0035A2B8;
__asm__(".extern D_L05_001DD760_0035A2B8, 4");
extern f32 D_L05_001DD764_0035A2B8;
__asm__(".extern D_L05_001DD764_0035A2B8, 4");
extern f32 D_L05_001DD768_0035A2B8;
__asm__(".extern D_L05_001DD768_0035A2B8, 4");
extern f32 D_L05_001DD76C_0035A2B8;
__asm__(".extern D_L05_001DD76C_0035A2B8, 4");
extern f32 D_L05_001DD770_0035A2B8;
__asm__(".extern D_L05_001DD770_0035A2B8, 4");
extern f32 D_L05_001DD774_0035A2B8;
__asm__(".extern D_L05_001DD774_0035A2B8, 4");
extern f32 D_L05_001DD778_0035A2B8;
__asm__(".extern D_L05_001DD778_0035A2B8, 4");
extern f32 D_L05_001DD77C_0035A2B8;
__asm__(".extern D_L05_001DD77C_0035A2B8, 4");
extern s32 D_L05_001DD784_0035A2B8;
__asm__(".extern D_L05_001DD784_0035A2B8, 4");
extern s32 D_L05_001DD788_0035A2B8;
__asm__(".extern D_L05_001DD788_0035A2B8, 4");
extern f32 D_L05_001DD7E0_0035A2B8;
__asm__(".extern D_L05_001DD7E0_0035A2B8, 4");
extern s32 sharpshooter_update_common(u8 *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 func_00388800(void *, void *);
extern void triple_beam_pick_far_cuboid(void *);
extern s32 func_L01_00451078_0035A2B8(void *, void *);
extern void sharpshooter_remove(u8 *);
extern void death_list_add(void *, s32, s32);
extern void func_003BD360(u8 *);
extern s32 func_0037E208(s32, s32);
extern s32 func_L01_00452EC8_0035A2B8(void *);
extern f32 func_L01_00436500_0035A2B8(void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388A28(f32, f32);
extern void func_L01_00458A08_0035A2B8(void *, f32);
extern void func_003BEC60(void *, void *, f32, f32, f32, f32);
extern void walker_move_by(void *, void *);
extern void func_L01_00458A70_0035A2B8(void *, f32, f32, f32, f32);
extern s32 walker_follow_path(void *, void *);
extern void func_L01_00458E48_0035A2B8(void *, void *, s32, s32);
extern void find_open_move_point(void *, f32);
extern void triple_beam_accept_clear_goal(void *);
extern void func_L01_00457440_0035A2B8(void *, void *);
extern s32 probe_ledge_ahead(void *);
extern s32 triple_beam_target_visible(void *);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void walker_step_in_place_yaw(void *, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern void func_003BD9A0(void *, s32, void *);
extern void func_003888F0(void *, void *, void *);
extern void sharpshooter_fire(void *, void *, void *, f32);
extern f32 func_0037E250(f32, f32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void func_003BDA38(s32, s32, void *);
extern s32 func_0037E1D8(s32);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern u8 *spawn_lobbed_projectile(void *, void *, void *, f32);
extern void ball_damage_pushed_at_joint(void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 func_003887A0(void *);
extern void sharpshooter_frame_end(u8 *);
extern void func_00388398(void *);
extern s32 func_00388398_0035A2B8(void *);
extern s32 func_003883C8_0035A2B8(void *);

typedef struct {
    u8 pad0[0x340];
    u8 *pts[16]; /* 0x340: the points state 5 picks the nearest of; their count is at 0x380 */
    u8 pad380[0x40];
    s32 ids[5]; /* 0x3C0: indexed by the s32 at 0x3D4 in state 12 */
} SharpshooterPointLists;

void sharpshooter_update_us(u8 *o) {
    u8 *v = *(u8 **)(o + 0x68);
    vu0_v4 p;
    vu0_v4 t;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 m[4];
    f32 fr;
    s32 r;
    s32 i;
    u8 *e;
    u8 *pos;

    if (sharpshooter_update_common(o) != 0) {
        return;
    }
    pos = o + 0x10;
    p = *(vu0_v4 *)pos;
    switch (o[0x95]) {
    case 0:
        if (*(s16 *)(v + 0x234) == 1) {
            if (o[0x43] != 4) {
                func_003BE4F0(o, 4, 0, 10);
            }
            moby_set_state(o, 6, 2);
            if (*(s32 *)(v + 0x3C0) != -1) {
                triple_beam_pick_far_cuboid(o);
                moby_set_state(o, 0xC, -1);
            }
        } else if (*(s32 *)(v + 0x2D8) != 0) {
            if (func_003883C8_0035A2B8(v + 0x2D6) != 0) {
                moby_set_state(o, 4, 1);
            }
        }
        break;
    case 1:
        if (*(s16 *)(v + 0x234) == 1) {
            moby_set_state(o, 8, 2);
        } else if (*(s32 *)(v + 0x2D0) == 0) {
            moby_set_state(o, 1, 0);
        }
        break;
    case 2:
        if (*(s16 *)(v + 0x234) != 1) {
            moby_set_state(o, 4, 1);
        }
        break;
    case 3:
        r = func_L01_00451078_0035A2B8(o, v + 0x160);
        if (r & 1) {
            sharpshooter_remove(o);
            death_list_add(o, 0, 0);
            func_003BD360(o);
            return;
        }
        if (r & 2) {
            if (*(s16 *)(v + 0x234) == 1) {
                moby_set_state(o, 8, 2);
                if (func_00388800(o + 0x10, *(u8 **)(v + 0x230) + 0x10) < 2.0f) {
                    if (o[0x43] != 9) {
                        func_003BE4F0(o, 9, 5, 3);
                    }
                    moby_set_state(o, 0xB, -1);
                }
            } else {
                moby_set_state(o, 4, 1);
                *(s32 *)(v + 0x2D0) = func_0037E208(0x244, 0x258);
            }
        }
        break;
    }

    switch (o[0x20]) {
    case 1:
        if (func_L01_00452EC8_0035A2B8(o) != 0 && o[0x43] != 0) {
            func_003BE4F0(o, 0, 0, 10);
        }
        break;
    case 4:
        if (func_L01_00452EC8_0035A2B8(o) != 0) {
            if (o[0x43] != 0) {
                func_003BE4F0(o, 0, 0, 10);
            }
            *(s32 *)(v + 0x2D8) = 0;
            if (*(s32 *)(v + 0x2D0) < 300) {
                *(s32 *)(v + 0x2D0) = func_0037E208(0x1E0, 0x258);
            }
        }
        break;
    case 14:
        if (func_L01_00452EC8_0035A2B8(o) != 0) {
            *(f32 *)(v + 0x3B8) = *(f32 *)(o + 0x18);
        }
        if (o[0x42] == 2) {
            f32 fr = func_L01_00436500_0035A2B8(o);
            if (7.0f < fr && fr < 19.0f) {
                func_00388830(&b, o + 0xC0, 0.125f);
                vec_add_ba(&t, o + 0x10, &b);
                func_L01_00458A08_0035A2B8(o, func_00388A28(*(f32 *)(v + 0x220) - *(f32 *)(o + 0x10),
                                                   *(f32 *)(v + 0x224) - *(f32 *)(o + 0x14)));
            }
            if (7.0f < fr && fr < 13.0f) {
                if (*(f32 *)(v + 0x3AC) < *(f32 *)(v + 0x3B8) &&
                    1.0f < fabs_asm(*(f32 *)(v + 0x3AC) - *(f32 *)(v + 0x3B8))) {
                    func_003BEC60(&t.z, v + 0x3A8, *(f32 *)(v + 0x3AC) + 3.0f + 1.0f, 0.05f, 0.23809525f, 0.5f);
                } else {
                    func_003BEC60(&t.z, v + 0x3A8, *(f32 *)(v + 0x3AC) + 3.0f, 0.05f, 0.23809525f, 0.5f);
                }
            }
            if (fr == 13.0f) {
                *(s32 *)(v + 0x3A8) = 0;
            }
            if (13.0f < fr && fr < 19.0f) {
                if (*(f32 *)(v + 0x3AC) < *(f32 *)(v + 0x3B8) &&
                    1.0f < fabs_asm(*(f32 *)(v + 0x3AC) - *(f32 *)(v + 0x3B8))) {
                    func_003BEC60(&t.z, v + 0x3A8, *(f32 *)(v + 0x3AC), 0.071428575f, 0.25f, 0.6f);
                } else {
                    func_003BEC60(&t.z, v + 0x3A8, *(f32 *)(v + 0x3AC), 0.05f, 0.25f, 0.5f);
                }
            }
            if (7.0f < fr && fr < 19.0f) {
                vec_sub_ab(&a, &t, o + 0x10);
                walker_move_by(o, &a);
            }
            if (o[0x60] & 2) {
                if (o[0x43] != 4) {
                    func_003BE4F0(o, 4, 0, 10);
                }
                moby_set_state(o, 6, 2);
            }
        }
        break;
    case 2:
        func_L01_00458A70_0035A2B8(o, 0.002916666679f, 0.05000000447f, 0.00698131742f, 0.209439531f);
        if (walker_follow_path(o, D_L05_0021EE00_0035A2B8[*(s32 *)(v + 0x3A0)]) != 0) {
            moby_set_state(o, 3, -1);
            if (o[0x43] != 1) {
                func_003BE4F0(o, 1, 0, 20);
            }
        }
        break;
    case 3:
        if (o[0x60] & 2) {
            u8 *path = D_L05_0021EE00_0035A2B8[*(s32 *)(v + 0x3A0)];
            fr = func_00388800(o + 0x10, path + 0x10);
            if (func_00388800(o + 0x10, path + *(s32 *)path * 16) < fr) {
                func_L01_00458E48_0035A2B8(o, D_L05_0021EE00_0035A2B8[*(s32 *)(v + 0x3A0)], 0, *(s32 *)path - 1);
            } else {
                func_L01_00458E48_0035A2B8(o, D_L05_0021EE00_0035A2B8[*(s32 *)(v + 0x3A0)], *(s32 *)path - 1, 0);
            }
            moby_set_state(o, 2, -1);
            if (o[0x43] != 3) {
                func_003BE4F0(o, 3, 0, 20);
            }
        }
        break;
    case 5:
        if (func_L01_00452EC8_0035A2B8(o) != 0) {
            func_L01_00458A70_0035A2B8(o, 0.006666666828f, 0.125f, 0.00698131742f, 0.209439531f);
            *(vu0_v4 *)(v + 0x390) = *(vu0_v4 *)(((SharpshooterPointLists *)v)->pts[0] + 0x10);
            for (i = 0; i < *(s32 *)(v + 0x380); i++) {
                fr = func_00388800(o + 0x10, ((SharpshooterPointLists *)v)->pts[i] + 0x10);
                if (fr < func_00388800(o + 0x10, v + 0x390)) {
                    *(vu0_v4 *)(v + 0x390) = *(vu0_v4 *)(((SharpshooterPointLists *)v)->pts[i] + 0x10);
                }
            }
            *(vu0_v4 *)(v + 0x310) = *(vu0_v4 *)(v + 0x2F0) = *(vu0_v4 *)(v + 0x300) = *(vu0_v4 *)(v + 0x390);
            find_open_move_point(o, 4.0f);
        }
        triple_beam_accept_clear_goal(o);
        t = *(vu0_v4 *)(v + 0x390);
        if (1.0f < func_00388800(v + 0x310, &t)) {
            *(vu0_v4 *)(v + 0x310) = *(vu0_v4 *)(v + 0x2F0) = *(vu0_v4 *)(v + 0x390);
            find_open_move_point(o, 4.0f);
            *(s32 *)(v + 0x2E4) = 0;
        }
        *(vu0_v4 *)(v + 0x300) = *(vu0_v4 *)(v + 0x390);
        if (*(s32 *)(v + 0x2E4) >= 6 || func_00388800(o + 0x10, v + 0x2F0) <= *(f32 *)(v + 0xA4)) {
            *(vu0_v4 *)(v + 0x310) = *(vu0_v4 *)(v + 0x2F0) = *(vu0_v4 *)(v + 0x390);
            find_open_move_point(o, 4.0f);
            *(s32 *)(v + 0x2E4) = 0;
        }
        func_L01_00457440_0035A2B8(o, v + 0x2F0);
        if (func_00388800(o + 0x10, v + 0x390) <= *(f32 *)(v + 0xA4)) {
            if (*(s16 *)(v + 0x3D2) != 0) {
                *(s32 *)(v + 0x384) = 1;
                if (o[0x43] != 5) {
                    func_003BE4F0(o, 5, 0, 10);
                }
                moby_set_state(o, 7, -1);
            } else {
                *(s32 *)(v + 0x384) = 1;
                if (o[0x43] != 8) {
                    func_003BE4F0(o, 8, 0, 10);
                }
                moby_set_state(o, 9, -1);
            }
        }
        break;
    case 6:
        if (func_L01_00452EC8_0035A2B8(o) != 0) {
            *(s32 *)(v + 0x384) = 0;
            func_L01_00458A70_0035A2B8(o, 0.006666666828f, 0.125f, 0.00698131742f, 0.209439531f);
            *(vu0_v4 *)(v + 0x310) = *(vu0_v4 *)(v + 0x2F0) = *(vu0_v4 *)(v + 0x300) = *(vu0_v4 *)(v + 0x220);
            find_open_move_point(o, 15.0f);
        }
        triple_beam_accept_clear_goal(o);
        t = *(vu0_v4 *)(v + 0x220);
        if (1.0f < func_00388800(v + 0x310, &t)) {
            *(vu0_v4 *)(v + 0x310) = *(vu0_v4 *)(v + 0x2F0) = *(vu0_v4 *)(v + 0x220);
            find_open_move_point(o, 15.0f);
            *(s32 *)(v + 0x2E4) = 0;
        }
        *(vu0_v4 *)(v + 0x300) = *(vu0_v4 *)(v + 0x220);
        if (*(s32 *)(v + 0x2E4) >= 4) {
            r = probe_ledge_ahead(o);
            if (r == 1) {
                moby_set_state(o, 0xE, -1);
                if (o[0x43] != 2) {
                    func_003BE4F0(o, 2, 0, 5);
                }
            } else if (r != 2) {
                *(vu0_v4 *)(v + 0x310) = *(vu0_v4 *)(v + 0x2F0) = *(vu0_v4 *)(v + 0x220);
                find_open_move_point(o, 15.0f);
                *(s32 *)(v + 0x2E4) = 0;
            }
        }
        func_L01_00457440_0035A2B8(o, v + 0x2F0);
        if (func_00388800(o + 0x10, *(u8 **)(v + 0x230) + 0x10) < 8.0f && triple_beam_target_visible(o) != 0 &&
            *(s16 *)(v + 0x3D0) == 0) {
            if (o[0x43] != 5) {
                func_003BE4F0(o, 5, 0, 10);
            }
            moby_set_state(o, 7, -1);
            a = *(vu0_v4 *)(o + 0x10);
            b = *(vu0_v4 *)(v + 0x220);
            a.z += *(f32 *)(v + 0x78);
            if (func_003CE740(&a, &b, 0, o, 0) != 0 && D_L05_001EA758_0035A2B8[0] != *(u8 **)(v + 0x230) &&
                *(s16 *)(v + 0x3D2) == 0) {
                if (o[0x43] != 8) {
                    func_003BE4F0(o, 8, 0, 10);
                }
                moby_set_state(o, 9, -1);
            }
        }
        if (func_00388800(o + 0x10, *(u8 **)(v + 0x230) + 0x10) < 2.0f) {
            if (o[0x43] != 9) {
                func_003BE4F0(o, 9, 0, 10);
            }
            moby_set_state(o, 0xB, -1);
        }
        break;
    case 12:
        e = D_L05_001DFD00_0035A2B8 + ((SharpshooterPointLists *)v)->ids[*(s32 *)(v + 0x3D4)] * 0x80;
        if (func_L01_00452EC8_0035A2B8(o) != 0) {
            *(s32 *)(v + 0x384) = 0;
            func_L01_00458A70_0035A2B8(o, 0.006666666828f, 0.125f, 0.00698131742f, 0.209439531f);
            *(vu0_v4 *)(v + 0x300) = *(vu0_v4 *)(e + 0x30);
            *(vu0_v4 *)(v + 0x2F0) = *(vu0_v4 *)(e + 0x30);
            *(vu0_v4 *)(v + 0x310) = *(vu0_v4 *)(e + 0x30);
            find_open_move_point(o, 15.0f);
        }
        triple_beam_accept_clear_goal(o);
        t = *(vu0_v4 *)(v + 0x220);
        if (1.0f < func_00388800(v + 0x310, &t)) {
            *(vu0_v4 *)(v + 0x2F0) = *(vu0_v4 *)(e + 0x30);
            *(vu0_v4 *)(v + 0x310) = *(vu0_v4 *)(e + 0x30);
            find_open_move_point(o, 15.0f);
            *(s32 *)(v + 0x2E4) = 0;
        }
        *(vu0_v4 *)(v + 0x300) = *(vu0_v4 *)(e + 0x30);
        if (*(s32 *)(v + 0x2E4) >= 4) {
            r = probe_ledge_ahead(o);
            if (r == 1) {
                moby_set_state(o, 0xE, -1);
                if (o[0x43] != 2) {
                    func_003BE4F0(o, 2, 0, 5);
                }
            } else if (r != 2) {
                *(vu0_v4 *)(v + 0x2F0) = *(vu0_v4 *)(e + 0x30);
                *(vu0_v4 *)(v + 0x310) = *(vu0_v4 *)(e + 0x30);
                find_open_move_point(o, 15.0f);
                *(s32 *)(v + 0x2E4) = 0;
            }
        }
        func_L01_00457440_0035A2B8(o, v + 0x2F0);
        if (func_00388800(o + 0x10, e + 0x30) < 0.5f) {
            if (o[0x43] != 5) {
                func_003BE4F0(o, 5, 0, 10);
            }
            moby_set_state(o, 7, -1);
            a = *(vu0_v4 *)(o + 0x10);
            b = *(vu0_v4 *)(v + 0x220);
            a.z += *(f32 *)(v + 0x78);
            if (func_003CE740(&a, &b, 0, o, 0) != 0 && D_L05_001EA758_0035A2B8[0] != *(u8 **)(v + 0x230) &&
                *(s16 *)(v + 0x3D2) == 0) {
                if (o[0x43] != 8) {
                    func_003BE4F0(o, 8, 0, 10);
                }
                moby_set_state(o, 9, -1);
            }
        }
        if (func_00388800(o + 0x10, *(u8 **)(v + 0x230) + 0x10) < 2.0f) {
            if (o[0x43] != 9) {
                func_003BE4F0(o, 9, 0, 10);
            }
            moby_set_state(o, 0xB, -1);
        }
        break;
    case 7:
        if (func_L01_00452EC8_0035A2B8(o) != 0) {
            f32 vertical, duration, speed;
            vec_random_direction_length(v + 0x330, -D_L05_001DD774_0035A2B8, D_L05_001DD774_0035A2B8);
            vertical = -D_L05_001DD778_0035A2B8;
            duration = D_L05_001DD768_0035A2B8 + D_L05_001DD76C_0035A2B8;
            speed = D_L05_001DD770_0035A2B8;
            *(f32 *)(v + 0x338) = vertical;
            *(s32 *)(v + 0x2E0) = duration;
            *(f32 *)(o + 0x48) = speed;
        }
        walker_step_in_place_yaw(o, func_00388A28(*(f32 *)(*(u8 **)(v + 0x230) + 0x10) - *(f32 *)(o + 0x10),
                                           *(f32 *)(*(u8 **)(v + 0x230) + 0x14) - *(f32 *)(o + 0x14)));
        if (func_00388800(o + 0x10, *(u8 **)(v + 0x230) + 0x10) < 3.0f) {
            if (o[0x43] != 9) {
                func_003BE4F0(o, 9, 0, 10);
            }
            moby_set_state(o, 0xB, -1);
        }
        if (*(s32 *)(v + 0x3DC) == *(s32 *)(v + 0x230)) {
            f32 q = D_L05_001DD76C_0035A2B8;
            if (q < (f32)*(s32 *)(v + 0x2E0)) {
                *(s32 *)(v + 0x2E0) = q;
            }
        }
        if (func_00388398_0035A2B8(v + 0x2E0) != 0) {
            if (o[0x43] != 6) {
                func_003BE4F0(o, 6, 0, 4);
            }
            moby_set_state(o, 8, -1);
        }
        break;
    case 8:
        if (anim_frame_reached_us(o, 2.5f) != 0) {
            f32 k;
            func_003BD9A0(o, 0, m);
            func_003888F0(&t, &D_L05_001DD7E0_0035A2B8, m);
            vec_add_ba(&t, &m[3], &t);
            vec_sub_ba(&a, v + 0x220, &t);
            sharpshooter_fire(o, &t, &a, (f32)v[0x44]);
            k = func_0037E250(8.0f, 10.0f);
            particle_spawn_sparkle(&t, 0x1E, k * 0.3f, k, 0xAF40DF20, 0, 10, D_L05_001D66B0_0035A2B8, 0.0f, 0);
            particle_spawn_sparkle(&t, 0x1E, k * 0.04f, k * 0.4f, 0x20FFFFFF, 1, -10, D_L05_001D66B0_0035A2B8, 0.0f, 0);
        }
        if (o[0x60] & 2) {
            func_003BDA38((s32)o, 6, &t);
            if (func_003CE740(&t, v + 0x220, 0, o, 0) != 0 && D_L05_001EA758_0035A2B8[0] != *(u8 **)(v + 0x230) &&
                *(s16 *)(v + 0x3D2) == 0) {
                if (o[0x43] != 8) {
                    func_003BE4F0(o, 8, 0, 10);
                }
                moby_set_state(o, 9, -1);
            } else if (func_00388800(o + 0x10, *(u8 **)(v + 0x230) + 0x10) < 13.0f && triple_beam_target_visible(o) != 0) {
                if (o[0x43] != 5) {
                    func_003BE4F0(o, 5, 0, 10);
                }
                moby_set_state(o, 7, -1);
                a = *(vu0_v4 *)(o + 0x10);
                b = *(vu0_v4 *)(v + 0x220);
                a.z += *(f32 *)(v + 0x78);
                if (func_003CE740(&a, &b, 0, o, 0) != 0 && D_L05_001EA758_0035A2B8[0] != *(u8 **)(v + 0x230) &&
                    *(s32 *)(v + 0x340) != 0) {
                    if (o[0x43] != 4) {
                        func_003BE4F0(o, 4, 0, 10);
                    }
                    moby_set_state(o, 5, -1);
                }
            } else if (*(s32 *)(v + 0x3C0) == -1) {
                if (o[0x43] != 4) {
                    func_003BE4F0(o, 4, 0, 10);
                }
                moby_set_state(o, 6, -1);
            }
            if (*(s32 *)(v + 0x3C0) != -1) {
                if (func_00388800(o + 0x10, v + 0x220) < 13.0f) {
                    triple_beam_pick_far_cuboid(o);
                    if (o[0x43] != 4) {
                        func_003BE4F0(o, 4, 0, 10);
                    }
                    moby_set_state(o, 0xC, -1);
                } else {
                    moby_set_state(o, 7, -1);
                    if (o[0x43] != 5) {
                        func_003BE4F0(o, 5, 0, 10);
                    }
                }
            }
            if (func_0037E1D8(3) != 0 || *(s16 *)(v + 0x3D2) != 0) {
                if (o[0x43] != 7) {
                    func_003BE4F0(o, 7, 0, 6);
                }
                *(s32 *)(v + 0x2D0) = func_0037E1D8(240) + 240;
                moby_set_state(o, 0xA, -1);
            }
            if (func_00388800(o + 0x10, *(u8 **)(v + 0x230) + 0x10) < 2.0f) {
                if (o[0x43] != 9) {
                    func_003BE4F0(o, 9, 0, 10);
                }
                moby_set_state(o, 0xB, -1);
            }
        }
        break;
    case 11: {
        f32 fr;
        if (func_L01_00452EC8_0035A2B8(o) != 0) {
            func_L01_00458A70_0035A2B8(o, D_L05_001DD764_0035A2B8 * 0.0002777777845f, D_L05_001DD760_0035A2B8 * 0.01666666754f, 0.00698131742f,
                              0.209439531f);
        }
        if (o[0x60] & 2) {
            moby_set_state(o, 6, -1);
            if (o[0x43] != 4) {
                func_003BE4F0(o, 4, 0, 10);
            }
        }
        fr = func_L01_00436500_0035A2B8(o);
        if (fr < (f32)D_L05_001DD784_0035A2B8) {
            walker_step_in_place_yaw(o, func_00388A28(*(f32 *)(v + 0x220) - *(f32 *)(o + 0x10),
                                               *(f32 *)(v + 0x224) - *(f32 *)(o + 0x14)));
        } else if (fr < (f32)D_L05_001DD788_0035A2B8) {
            t = *(vu0_v4 *)(o + 0xC0);
            vec_add_ba(&t, &t, o + 0x10);
            func_L01_00457440_0035A2B8(o, &t);
        }
        if (16.0f < fr && fr < 22.0f) {
            ball_damage_pushed_at_joint(o, 7, v[0x5F] ? 0x10001 : 1, 0, 1, 0, 0.6f, (f32)v[0x45], D_L05_001DD77C_0035A2B8);
        }
        break;
    }
    case 9:
        walker_step_in_place_yaw(o, func_00388A28(*(f32 *)(*(u8 **)(v + 0x230) + 0x10) - *(f32 *)(o + 0x10),
                                           *(f32 *)(*(u8 **)(v + 0x230) + 0x14) - *(f32 *)(o + 0x14)));
        if (anim_frame_reached_us(o, 16.0f) != 0) {
            u8 *q;
            func_003BDA38((s32)o, 5, &t);
            func_00388830(&a, o + 0xC0, func_00388800(o + 0x10, *(u8 **)(v + 0x230) + 0x10) / 1.3f * 0.01666666754f);
            a.z = ballistic_launch_vz(&t, v + 0x220, 0,
                                    func_00388800(o + 0x10, *(u8 **)(v + 0x230) + 0x10) * 0.01666666754f, -0.003055555746f);
            q = spawn_lobbed_projectile(&t, &a, o, (f32)v[0x46]);
            *(f32 *)(q + 0x2C) = *(f32 *)(q + 0x2C) * 1.5f;
        }
        if (o[0x60] & 2) {
            moby_set_state(o, 7, -1);
            if (o[0x43] != 5) {
                func_003BE4F0(o, 5, 0, 10);
            }
        }
        break;
    case 10:
        if (o[0x42] == 0 || anim_frame_reached_us(o, 35.0f) != 0) {
            if (*(s16 *)(v + 0x3D2) == 0 || *(s32 *)(v + 0x2D0) < *(u16 *)(o + 0x96)) {
                func_003BDA38((s32)o, 6, &t);
                if (func_003CE740(&t, v + 0x220, 0, o, 0) != 0 && D_L05_001EA758_0035A2B8[0] != *(u8 **)(v + 0x230)) {
                    if (func_00388800(o + 0x10, v + 0x220) < 13.0f && *(s16 *)(v + 0x3D2) != 0) {
                        if (o[0x43] != 8) {
                            func_003BE4F0(o, 8, 0, 6);
                        }
                        moby_set_state(o, 9, -1);
                    } else if (*(s32 *)(v + 0x3C0) != -1) {
                        triple_beam_pick_far_cuboid(o);
                        if (o[0x43] != 4) {
                            func_003BE4F0(o, 4, 0, 10);
                        }
                        moby_set_state(o, 0xC, -1);
                    }
                } else if ((*(s16 *)(v + 0x3D2) != 0 ||
                            func_00388800(o + 0x10, *(u8 **)(v + 0x230) + 0x10) < 8.0f) &&
                           triple_beam_target_visible(o) != 0 && *(s16 *)(v + 0x3D0) == 0) {
                    if (o[0x43] != 5) {
                        func_003BE4F0(o, 5, 0, 10);
                    }
                    moby_set_state(o, 7, -1);
                    a = *(vu0_v4 *)(o + 0x10);
                    b = *(vu0_v4 *)(v + 0x220);
                    a.z += *(f32 *)(v + 0x78);
                    if (func_003CE740(&a, &b, 0, o, 0) != 0 && D_L05_001EA758_0035A2B8[0] != *(u8 **)(v + 0x230) &&
                        *(s32 *)(v + 0x340) != 0) {
                        if (o[0x43] != 4) {
                            func_003BE4F0(o, 4, 0, 10);
                        }
                        moby_set_state(o, 5, -1);
                    }
                } else if (*(s32 *)(v + 0x3C0) == -1) {
                    if (o[0x43] != 4) {
                        func_003BE4F0(o, 4, 0, 10);
                    }
                    moby_set_state(o, 6, -1);
                }
            }
            if (o[0x20] == 10 && o[0x42] == 7 && o[0x43] != 0) {
                func_003BE4F0(o, 0, 0, 10);
            }
        }
        break;
    }

    vec_sub_ba(&t, o + 0x10, &p);
    if (func_003887A0(&t) < 0.05000000447f && (u8)(o[0x20] - 5) < 2) {
        (*(s32 *)(v + 0x2E4))++;
    } else {
        func_00388398(v + 0x2E4);
    }
    sharpshooter_frame_end(o);
}
/* localdecomp:end func_L05_0035A2B8 */
