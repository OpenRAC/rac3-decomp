#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L08_003A3118 */
/* Aquatos boss state update at 60 Hz. */
typedef int u128_t __attribute__((mode(TI)));
typedef union { f32 f[4]; s32 i[4]; u128_t q; } __attribute__((aligned(16))) V4;

extern u8 *moby_array_base_aquatos_us;
extern u8 *cuboids_aquatos_us;
extern f32 amoeboid_spit_speed_us;
__asm__(".extern D_L08_001DE2D8, 4");
extern u8 *particle_type_textures_aquatos_us[];
extern s32 hero_moby[];
extern u8 spark_zero_velocity_us[8];

extern s32 amoeboid_tick(void *);
extern s32 moby_substate_entered(u8 *);
extern s32 moby_state_entered(u8 *);
extern s32 func_0037E208(s32, s32);
extern s32 moby_is_triggered(void *);
extern f32 *func_0037E0B8(void *);
extern s32 func_003883C8(void *);
extern s32 func_00388398(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern s32 enemy_knockback_update(u8 *, void *);
extern void amoeboid_die(void *m);
extern void func_003BDA38(void *, s32, void *);
extern void func_003BD9A0(u8 *, s32, void *);
extern void blast_pieces_spawn_us(u8 *owner, void *direction, f32 *position, f32 radius, f32 damage, s32 sparks,
                       s32 flashes, s32 smoke, f32 glow, f32 white, f32 cutoff, f32 scale, s32 sound,
                       f32 blast, s32 shake, s32 debris, s32 quality, u8 channels, s32 flags);
extern void *func_L01_0032FE90(vu0_q *pos, s32 notify, s32 w20, s32 w24, s32 w28, s32 w2C, s16 h32, s16 h30,
                        f32 scale, f32 last, f32 f6C, f32 f68,
                        s16 h18, s16 h1C, s16 h1A, s16 h1E, s16 h16, s16 h3C, s32 w64, s32 owner,
                        s32 u0, s32 u1, s32 u2, s32 u3, s32 u4, s32 u5,
                        s32 w58, s32 w5C, s32 w60, s16 h36);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_003BD360(void *);
extern void amoeboid_destroy_group_minions(void *);
extern void amoeboid_upkeep_us(void *);
extern f32 func_0037E2A8(void);
extern f32 func_0037E250(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern s32 point_in_shape_group(void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_step_facing_point(u8 *, void *);
extern s32 walker_step(void *, void *, f32);
extern f32 angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00388800(void *, void *);
extern s32 walker_follow_path_by_index(u8 *, s32);
extern void func_00388830(void *, void *, f32);
extern s32 ball_damage_pushed(void *owner, f32 *start, f32 radius, s32 queryMode,
                             f32 distance, f32 scale, s32 first, s32 second, s32 mode);
extern void func_003BF6A8(void *, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 func_00389380(f32, f32);
extern s32 walker_turn_towards(u8 *, f32);
extern s32 walker_step_with_params(u8 *, void *, s32, f32, f32, f32, f32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern void amoeboid_spit_us(u8 *, void *, void *, s32, s32, f32);
extern s32 particle_spawn_tuned_puff_us(void *, void *, f32, s32);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);

#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S32(p, o) (((struct { u8 _p[o]; s32 v; } *)(p))->v)
#define F32(p, o) (((struct { u8 _p[o]; f32 v; } *)(p))->v)
#define P8(p, o) (((struct { u8 _p[o]; u8 *v; } *)(p))->v)
#define Q(p, o) (((struct { u8 _p[o]; u128_t v; } *)(p))->v)
typedef struct { s16 a; s16 n; u8 p[0xC]; s32 *list; u8 q[0x1C]; } R30;
/* The level loader places count entries after the 0x30-byte header. */
typedef struct {
    s32 count;
    u8 pad4[0x2C];
    R30 entries[0];
} GroupTable;
extern u8 *level_areas_aquatos_us;

static inline R30 *rec_of(u8 *st) {
    return (R30 *)(level_areas_aquatos_us + S32(st, 0x334) * sizeof(R30) + sizeof(GroupTable));
}

static inline void restore_flags(u8 *a) {
    u8 *m = *(u8 **)(a + 0x24);
    U16(a, 0x34) &= ~0x41;
    U16(a, 0x34) |= U16(m, 0x44) & 0x1000;
    S32(a, 0x98) = S32(m, 0x10);
}

void amoeboid_update_us(u8 *a) {
    V4 v90;
    V4 m[4];
    V4 vE0;
    V4 vF0;
    V4 v100;
    V4 v110;
    V4 v120;
    V4 v130;
    V4 v140;
    u8 *st = *(u8 **)(a + 0x68);
    s32 ok;
    s32 ok0;
    s32 t;
    s32 n2, n;
    u8 *p;
    u8 *q, *q0, *q6;
    u8 *e;
    u8 *rot;
    f32 ang, r, r2, d;

    if (amoeboid_tick(a) != 0) {
        func_003BD360(a);
        return;
    }

    switch (U8(a, 0x95)) {
    case 0:
        if (moby_substate_entered(a) != 0) {
            S16(st, 0x2D6) = S16(st, 0x34A) != -1 ? S16(st, 0x34A) : func_0037E208(0, 40);
        }
        if (S32(st, 0x318) == -1) {
            ok0 = 1;
        } else {
            ok0 = moby_is_triggered(moby_array_base_aquatos_us + (S32(st, 0x318) << 8)) != 0;
        }
        if (S32(st, 0x320) != -1) {
            u8 *o = moby_array_base_aquatos_us + (S32(st, 0x320) << 8);
            f32 *hp = func_0037E0B8(o);
            if (o == 0 || U8(o, 0x20) == 0xFE || U8(o, 0x20) == 0xFD || (hp != 0 && *hp <= 0.0f)) {
                ok0 = 1;
            } else ok0 = 0;
        }
        if (S16(st, 0x234) == 1 && ok0 && func_003883C8(st + 0x2D6) != 0) {
            moby_set_state(a, 4, 2);
            if (U8(a, 0x43) != 5) {
                func_003BE4F0(a, 5, 0, 10);
            }
            if (S32(st, 0x308) != -1) {
                moby_set_state(a, 3, -1);
            } else if (S32(st, 0x338) == 1) {
                moby_set_state(a, 7, -1);
                if (U8(a, 0x43) != 10) {
                    func_003BE4F0(a, 10, 0, 10);
                }
            } else if (rec_of(st)->n != 0) {
                moby_set_state(a, 6, -1);
            } else if (S32(st, 0x328) != -1) {
                moby_set_state(a, 5, -1);
            }
        } else if (S32(st, 0x2D8) != 0 && func_003883C8(st + 0x2D6) != 0) {
            moby_set_state(a, 2, 1);
            S32(st, 0x2D8) = 0;
            if (S32(st, 0x2D0) < 300) {
                S32(st, 0x2D0) = func_0037E208(480, 600);
            }
        }
        break;
    case 1:
        if (S16(st, 0x234) == 1) {
            moby_set_state(a, 4, 2);
        } else if (S32(st, 0x2D0) == 0) {
            moby_set_state(a, 1, 0);
        }
        break;
    case 2:
        restore_flags(a);
        if (S16(st, 0x234) != 1 && moby_substate_entered(a) == 0 && U8(a, 0x20) != 10 && U8(a, 0x20) != 12) {
            if (U8(a, 0x21) != 0xFF) {
                alert_group_e81e0(U8(a, 0x21), 0);
            }
            if (U8(a, 0x43) != 5) {
                func_003BE4F0(a, 5, 0, 10);
            }
            moby_set_state(a, 13, 0);
            S32(st, 0x2D0) = func_0037E208(580, 600);
        }
        break;
    case 3:
        t = enemy_knockback_update(a, st + 0x160);
        if (F32(st, 0x30) <= 0.0f) {
            amoeboid_die(a);
            func_003BDA38(a, 2, &v90);
            blast_pieces_spawn_us(a, spark_zero_velocity_us, (f32 *)&v90, 0.0f, 0.0f, 10, 0, 0x10, 0.0f, 0.0f, 9.0f, 1.0f, -1,
                              0.0f, 0, 9, -1, 0, 0x1010001);
            func_L01_0032FE90(&v90.q, 0, 0x19, 0x14, 0x14, 0x14, 0x19, 0, 1.25f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_0039FE80(0, 0, a);
            func_003BD360(a);
            return;
        }
        if (t & 2) {
            if (S16(st, 0x234) == 1) {
                moby_set_state(a, 4, 2);
                if (U8(a, 0x43) != 5) {
                    func_003BE4F0(a, 5, 0, 10);
                }
                if (S32(st, 0x338) == 1) {
                    moby_set_state(a, 7, -1);
                    if (U8(a, 0x43) != 10) {
                        func_003BE4F0(a, 10, 0, 10);
                    }
                } else if (rec_of(st)->n != 0) {
                    moby_set_state(a, 6, -1);
                } else if (S32(st, 0x328) != -1) {
                    moby_set_state(a, 5, -1);
                }
            } else {
                moby_set_state(a, 2, 1);
                S32(st, 0x2D0) = func_0037E208(580, 600);
            }
        }
        break;
    }

    switch (U8(a, 0x20)) {
    case 1:
        if ((U8(a, 0x60) & 2) && S32(st, 0x2DC) == 0) {
            if (U8(a, 0x43) != 5) {
                func_003BE4F0(a, 5, 0, 10);
            }
            moby_set_state(a, 13, -1);
        }
        break;
    case 13:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            ang = func_0037E2A8();
            r = func_0037E250(4.0f, 8.0f);
            qzero(st + 0x2F0);
            F32(st, 0x2F0) = func_00388960(ang) * r;
            F32(st, 0x2F4) = func_00388978(ang) * r;
            vec_add_ab(st + 0x2F0, st + 0x2F0, st + 0x2E0);
            if (S32(st, 0x30C) != -1 && point_in_shape_group((st + 0x2F0), S32(st, 0x30C)) == 0) {
                Q(st, 0x2F0) = Q(st, 0x2E0);
            }
            S32(st, 0x304) = func_0037E208(300, 530);
            walker_set_params(a, 0.002777777845f, 0.06666667014f, 0.001260515652f, 0.1047197655f);
        }
        if (S32(st, 0x3D0) != 0) {
            walker_step_facing_point(a, (st + 0x2F0));
        } else {
            walker_step(a, st + 0x2F0, F32(a, 0xF8));
            rot = a + 0xF8;
            angle_approach(rot, func_00388A28(F32(st, 0x2F0) - F32(a, 0x10), F32(st, 0x2F4) - F32(a, 0x14)),
                              0.001260515652f, 0.001260515652f, 0.01745329425f, st + 0x300, 0);
        }
        if (func_00388800(a + 0x10, (st + 0x2F0)) < 0.75f) {
            ang = func_0037E2A8();
            r = func_0037E250(2.0f, 6.0f);
            qzero(st + 0x2F0);
            F32(st, 0x2F0) = func_00388960(ang) * r;
            F32(st, 0x2F4) = func_00388978(ang) * r;
            vec_add_ab(st + 0x2F0, st + 0x2F0, st + 0x2E0);
            if (S32(st, 0x30C) != -1 && point_in_shape_group((st + 0x2F0), S32(st, 0x30C)) == 0) {
                Q(st, 0x2F0) = Q(st, 0x2E0);
            }
        }
        if (func_00388398(st + 0x304) != 0) {
            if (U8(a, 0x43) != 1) {
                func_003BE4F0(a, 1, 0, 10);
            }
            moby_set_state(a, 1, -1);
        }
        break;
    case 3:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            S32(st, 0xA8) |= 0x400;
            walker_set_params(a, 0.006666666828f, 0.1875000149f, 0.00698131742f, 0.209439531f);
        }
        if (walker_follow_path_by_index(a, S32(st, 0x308)) != 0
            || (func_00388800(a + 0x10, st + 0x220) < 6.0f && S32(st, 0x230) == hero_moby[0])) {
            S32(st, 0x308) = -1;
            moby_set_state(a, 4, -1);
            if (rec_of(st)->n != 0) {
                moby_set_state(a, 6, -1);
            } else if (S32(st, 0x328) != -1) {
                moby_set_state(a, 5, -1);
            }
            if (S32(st, 0x338) == 1) {
                moby_set_state(a, 7, -1);
                if (U8(a, 0x43) != 10) {
                    func_003BE4F0(a, 10, 0, 10);
                }
            }
            S32(st, 0xA8) &= ~0x400;
            S32(st, 0xAC) = S32(st, 0x330);
        }
        break;
    case 7:
        if (moby_state_entered(a) != 0) {
            walker_set_params(a, 0.002777777845f, 0.03333333507f, 0.00698131742f, 0.209439531f);
        }
        func_003BD9A0(a, 0, m);
        {
        V4 *pv = &v90;
        v90.q = m[1].q;
        vE0.q = m[3].q;
        func_00388830(&vF0, pv, -0.85f);
        func_00388830(&v100, pv, -2.0f);
        func_00388830(&v110, pv, -3.5f);
        func_00388830(&v120, pv, -7.5f);
        }
        vec_add_ba(&vF0, &vF0, &vE0);
        vec_add_ba(&v100, &v100, &vE0);
        vec_add_ba(&v110, &v110, &vE0);
        vec_add_ab(&v120, &v120, &vE0);
        vF0.f[2] -= 0.1f;
        v100.f[2] -= 0.1f;
        func_00388830(&v130, &m[1], -(func_0037E250(20.0f, 25.0f) * 0.0166666675f));
        ball_damage_pushed(a, vF0.f, 0.5f, 0x10001, (f32)U8(st, 0x45), 1.0f, 0, 1, 0);
        ball_damage_pushed(a, v100.f, 0.75f, 0x10001, (f32)U8(st, 0x45), 1.0f, 0, 1, 0);
        ball_damage_pushed(a, v110.f, 0.75f, 0x10001, (f32)U8(st, 0x45), 1.0f, 0, 1, 0);
        for (n = 0; n < 3; n++) {
            func_003BF6A8(&vE0, 0.1f);
            func_003BF6A8(&v130, 0.02f);
            r = func_0037E250(0.4f, 0.6f) * 210000.0f;
            r2 = func_0037E250(1.0f, 1.5f) * 210000.0f;
            particle_spawn_flame(&vE0, &v130, 10, 0x808080, 0x1E, 0x7F, 0x20, 0, r, r2, rand_range_signed(0.0f, 0.002f));
        }
        for (n2 = 2; n2 >= 0; n2--) {
            func_003BF6A8(&vE0, 0.1f);
            func_003BF6A8(&v130, 0.02f);
            r = func_0037E250(0.4f, 0.6f) * 210000.0f;
            r2 = func_0037E250(1.0f, 1.5f) * 210000.0f;
            e = particle_spawn_flame(&vE0, &v130, 10, 0x800000, 0x1E, 0x7F, 0x60, 0, r, r2, rand_range_signed(0.0f, 0.002f));
            if (e != 0) {
                e[2] = particle_type_textures_aquatos_us[0x5C / 4][0];
            }
        }
        if (func_00388800((a + 0x10), (st + 0x220)) > 7.0f) {
            walker_step_facing_point(a, (st + 0x220));
        } else if (func_00388800((a + 0x10), (st + 0x220)) < 6.0f) {
            v140.f[0] = func_00388960(func_00389380(F32(a, 0xF8), 3.1415927f)) * 6.0f;
            v140.f[1] = func_00388978(func_00389380(F32(a, 0xF8), 3.1415927f)) * 6.0f;
            v140.i[2] = 0;
            vec_add_ab(&v140, &v140, a + 0x10);
            walker_turn_towards(a, func_00388A28(F32(st, 0x220) - F32(a, 0x10), F32(st, 0x224) - F32(a, 0x14)));
            walker_step_with_params(a, &v140, 0x10, func_00388A28(v140.f[0] - F32(a, 0x10), v140.f[1] - F32(a, 0x14)), -1.0f, -1.0f, -1.0f);
        }
        break;
    case 4:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            walker_set_params(a, 0.004444444552f, 0.125f, 0.00698131742f, 0.209439531f);
        }
        walker_step_facing_point(a, st + 0x220);
        if (func_00388800(a + 0x10, st + 0x220) < 10.0f) {
            moby_set_state(a, 11, -1);
            if (U8(a, 0x43) != 20) {
                func_003BE4F0(a, 20, 0, 10);
            }
            if (S16(P8(st, 0x230), 0xAA) == 0x1969 && func_00388800(a + 0x10, P8(st, 0x230) + 0x10) < 5.0f) {
                moby_set_state(a, 9, -1);
                if (U8(a, 0x43) != 9) {
                    func_003BE4F0(a, 9, 0, 6);
                }
            }
        }
        break;
    case 6:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            walker_set_params(a, 0.004444444552f, 0.125f, 0.00698131742f, 0.209439531f);
            q0 = cuboids_aquatos_us + (*rec_of(st)->list << 7);
            *(u128_t *)(st + 0x2F0) = *(u128_t *)(q0 + 0x30);
            *(u8 **)(st + 0x34C) = q0;
            for (n2 = 0; n2 < ((GroupTable *)level_areas_aquatos_us)->entries[S32(st, 0x334)].n; n2++) {
                q6 = cuboids_aquatos_us + (((GroupTable *)level_areas_aquatos_us)->entries[S32(st, 0x334)].list[n2] << 7);
                d = func_00388800(q6 + 0x30, st + 0x220);
                if ((func_00388800((st + 0x2F0), st + 0x220) < d || func_00388800((a + 0x10), (st + 0x2F0)) < 2.0f)
                    && func_00388800((a + 0x10), q6 + 0x30) > 2.0f) {
                    Q(st, 0x2F0) = Q(q6, 0x30);
                    P8(st, 0x34C) = q6;
                }
            }
            if (S32(st, 0x340) != 0) {
                moby_set_state(a, 14, -1);
                if (U8(a, 0x43) != 20) {
                    func_003BE4F0(a, 20, 0, 10);
                }
            }
        }
        if (fabs_asm(F32(a, 0x18) - F32(st, 0x2F8)) > 0.75f) {
            if (abs_asm(F32(a, 0x18) - func_003BE7F0(a + 0x10, 0, 0, 0.5f) > 0.75f)) {
                func_003BEBF8(&F32(a, 0x18), F32(st, 0x2F8), 0.03333333507f);
            }
        }
        walker_step_facing_point(a, (st + 0x2F0));
        if (func_00388800((a + 0x10), (st + 0x2F0)) < 1.0f) {
            moby_set_state(a, 11, -1);
            if (U8(a, 0x43) != 20) {
                func_003BE4F0(a, 20, 0, 10);
            }
        }
        break;
    case 14:
        if (moby_state_entered(a) != 0) {
            S16(st, 0x348) = S32(st, 0x344);
            amoeboid_destroy_group_minions(a);
        }
        if (fabs_asm(F32(a, 0x18) - F32(st, 0x2F8)) > 0.75f) {
            if (abs_asm(F32(a, 0x18) - func_003BE7F0(a + 0x10, 0, 0, 0.5f) > 0.75f)) {
                func_003BEBF8(&F32(a, 0x18), F32(st, 0x2F8), 0.03333333507f);
            }
        }
        walker_step_with_params(a, st + 0x2F0, 0x10, func_00388A28(F32(st, 0x2F0) - F32(a, 0x10), F32(st, 0x2F4) - F32(a, 0x14)), -1.0f, -1.0f, -1.0f);
        walker_turn_towards(a, func_00388A28(F32(st, 0x220) - F32(a, 0x10), F32(st, 0x224) - F32(a, 0x14)));
        if (U8(a, 0x21) == 0xFF) {
            ok = 1;
        } else {
            ok = U8(a, 0xBC) == 0;
        }
        if (func_003883C8(st + 0x348) != 0 && ok) {
            if (U8(a, 0x21) != 0xFF) {
                alert_group_e81e0(U8(a, 0x21), 1);
            }
            F32(a, 0x48) = 1.0f;
            moby_set_state(a, 15, -1);
            if (U8(a, 0x43) != 22) {
                func_003BE4F0(a, 22, 0, 2);
            }
        }
        if (U8(a, 0x42) == 3 && (U8(a, 0x60) & 2) && U8(a, 0x43) != 20) {
            func_003BE4F0(a, 20, 0, 6);
        }
        break;
    case 15:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
        }
        if (fabs_asm(F32(a, 0x18) - F32(st, 0x2F8)) > 0.75f) {
            if (abs_asm(F32(a, 0x18) - func_003BE7F0(a + 0x10, 0, 0, 0.5f) > 0.75f)) {
                func_003BEBF8(&F32(a, 0x18), F32(st, 0x2F8), 0.03333333507f);
            }
        }
        walker_step_with_params(a, (st + 0x2F0), 0x10, func_00388A28(F32(st, 0x2F0) - F32(a, 0x10), F32(st, 0x2F4) - F32(a, 0x14)), -1.0f, -1.0f, -1.0f);
        walker_turn_towards(a, func_00388A28(F32(st, 0x220) - F32(a, 0x10), F32(st, 0x224) - F32(a, 0x14)));
        if (anim_frame_reached_us(a, 1.0f) != 0 && U8(a, 0x42) == 22) {
            func_003BDA38(a, 0, m);
            vec_sub_ab(&v90, st + 0x220, m);
            func_00388830(&v90, &v90, amoeboid_spit_speed_us * 0.0166666675f);
            amoeboid_spit_us(a, &v90, m, 0, 0, (f32)U8(st, 0x44));
        }
        if (U8(a, 0x60) & 2) {
            if (U8(a, 0x21) != 0xFF) {
                alert_group_e81e0(U8(a, 0x21), 0);
            }
            if (func_00388800(a + 0x10, (st + 0x2F0)) < 1.0f) {
                moby_set_state(a, 11, -1);
                if (U8(a, 0x43) != 20) {
                    func_003BE4F0(a, 20, 0, 10);
                }
            } else {
                moby_set_state(a, 14, -1);
                if (U8(a, 0x43) != 20) {
                    func_003BE4F0(a, 20, 0, 10);
                }
            }
        }
        break;
    case 5:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            walker_set_params(a, 0.004444444552f, 0.125f, 0.00698131742f, 0.209439531f);
        }
        p = cuboids_aquatos_us + (S32(st, 0x328) << 7) + 0x30;
        walker_step_facing_point(a, p);
        if (func_00388800(a + 0x10, p) < 1.0f) {
            moby_set_state(a, 11, -1);
            if (U8(a, 0x43) != 20) {
                func_003BE4F0(a, 20, 0, 10);
            }
            if (S16(P8(st, 0x230), 0xAA) == 0x1969 && func_00388800(a + 0x10, P8(st, 0x230) + 0x10) < 5.0f) {
                moby_set_state(a, 9, -1);
                if (U8(a, 0x43) != 9) {
                    func_003BE4F0(a, 9, 0, 6);
                }
            }
        }
        break;
    case 8:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            walker_set_params(a, 0.004444444552f, 0.125f, 0.00698131742f, 0.209439531f);
        }
        v90.f[0] = func_00388960(func_00389380(F32(a, 0xF8), 3.1415927f)) * 6.0f;
        v90.f[1] = func_00388978(func_00389380(F32(a, 0xF8), 3.1415927f)) * 6.0f;
        v90.i[2] = 0;
        vec_add_ab(&v90, &v90, a + 0x10);
        walker_turn_towards(a, func_00388A28(F32(st, 0x220) - F32(a, 0x10), F32(st, 0x224) - F32(a, 0x14)));
        walker_step_with_params(a, &v90, 0x10, func_00388A28(v90.f[0] - F32(a, 0x10), v90.f[1] - F32(a, 0x14)), -1.0f, -1.0f, -1.0f);
        if (func_00388800(a + 0x10, st + 0x220) > 6.0f || U16(a, 0x96) >= 0xB5 || S32(st, 0xF0) >= 6) {
            moby_set_state(a, 11, -1);
            if (U8(a, 0x43) != 20) {
                func_003BE4F0(a, 20, 0, 10);
            }
            if (S16(P8(st, 0x230), 0xAA) == 0x1969 && func_00388800(a + 0x10, P8(st, 0x230) + 0x10) < 5.0f) {
                moby_set_state(a, 9, -1);
                if (U8(a, 0x43) != 9) {
                    func_003BE4F0(a, 9, 0, 6);
                }
            }
        }
        break;
    case 9:
        walker_turn_towards(a, func_00388A28(F32(st, 0x220) - F32(a, 0x10), F32(st, 0x224) - F32(a, 0x14)));
        if (U8(a, 0x60) & 2) {
            moby_set_state(a, 10, -1);
            if (U8(a, 0x43) != 10) {
                func_003BE4F0(a, 10, 0, 3);
            }
        }
        break;
    case 10:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
        }
        walker_turn_towards(a, func_00388A28(F32(st, 0x220) - F32(a, 0x10), F32(st, 0x224) - F32(a, 0x14)));
        func_003BD9A0(a, 0, m);
        vE0.q = m[1].q;
        func_00388830(&vE0, &vE0, -0.1333333403f);
        func_003BDA38(a, 0, &v90);
        particle_spawn_tuned_puff_us(&v90, &vE0, 10.0f, 0);
        particle_spawn_tuned_puff_us(&v90, &vE0, 10.0f, 0);
        ball_damage_pushed_at_joint(a, 0, 1.5f, 0x10001, (f32)U8(st, 0x45), 1.5f, 0, 1, 0);
        if (U8(a, 0x60) & 2) {
            moby_set_state(a, 8, -1);
            if (U8(a, 0x43) != 8) {
                func_003BE4F0(a, 8, 0, 15);
            }
        }
        break;
    case 11:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            S16(st, 0x348) = S32(st, 0x344);
        }
        if (P8(st, 0x34C) != 0 && fabs_asm(F32(a, 0x18) - F32(P8(st, 0x34C), 0x38)) > 0.75f) {
            if (abs_asm(F32(a, 0x18) - func_003BE7F0(a + 0x10, 0, 0, 0.5f) > 0.75f)) {
                func_003BEBF8(&F32(a, 0x18), F32(P8(st, 0x34C), 0x38), 0.03333333507f);
            }
        }
        if (S32(st, 0x328) != -1) {
            q = cuboids_aquatos_us + (S32(st, 0x328) << 7);
            if (fabs_asm(F32(a, 0x18) - F32(q, 0x38)) > 0.5f && fabs_asm(F32(a, 0x18) - F32(q, 0x38)) > 0.75f) {
                if (abs_asm(F32(a, 0x18) - func_003BE7F0(a + 0x10, 0, 0, 0.5f) > 0.75f)) {
                    func_003BEBF8(&F32(a, 0x18), F32(q, 0x38), 0.03333333507f);
                }
            }
        }
        walker_turn_towards(a, func_00388A28(F32(st, 0x220) - F32(a, 0x10), F32(st, 0x224) - F32(a, 0x14)));
        if (U8(a, 0x21) == 0xFF) {
            ok = 1;
        } else {
            ok = U8(a, 0xBC) == 0;
        }
        if (func_003883C8(st + 0x348) != 0 && ok) {
            if (U8(a, 0x21) != 0xFF) {
                alert_group_e81e0(U8(a, 0x21), 1);
            }
            moby_set_state(a, 12, -1);
            if (U8(a, 0x43) != 22) {
                func_003BE4F0(a, 22, 0, 2);
            }
        }
        break;
    case 12:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            if (U8(a, 0x43) != 22) {
                func_003BE4F0(a, 22, 0, 2);
            }
        }
        if (anim_frame_reached_us(a, 1.0f) != 0 && U8(a, 0x42) == 22) {
            func_003BDA38(a, 0, m);
            vec_sub_ab(&v90, st + 0x220, m);
            func_00388830(&v90, &v90, amoeboid_spit_speed_us * 0.0166666675f);
            amoeboid_spit_us(a, &v90, m, 0, 0, 5.0f);
        }
        if (P8(st, 0x34C) != 0) {
            if (fabs_asm(F32(a, 0x18) - F32(P8(st, 0x34C), 0x38)) > 1.5f && fabs_asm(F32(a, 0x18) - F32(P8(st, 0x34C), 0x38)) > 0.75f) {
                if (abs_asm(F32(a, 0x18) - func_003BE7F0(a + 0x10, 0, 0, 0.5f) > 0.75f)) {
                    func_003BEBF8(&F32(a, 0x18), F32(P8(st, 0x34C), 0x38), 0.03333333507f);
                }
            }
        }
        if (S32(st, 0x328) != -1) {
            q = cuboids_aquatos_us + (S32(st, 0x328) << 7);
            if (fabs_asm(F32(a, 0x18) - F32(q, 0x38)) > 0.5f && fabs_asm(F32(a, 0x18) - F32(q, 0x38)) > 0.75f) {
                if (abs_asm(F32(a, 0x18) - func_003BE7F0(a + 0x10, 0, 0, 0.5f) > 0.75f)) {
                    func_003BEBF8(&F32(a, 0x18), F32(q, 0x38), 0.03333333507f);
                }
            }
        }
        walker_turn_towards(a, func_00388A28(F32(st, 0x220) - F32(a, 0x10), F32(st, 0x224) - F32(a, 0x14)));
        if (U8(a, 0x60) & 2) {
            if (U8(a, 0x21) != 0xFF) {
                alert_group_e81e0(U8(a, 0x21), 0);
            }
            moby_set_state(a, 4, -1);
            if (U8(a, 0x43) != 5) {
                func_003BE4F0(a, 5, 0, 15);
            }
            if (func_00388800((a + 0x10), st + 0x220) < 7.0f) {
                moby_set_state(a, 8, -1);
                if (U8(a, 0x43) != 8) {
                    func_003BE4F0(a, 8, 0, 15);
                }
            }
            if (S32(st, 0x328) != -1) {
                if (func_00388800((a + 0x10), cuboids_aquatos_us + (S32(st, 0x328) << 7) + 0x30) < 1.5f) {
                    moby_set_state(a, 11, -1);
                    if (U8(a, 0x43) != 20) {
                        func_003BE4F0(a, 20, 0, 10);
                    }
                } else {
                    if (U8(a, 0x43) != 5) {
                        func_003BE4F0(a, 5, 0, 15);
                    }
                    moby_set_state(a, 5, -1);
                }
            }
            if (rec_of(st)->n != 0) {
                moby_set_state(a, 6, -1);
            }
        }
        break;
    }
    amoeboid_upkeep_us(a);
}
/* localdecomp:end func_L08_003A3118 */
