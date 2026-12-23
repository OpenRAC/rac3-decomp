#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_003D1550: per-frame steps are 5/6 of PAL's and frame counts 6/5 of them,
 * PAL's 1.2 and 1.44 factors are gone, and the particle spread is 0.65 instead of 0.58. The particle loops
 * count up: counting down puts the loop counter ahead of v + 0xAC in the first one. */

/* localdecomp:start func_L04_003CF6C8 */
#include "vu0.h"

typedef struct {
    u8 p0[0x80];
    vu0_v4 v80;
    vu0_v4 v90;
    u8 pA0[0x30];
    vu0_v4 vD0;
    u8 pE0[0x10];
    u8 aF0[0x26C];
    u8 *p35C;
    u8 p360[0x1680];
    u8 *p19E0;
    u8 p19E4[0x87C];
    f32 f2260;
    f32 f2264;
    u8 p2268[0x358];
    u8 *p25C0;
    s32 i25C4;
    s32 i25C8;
    s32 i25CC;
    u8 p25D0[0x15];
    u8 b25E5;
} TurretHeroView;
typedef struct {
    u8 p0[0x44];
    u8 *p44;
} T_003D1550;
typedef struct {
    u8 p0[0x14];
    s32 i14;
    u8 p18[0xC];
    s32 i24;
    u8 p28[0xC];
    s32 i34;
    u8 p38[0x2C];
    s32 i64;
    u8 p68[0x3C];
    u8 bA4;
} TurretControlOptions;
typedef struct {
    u8 p0[0x20];
    f32 f20;
    u8 p24[4];
    s32 i28;
    s32 i2C;
    f32 f30;
    u8 p34[4];
    s32 i38;
} TurretCameraShakeView;
extern TurretHeroView hero_us; __asm__(".extern D_001A4BE0, 16");
extern T_003D1550 D_001A30B0_003D1550; __asm__(".extern D_001A30B0_003D1550, 16");
extern TurretControlOptions display_is_50hz_us; __asm__(".extern D_00143950, 16");
extern u8 *hero_pad_us;
extern s32 message_slots_marcadia_us[];
typedef struct {
    u8 p0[0x68];
    u8 *p68;
    u8 p6C[0x94];
} TurretMobyRecord;
extern TurretMobyRecord *moby_array_base_marcadia_us;
extern TurretCameraShakeView camera_transform_marcadia_us; __asm__(".extern D_L04_001E28C0, 16");
extern u8 light_slots_marcadia_us[];
extern f32 D_L04_001DEBA0_003CF6C8; __asm__(".extern D_L04_001DEBA0_003CF6C8, 4");
extern f32 D_L04_001DEBA4_003CF6C8; __asm__(".extern D_L04_001DEBA4_003CF6C8, 4");
extern f32 D_L04_001DEBA8_003CF6C8; __asm__(".extern D_L04_001DEBA8_003CF6C8, 4");
extern f32 D_L04_001DEBB0_003CF6C8[2]; __asm__(".extern D_L04_001DEBB0_003CF6C8, 4");
extern f32 D_L04_001DEBC0_003CF6C8; __asm__(".extern D_L04_001DEBC0_003CF6C8, 4");
extern f32 turret_hero_seat_offset_us; __asm__(".extern D_L04_001DEBC4, 4");
extern f32 turret_seat_height_us; __asm__(".extern D_L04_001DEBC8, 4");
extern f32 D_L04_001DEBCC; __asm__(".extern D_L04_001DEBCC, 4");
extern f32 D_L04_001DEBD0; __asm__(".extern D_L04_001DEBD0, 4");
extern f32 turret_yaw_accel_degrees_us; __asm__(".extern D_L04_001DEBD4, 4");
extern f32 turret_pitch_accel_degrees_us; __asm__(".extern D_L04_001DEBD8, 4");
extern f32 turret_yaw_damping_us; __asm__(".extern D_L04_001DEBDC, 4");
extern f32 turret_pitch_damping_us; __asm__(".extern D_L04_001DEBE0, 4");
extern f32 turret_gunner_yaw_max_speed_us; __asm__(".extern D_L04_001DEBEC, 4");
extern f32 turret_gunner_pitch_max_speed_us; __asm__(".extern D_L04_001DEBF0, 4");
extern s32 D_L04_001DEBF8_003CF6C8; __asm__(".extern D_L04_001DEBF8_003CF6C8, 4");

extern void turret_init(u8 *, u8 *);
extern s32 turret_damage_update(u8 *, u8 *);
extern void turret_hud_create(void);
extern void turret_hud_release(void);
extern void turret_hud_health_update(u8 *, u8 *);
extern void turret_place_gunner(u8 *, u8 *, void *);
extern void energy_l04_bolt_spawn(u8 *, f32, void *, void *, s32, u32, s32, s32);
extern void func_L04_003FBBB8(s32);
extern void particle_spawn_velocity_sprite(void *, void *, u32, s32, f32);
extern s32 hero_change_state_marcadia_us(s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_end_current(s32, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void divide_vector_xyz(void *, void *, f32);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern void light_remove(s32);
extern void moby_set_state(void *, s32, s32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern u8 *moby_target_info(void *);
extern s32 level_chunk_is_current_at(void *);
extern s32 anim_frame_reached_us(void *, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 moby_state_entered(void *);
extern void moby_set_triggered(void *, s32);
extern s32 fe_func_0038CAD0(void *);
extern void fe_func_0038CBA0(void *, s32);
extern void fe_func_0038CDF8(void *, void *, void *, f32);
extern f32 fe_func_0038CEA8(void *);
extern f32 fe_func_0038CED8(void *);
extern f32 fe_func_0038CF00(void *, void *);
extern f32 fe_func_0038CF38(void *, void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern void fe_func_0038D000(void *, void *, void *);
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038D160(f32, f32);
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038DB00(f32, f32);
extern s32 fe_func_0038DBD8(s32, s32, f32);
extern void fe_func_003C2F58(void *, s32, void *);
extern void fe_func_003C3A10(void *, s32, s32, s32);
extern void fe_func_003C7C38(void *);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_003824E0(f32, f32);
extern f32 fe_func_00382538(void);
extern void fe_func_00382760(void *, f32, f32, f32);
extern void fe_func_003A4F28(s32);
extern s32 fe_func_003A52A0(s32, s32, void *);

void mounted_turret_update(u8 *self) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 f;
    vu0_v4 g;
    u8 *v;
    u8 *h;
    u8 *q;
    u8 *ent;
    s32 i;
    s32 n;
    s32 idx;
    u32 fl;
    u32 fl2;
    u8 k2;
    s32 idx2;
    f32 m1, m2;
    u8 k;
    f32 x;
    f32 y;
    f32 r1, r2, r3, r4, r5, r6, r7;
    f32 y1, y2, y3;
    f32 dx, dy, dz;

    v = *(u8 **)(self + 0x68);
    if (self[0x20] == 0) {
        turret_init(self, v);
    }
    if (level_chunk_is_current_at(self + 0x10) == 0) {
        return;
    }
    if (turret_damage_update(self, v) == 0) {
        return;
    }

    if (self[0x43] == 1 || self[0x43] == 2 || self[0x43] == 5 || self[0x43] == 4) {
        *(f32 *)(v + 0x88) = fe_func_0038DAB8(*(f32 *)(v + 0x88), 0.113446407f);
        *(f32 *)(v + 0x8C) = *(f32 *)(v + 0x8C) + 0.13333334f;
    } else {
        *(f32 *)(v + 0x88) = fe_func_0038DAB8(*(f32 *)(v + 0x88), 0.0349065885f);
        *(f32 *)(v + 0x8C) = *(f32 *)(v + 0x8C) - 0.0333333351f;
    }
    if (0.5f < *(f32 *)(v + 0x8C)) {
        *(f32 *)(v + 0x8C) = 0.5f;
    } else if (*(f32 *)(v + 0x8C) < 0.0f) {
        *(f32 *)(v + 0x8C) = 0.0f;
    }
    *(s32 *)(self + 0x78) = fe_func_0038DBD8(0x8F505050, 0x8F808080,
                                          fe_func_0038D0B0(*(f32 *)(v + 0x88)) * 0.5f + *(f32 *)(v + 0x8C));
    *(u16 *)(self + 0x34) &= ~4;
    fe_func_003C2F58(self, 4, &a);
    a.z += turret_seat_height_us;

    if (v[0x82] != 2) {
        if (fe_func_0038CAD0(v + 0x98) && self[0xBC] == 1 && hero_us.i25CC != 0x14 &&
            hero_us.i25CC != 7 && hero_us.i25C4 != 0x39 && message_slots_marcadia_us[0] == 0) {
            *(vu0_q *)&hero_us.v90 = *(vu0_q *)(self + 0xF0);
            b.x = fe_func_0038D098(hero_us.v90.z) * turret_hero_seat_offset_us;
            b.y = fe_func_0038D0B0(hero_us.v90.z) * turret_hero_seat_offset_us;
            b.z = 0.0f;
            vec_add_ba(&hero_us.v80, &a, &b);
            fe_func_0038CBA0(hero_us.aF0, 0xA0);
            b.x = fe_func_0038D098(hero_us.v90.z) * D_L04_001DEBCC;
            b.y = fe_func_0038D0B0(hero_us.v90.z) * D_L04_001DEBCC;
            b.z = 0.0f;
            r1 = D_L04_001DEBD0 - turret_seat_height_us;
            vec_add_ab(&hero_us.vD0, &a, &b);
            hero_us.vD0.z += r1;
            if (((*(s32 *)(hero_pad_us + 0x1A4) & 0x10) && v[0x81] == 0) ||
                (self[0x20] == 2 && hero_us.i25C4 != 0x31)) {
                camera_end_current(0, 0);
                turret_hud_release();
                *(s32 *)(hero_us.p25C0 + 0x98) = *(s32 *)(*(u8 **)(hero_us.p25C0 + 0x24) + 0x10);
                hero_us.b25E5 = 0;
                hero_change_state_marcadia_us(0, 1);
                hero_us.p19E0 = 0;
                self[0xBC] = 2;
                moby_set_state(self, 1, -1);
                moby_set_triggered(self, 0);
                fe_func_003C3A10(self, 0, 0, 1);
            } else {
                if (self[0x20] != 2) {
                    *(s32 *)(v + 0xAC) = 2;
                    camera_scripted_set(0, hero_us.p25C0 + 0x10, hero_us.p25C0 + 0xF0, 0, 0, 0);
                    if (self[0x43] != 3) {
                        fe_func_003C3A10(self, 3, 0, 5);
                    }
                }
                moby_set_state(self, 2, -1);
                moby_set_triggered(self, 1);
                *(f32 *)(self + 0x48) = 2.0f;
                if (v[0x81] != 0) {
                    v[0x82] = 1;
                }
            }
        } else if (self[0xBC] == 2) {
            if (1.20000005f < fe_func_0038CF00(&a, hero_us.p25C0 + 0x10) ||
                hero_us.p35C != self || v[0x82] == 1) {
                self[0xBC] = 0;
                *(s32 *)(v + 0x98) = 60;
            }
        } else if (hero_us.i25CC != 0x14 && hero_us.i25CC != 7 &&
                   hero_us.i25C4 != 0x39) {
            if ((v[0x82] == 1 && fe_func_0038CF00(&a, hero_us.p25C0 + 0x10) < 4.0f) ||
                (hero_us.p35C == self &&
                 fe_func_0038CF00(&a, hero_us.p25C0 + 0x10) < 1.20000005f)) {
                if (*(s32 *)(v + 0x98) == 0 && message_slots_marcadia_us[0] == 0) {
                    if (v[0x82] == 1) {
                        *(f32 *)(self + 0x18) = *(f32 *)(v + 0xB8) - D_L04_001DEBC0_003CF6C8;
                    }
                    self[0xBC] = 1;
                    hero_change_state_marcadia_us(0x31, 1);
                    hero_us.p19E0 = self;
                    *(s32 *)(hero_us.p25C0 + 0x98) = 0;
                    hero_us.b25E5 = 1;
                    turret_hud_create();
                }
            }
        }
    }

    switch (self[0x20]) {
    case 1:
        if (v[0x82] != 2 && fe_func_0038CF38(self + 0x10, &hero_us.v80) < 4.0f) {
            if (v[0x82] == 1) {
                *(f32 *)(self + 0x18) = *(f32 *)(v + 0xB8) - D_L04_001DEBC0_003CF6C8;
                *(f32 *)(v + 0xC0) = 0.0f;
            } else {
                y1 = *(f32 *)(self + 0x18);
                *(f32 *)(self + 0x18) = y1 + ((*(f32 *)(v + 0xB8) - D_L04_001DEBC0_003CF6C8) - y1) * 0.109999999f;
                if (hero_us.p35C != self) {
                    r2 = fe_func_0038D160(hero_us.v80.x - *(f32 *)(self + 0x10),
                                      hero_us.v80.y - *(f32 *)(self + 0x14));
                    r2 = fe_func_0038DB00(r2, *(f32 *)(self + 0xF8));
                    r2 = fe_func_0038DAB8(r2, 3.14159274f);
                    *(f32 *)(v + 0xC0) = fe_func_0038DAB8(*(f32 *)(v + 0xC0), r2 * 0.00999999978f) * 0.899999976f;
                    *(f32 *)(self + 0xF8) = fe_func_0038DAB8(*(f32 *)(self + 0xF8), *(f32 *)(v + 0xC0));
                } else {
                    *(f32 *)(v + 0xC0) = 0.0f;
                }
            }
            fe_func_0038D000(&d, D_L04_001DEBB0_003CF6C8, self + 0xC0);
            vec_add_ab(&d, &d, &a);
            if (*(s32 *)(v + 0xC8) == -1) {
                *(s32 *)(v + 0xCC) = 0;
                *(s32 *)(v + 0xC8) = light_add_floats(&d, 0.400000006f, 0.0f, 4.0f, 4.0f, 4.0f);
                fe_func_003A52A0(2, 0, self);
                return;
            }
            dx = d.x;
            dy = d.y;
            dz = d.z;
            ent = light_slots_marcadia_us + (*(s32 *)(v + 0xC8) << 5);
            *(f32 *)(ent + 0x10) = dx;
            *(f32 *)(ent + 0x14) = dy;
            *(f32 *)(ent + 0x18) = dz;
            n = *(s32 *)(v + 0xCC) + 1;
            *(s32 *)(v + 0xCC) = n;
            if (n >= 0x29 || !(n & 4) || (n >= 0x19 && (n & 0xA) == 0xA)) {
                *(f32 *)(ent + 0x0) = 4.0f;
                *(f32 *)(ent + 0x1C) = 0.400000006f;
            } else {
                *(s32 *)(ent + 0x1C) = 0;
            }
            return;
        }
        y2 = *(f32 *)(self + 0x18);
        if (y2 < *(f32 *)(v + 0xB8)) {
            *(f32 *)(self + 0x18) = y2 + 0.0166666675f;
        } else {
            *(f32 *)(self + 0x18) = *(f32 *)(v + 0xB8);
        }
        if (hero_us.p35C == self) {
            return;
        }
        if (*(s32 *)(v + 0xC8) != -1) {
            fe_func_003A52A0(0, 0, self);
            light_remove(*(s32 *)(v + 0xC8));
            *(s32 *)(v + 0xC8) = -1;
        }
        return;

    case 2:
        turret_hud_health_update(self, v);
        D_001A30B0_003D1550.p44 = self;
        y3 = *(f32 *)(self + 0x18);
        if (y3 < *(f32 *)(v + 0xB8)) {
            *(f32 *)(self + 0x18) = y3 + 0.0166666675f;
        } else {
            *(f32 *)(self + 0x18) = *(f32 *)(v + 0xB8);
        }
        k = display_is_50hz_us.bA4;
        if (D_L04_001DEBF8_003CF6C8 != 0) {
            x = *(f32 *)(hero_pad_us + 0x108) + *(f32 *)(hero_pad_us + 0x100);
            c.x = x;
            if (1.0f < x) {
                c.x = 1.0f;
            } else if (x < -1.0f) {
                c.x = -1.0f;
            }
            {
                f32 hi = 1.0f;
                f32 lo = -1.0f;

                y = -(*(f32 *)(hero_pad_us + 0x10C) + *(f32 *)(hero_pad_us + 0x104));
                c.y = y;
                if (hi < y) {
                    c.y = hi;
                } else if (y < lo) {
                    c.y = lo;
                }
            }
        } else {
            c.x = hero_us.f2260;
            c.y = hero_us.f2264;
        }
        switch (k) {
        case 0:
            y = c.y;
            if (display_is_50hz_us.i14 == 0) {
                y = -y;
            }
            c.y = y;
            break;
        case 1:
            y = c.y;
            if (display_is_50hz_us.i24 == 0) {
                y = -y;
            }
            c.y = y;
            break;
        case 2:
            y = c.y;
            if (display_is_50hz_us.i34 == 0) {
                y = -y;
            }
            c.y = y;
            x = c.x;
            if (display_is_50hz_us.i64 != 0) {
                x = -x;
            }
            c.x = x;
            break;
        }
        r3 = fe_func_0038CED8(&c);
        if (1.0f < r3) {
            divide_vector_xyz(&c, &c, r3);
        }
        *(f32 *)(v + 0xC0) = *(f32 *)(v + 0xC0) + turret_yaw_accel_degrees_us * 0.0174532924f * 0.000277777785f * -c.x;
        if (c.x == 0.0f) {
            *(f32 *)(v + 0xC0) = 0.0f;
        }
        if (*(f32 *)(v + 0xC0) != 0.0f) {
            u8 *e1;
            u8 *b1;
            n = *(s32 *)(v + 0xBC);
            if (n == -1 || (b1 = (u8 *)&D_001A30B0_003D1550, *(u8 **)((e1 = b1 + (n << 7)) + 0xDC) != self) ||
                e1[0xD0] == 0) {
                *(s32 *)(v + 0xBC) = fe_func_003A52A0(3, 4, self);
            }
        } else {
            idx2 = *(s32 *)(v + 0xBC);
            if (idx2 != -1) {
                u8 *e2 = (u8 *)&D_001A30B0_003D1550 + (idx2 << 7);
                if (*(u8 **)(e2 + 0xDC) == self && e2[0xD0] != 0) {
                    fe_func_003A4F28(idx2);
                }
            }
            *(s32 *)(v + 0xBC) = -1;
        }
        *(f32 *)(v + 0xC4) = *(f32 *)(v + 0xC4) + turret_pitch_accel_degrees_us * 0.0174532924f * 0.000277777785f * -c.y;
        if (c.y == 0.0f) {
            *(f32 *)(v + 0xC4) = 0.0f;
        }
        *(f32 *)(self + 0xF8) = fe_func_0038DAB8(*(f32 *)(self + 0xF8), *(f32 *)(v + 0xC0));
        r4 = fe_func_0038DAB8(*(f32 *)(v + 0xA0), *(f32 *)(v + 0xC4));
        *(f32 *)(v + 0xA0) = r4;
        if (r4 < -0.52359879f) {
            *(f32 *)(v + 0xA0) = -0.52359879f;
            *(f32 *)(v + 0xC4) = 0.0f;
        } else if (0.52359879f < r4) {
            *(f32 *)(v + 0xA0) = 0.52359879f;
            *(f32 *)(v + 0xC4) = 0.0f;
        }
        m1 = turret_yaw_damping_us;
        m2 = turret_pitch_damping_us;
        *(f32 *)(v + 0xC0) = *(f32 *)(v + 0xC0) * m1;
        *(f32 *)(v + 0xC4) = *(f32 *)(v + 0xC4) * m2;
        *(f32 *)(v + 0x1B8) = *(f32 *)(v + 0x138) = -*(f32 *)(v + 0xA0);
        joint_layer_drive(self, v + 0xF0, 2, 0.0299999993f, 0.300000012f);
        joint_layer_drive(self, v + 0x170, 3, 0.0299999993f, 0.300000012f);

        k2 = display_is_50hz_us.bA4;
        fl = *(s32 *)(hero_pad_us + 0x1A0);
        if ((fl & 0x20) || ((fl & 8) && k2 != 0) ||
            ((self[0x43] == 1 || self[0x43] == 2) && !(self[0x60] & 2))) {
            fl2 = *(s32 *)(hero_pad_us + 0x1A4);
            if ((fl2 & 0x20) || ((fl2 & 8) && k2 != 0)) {
                if (*(s32 *)(v + 0xB0) == 0) {
                    fe_func_003C3A10(self, 2, 0, 1);
                } else {
                    fe_func_003C3A10(self, 1, 0, 1);
                }
            } else if (self[0x42] == 1) {
                if (anim_frame_reached_us(self, 1.0f)) {
                    fe_func_00382760(&d, 1.0f, *(f32 *)(self + 0xF8), *(f32 *)(v + 0xA0));
                    fe_func_003C2F58(self, 0, &e);
                    energy_l04_bolt_spawn(self, (f32)v[0x44], &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    fe_func_003A52A0(1, 0, self);
                    camera_transform_marcadia_us.i28 = 10;
                    camera_transform_marcadia_us.f20 = 0.0299999993f;
                    camera_transform_marcadia_us.f30 = 0.0299999993f;
                    camera_transform_marcadia_us.i38 = 7;
                    camera_transform_marcadia_us.i2C = 0;
                    *(s32 *)(v + 0xB0) = 0;
                    for (i = 0; i < 5; i++) {
                        *(vu0_q *)&g = 0;
                        g.x = fe_func_003824E0(-1.0f, 1.0f);
                        g.y = fe_func_003824E0(-1.0f, 1.0f);
                        g.z = fe_func_003824E0(-1.0f, 1.0f);
                        f = g;
                        fe_func_0038CF68(&f, &f, fe_func_0038CEA8(&d) * 0.649999976f);
                        vec_add_ab(&f, &d, &f);
                        fe_func_0038CF68(&f, &f, fe_func_003824E0(0.0500000045f, 0.100000009f));
                        particle_spawn_velocity_sprite(&e, &f, 0x5F2F4F6F, fe_func_00382498(5, 10), 50000.0f);
                    }
                    fe_func_0038CF68(&d, &d, 0.00833333377f);
                    particle_spawn_velocity_sprite(&e, &d, 0x2F4F7F7F, fe_func_00382498(4, 7), 500000.0f);
                } else if (self[0x60] & 2) {
                    fe_func_003C3A10(self, 2, 0, 1);
                }
            } else if (self[0x42] == 2) {
                if (anim_frame_reached_us(self, 1.0f)) {
                    fe_func_00382760(&d, 1.0f, *(f32 *)(self + 0xF8), *(f32 *)(v + 0xA0));
                    fe_func_003C2F58(self, 1, &e);
                    energy_l04_bolt_spawn(self, (f32)v[0x44], &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    fe_func_003A52A0(1, 0, self);
                    camera_transform_marcadia_us.i28 = 10;
                    camera_transform_marcadia_us.f20 = 0.0299999993f;
                    camera_transform_marcadia_us.f30 = 0.0299999993f;
                    camera_transform_marcadia_us.i38 = 7;
                    camera_transform_marcadia_us.i2C = 0;
                    *(s32 *)(v + 0xB0) = 1;
                    for (i = 0; i < 5; i++) {
                        *(vu0_q *)&g = 0;
                        g.x = fe_func_003824E0(-1.0f, 1.0f);
                        g.y = fe_func_003824E0(-1.0f, 1.0f);
                        g.z = fe_func_003824E0(-1.0f, 1.0f);
                        f = g;
                        fe_func_0038CF68(&f, &f, fe_func_0038CEA8(&d) * 0.649999976f);
                        vec_add_ab(&f, &d, &f);
                        fe_func_0038CF68(&f, &f, fe_func_003824E0(0.0500000045f, 0.100000009f));
                        particle_spawn_velocity_sprite(&e, &f, 0x5F2F4F6F, fe_func_00382498(5, 10), 50000.0f);
                    }
                    fe_func_0038CF68(&d, &d, 0.00833333377f);
                    particle_spawn_velocity_sprite(&e, &d, 0x2F4F7F7F, fe_func_00382498(4, 7), 500000.0f);
                } else if (self[0x60] & 2) {
                    fe_func_003C3A10(self, 1, 0, 1);
                }
            }
        } else if (self[0x43] != 3 && (self[0x60] & 2)) {
            fe_func_003C3A10(self, 3, 0, 1);
        }

        if (fe_func_0038CAD0(v + 0xAC)) {
            fe_func_003C7C38(self);
            *(u16 *)(self + 0x34) |= 4;
            func_L04_003FBBB8(0);
            r5 = D_L04_001DEBA0_003CF6C8;
            if (*(f32 *)(v + 0xA0) < 0.0f) {
                r5 = r5 + *(f32 *)(v + 0xA0) * D_L04_001DEBA8_003CF6C8;
            }
            fe_func_003C2F58(self, 5, &c);
            fe_func_00382760(&d, r5, *(f32 *)(self + 0xF8), *(f32 *)(v + 0xA0));
            d.z += D_L04_001DEBA4_003CF6C8;
            vec_add_ab(&e, &c, &d);
            camera_scripted_set_position(0, &e);
            f.x = 0.0f;
            f.y = -*(f32 *)(v + 0xA0);
            f.z = *(f32 *)(self + 0xF8);
            camera_scripted_set_angles(0, &f);
        }
        reticle_marker_add(0, self, 0xFF0F0FFF, 0, 0xD, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        return;

    case 3:
        if (moby_state_entered(self)) {
            *(s32 *)(v + 0xE0) = 0;
            *(s32 *)(v + 0x94) = 0;
        }
        if (*(u8 **)(v + 0xD4) != 0) {
            if ((*(u8 **)(v + 0xD4))[0x20] == 0xFE) {
                moby_set_state(self, 5, -1);
                *(u8 **)(v + 0xD4) = 0;
                return;
            }
            if ((*(u8 **)(v + 0xD4))[0x20] == 0xFD) {
                moby_set_state(self, 5, -1);
                *(u8 **)(v + 0xD4) = 0;
                return;
            }
            turret_place_gunner(self, v, &a);
            idx = *(s32 *)(*(u8 **)(*(u8 **)(v + 0xD4) + 0x68) + 0x50);
            if (idx == -1) {
                return;
            }
            q = moby_target_info(&moby_array_base_marcadia_us[idx]);
            if (q == 0) {
                return;
            }
            if (*(s16 *)(q + 0x1C) == 0) {
                if (fe_func_0038CAD0(v + 0xE0)) {
                    *(f32 *)(v + 0xDC) = fe_func_003824E0(-0.52359879f, 0.52359879f);
                    *(f32 *)(v + 0xD8) = fe_func_00382538();
                    *(s32 *)(v + 0xE0) = fe_func_00382498(0x5A, 0xB4);
                }
                angle_approach(self + 0xF8, v + 0xC0, 0, *(f32 *)(v + 0xD8),
                                  turret_yaw_accel_degrees_us * 0.5f * 0.0174532924f * 0.000277777785f,
                                  turret_yaw_accel_degrees_us * 0.5f * 0.0174532924f * 0.000277777785f,
                                  turret_gunner_yaw_max_speed_us * 0.5f * 0.0174532924f * 0.0166666675f);
                angle_approach(v + 0xA0, v + 0xC4, 0, *(f32 *)(v + 0xDC),
                                  turret_pitch_accel_degrees_us * 0.5f * 0.0174532924f * 0.000277777785f,
                                  turret_pitch_accel_degrees_us * 0.5f * 0.0174532924f * 0.000277777785f,
                                  turret_gunner_pitch_max_speed_us * 0.5f * 0.0174532924f * 0.0166666675f);
                if ((u32)(self[0x43] - 4) < 2 && (self[0x60] & 2)) {
                    fe_func_003C3A10(self, 0, 0, 6);
                }
            } else {
                if (fe_func_0038CAD0(v + 0xE0)) {
                    fe_func_003C2F58(self, 0, &d);
                    fe_func_003C2F58(self, 1, &e);
                    fe_func_0038CDF8(&f, &d, &e, 0.5f);
                    vec_sub_ba(&g, q, &f);
                    r6 = fe_func_0038D160(g.x, g.y);
                    *(f32 *)(v + 0xD8) = fe_func_0038DAB8(r6, fe_func_003824E0(-0.0872664601f, 0.0872664601f));
                    r7 = fe_func_0038D160(fe_func_0038CED8(&g), g.z);
                    *(f32 *)(v + 0xDC) = fe_func_0038DAB8(r7, fe_func_003824E0(-0.0872664601f, 0.0872664601f));
                    *(s32 *)(v + 0xE0) = fe_func_00382498(0x1E, 0x3C);
                }
                angle_approach(self + 0xF8, v + 0xC0, 0, *(f32 *)(v + 0xD8),
                                  turret_yaw_accel_degrees_us * 0.5f * 0.0174532924f * 0.000277777785f,
                                  turret_yaw_accel_degrees_us * 0.5f * 0.0174532924f * 0.000277777785f,
                                  turret_gunner_yaw_max_speed_us * 0.699999988f * 0.0174532924f * 0.0166666675f);
                angle_approach(v + 0xA0, v + 0xC4, 0, *(f32 *)(v + 0xDC),
                                  turret_pitch_accel_degrees_us * 0.5f * 0.0174532924f * 0.000277777785f,
                                  turret_pitch_accel_degrees_us * 0.5f * 0.0174532924f * 0.000277777785f,
                                  turret_gunner_pitch_max_speed_us * 0.699999988f * 0.0174532924f * 0.0166666675f);
                if ((u32)(self[0x43] - 4) >= 2) {
                    if (*(s32 *)(v + 0xB0) == 0) {
                        fe_func_003C3A10(self, 4, 0, 1);
                    } else {
                        fe_func_003C3A10(self, 5, 0, 1);
                    }
                }
            }
            *(f32 *)(v + 0x1B8) = *(f32 *)(v + 0x138) = -*(f32 *)(v + 0xA0);
            joint_layer_drive(self, v + 0xF0, 2, 0.0299999993f, 0.300000012f);
            joint_layer_drive(self, v + 0x170, 3, 0.0299999993f, 0.300000012f);
            if (self[0x43] == 5) {
                if (anim_frame_reached_us(self, 1.0f)) {
                    fe_func_00382760(&d, 1.0f, *(f32 *)(self + 0xF8), *(f32 *)(v + 0xA0));
                    fe_func_003C2F58(self, 0, &e);
                    energy_l04_bolt_spawn(self, (f32)v[0x44] * 0.100000001f, &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    fe_func_003A52A0(1, 0, self);
                    *(s32 *)(v + 0xB0) = 0;
                    for (i = 0; i < 5; i++) {
                        *(vu0_q *)&g = 0;
                        g.x = fe_func_003824E0(-1.0f, 1.0f);
                        g.y = fe_func_003824E0(-1.0f, 1.0f);
                        g.z = fe_func_003824E0(-1.0f, 1.0f);
                        f = g;
                        fe_func_0038CF68(&f, &f, fe_func_0038CEA8(&d) * 0.649999976f);
                        vec_add_ab(&f, &d, &f);
                        fe_func_0038CF68(&f, &f, fe_func_003824E0(0.0500000045f, 0.100000009f));
                        particle_spawn_velocity_sprite(&e, &f, 0x5F2F4F6F, fe_func_00382498(5, 10), 50000.0f);
                    }
                    fe_func_0038CF68(&d, &d, 0.00833333377f);
                    particle_spawn_velocity_sprite(&e, &d, 0x2F4F7F7F, fe_func_00382498(4, 7), 500000.0f);
                } else if (self[0x60] & 2) {
                    fe_func_003C3A10(self, 4, 0, 1);
                }
            } else if (self[0x43] == 4) {
                if (anim_frame_reached_us(self, 1.0f)) {
                    fe_func_00382760(&d, 1.0f, *(f32 *)(self + 0xF8), *(f32 *)(v + 0xA0));
                    fe_func_003C2F58(self, 1, &e);
                    energy_l04_bolt_spawn(self, (f32)v[0x44] * 0.100000001f, &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    fe_func_003A52A0(1, 0, self);
                    *(s32 *)(v + 0xB0) = 1;
                    for (i = 0; i < 5; i++) {
                        *(vu0_q *)&g = 0;
                        g.x = fe_func_003824E0(-1.0f, 1.0f);
                        g.y = fe_func_003824E0(-1.0f, 1.0f);
                        g.z = fe_func_003824E0(-1.0f, 1.0f);
                        f = g;
                        fe_func_0038CF68(&f, &f, fe_func_0038CEA8(&d) * 0.649999976f);
                        vec_add_ab(&f, &d, &f);
                        fe_func_0038CF68(&f, &f, fe_func_003824E0(0.0500000045f, 0.100000009f));
                        particle_spawn_velocity_sprite(&e, &f, 0x5F2F4F6F, fe_func_00382498(5, 10), 50000.0f);
                    }
                    fe_func_0038CF68(&d, &d, 0.00833333377f);
                    particle_spawn_velocity_sprite(&e, &d, 0x2F4F7F7F, fe_func_00382498(4, 7), 500000.0f);
                } else if (self[0x60] & 2) {
                    fe_func_003C3A10(self, 5, 0, 1);
                }
            }
        } else {
            if ((u32)(self[0x43] - 4) < 2 && (self[0x60] & 2)) {
                fe_func_003C3A10(self, 0, 0, 6);
            }
            h = *(u8 **)(moby_array_base_marcadia_us[*(s32 *)(v + 0xD0)].p68 + 0x11C);
            if (h != 0) {
                *(u8 **)(v + 0xD4) = h;
                turret_place_gunner(self, v, &a);
            }
        }
        return;
    }
}
/* localdecomp:end func_L04_003CF6C8 */
