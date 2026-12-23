#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L08_0039D188 (src/levels/08_aquatos/L08_0039D188.c) */
#include "vu0.h"

/* localdecomp:start func_L08_0039B6B8 */
extern s32 game_mode_current_aquatos_us;
extern s32 level_current_us;
extern u8 *D_L08_001DF21C_0039B6B8;
extern s32 D_L08_001F1FC0_0039B6B8[];
extern s32 hero_moby[];
extern u8 hero_us[];

extern s32 func_L08_0039C930_0039B6B8(u8 *);
extern void moby_sounds_stop(u8 *, s32);
extern s32 moby_substate_entered(u8 *);
extern s32 moby_state_entered(u8 *);
extern s16 func_0037E208(s32, s32);
extern s32 moby_is_triggered();
extern s32 func_003883C8(void *);
extern void func_003BE4F0(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void splitter_medium_split_us(u8 *);
extern void splitter_medium_burst_us(u8 *);
extern void splitter_medium_death_puff(u8 *);
extern void splitter_medium_visuals_us(u8 *);
extern void splitter_medium_trail_us(u8 *);
extern void func_003BD360(u8 *);
extern f32 func_003BE7F0(f32, void *, s32, s32);
extern void func_003BEC60(void *, f32, f32, f32, f32, void *);
extern f32 func_0037E2A8(void);
extern f32 func_0037E250(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void walker_set_params(f32, f32, f32, f32, u8 *);
extern void func_00388830(f32, void *, void *);
extern void walker_frame_move_to(u8 *, void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);
extern void func_00389158(void *, void *, void *, f32);
extern void walker_step(f32, u8 *, void *);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern f32 func_00388800(void *, void *);
extern f32 moby_anim_frame_number(u8 *);
extern s32 anim_frame_reached_us(f32, u8 *);
extern void walker_move_by(u8 *, void *);
extern void walker_step_facing_point(u8 *, void *);
extern void ball_damage_pushed_at_joint(u8 *, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 func_00389380(f32, f32);
extern void launch_start(f32, u8 *, void *, s32, s32, s32);
extern s32 launch_step(u8 *, void *);

/* Field access through a struct member, as the original's structs give: gcc 2.95's alias
 * analysis (MEM_IN_STRUCT_P against a fixed scalar) lets the scheduler move global loads
 * above these stores, as retail does. */

static inline void restore_flags(u8 *a) {
    u8 *m = *(u8 **)(a + 0x24);
    (((struct { u8 _p[0x34]; u16 v; } *)(a))->v) &= ~0x41;
    (((struct { u8 _p[0x34]; u16 v; } *)(a))->v) |= (((struct { u8 _p[0x44]; u16 v; } *)(m))->v) & 0x1000;
    (((struct { u8 _p[0x98]; s32 v; } *)(a))->v) = (((struct { u8 _p[0x10]; s32 v; } *)(m))->v);
}

/* Per-frame update of a walking enemy moby on Aquatos: runs a switch on its state (walking,
 * turning, a thrown or flying state that frees it when it leaves the 2-1021 range, and others),
 * then calls `splitter_medium_visuals_us`. */
void splitter_medium_update(u8 *a) {
    vu0_v4 v;
    vu0_v4 d;
    vu0_v4 s;
    vu0_v4 dir;
    u8 *st = *(u8 **)(a + 0x68);
    u8 *m;
    s32 t;
    s32 ok;
    f32 ang, r, f, g, q;
    u8 *rot;
    u8 *rot3;
    f32 *pz;
    u8 *h;

    if (func_L08_0039C930_0039B6B8(a) != 0) goto kill;

    if (game_mode_current_aquatos_us == 2) {
        if (((((struct { u8 _p[0x34]; u8 v; } *)(a))->v) ^ 1) & 1) {
            (((struct { u8 _p[0x98]; s32 v; } *)(a))->v) = 0;
            (((struct { u8 _p[0x34]; u16 v; } *)(a))->v) = ((((struct { u8 _p[0x34]; u16 v; } *)(a))->v) | 0x41) & ~0x1000;
            moby_sounds_stop(a, 1);
            (((struct { u8 _p[0x250]; s32 v; } *)(st))->v) = 1;
        }
        return;
    }

    if ((((struct { u8 _p[0x250]; s32 v; } *)(st))->v) != 0) {
        restore_flags(a);
        (((struct { u8 _p[0x250]; s32 v; } *)(st))->v) = 0;
    }

    switch ((((struct { u8 _p[0x95]; u8 v; } *)(a))->v)) {
    case 0:
        if (moby_substate_entered(a) != 0 && (((struct { u8 _p[0x196]; s16 v; } *)(st))->v) == 0) {
            (((struct { u8 _p[0x196]; s16 v; } *)(st))->v) = func_0037E208(0, 100);
        }
        if ((((struct { u8 _p[0x1C4]; s32 v; } *)(st))->v) == 1) {
            (((struct { u8 _p[0x98]; s32 v; } *)(a))->v) = 0;
            (((struct { u8 _p[0x34]; u16 v; } *)(a))->v) = ((((struct { u8 _p[0x34]; u16 v; } *)(a))->v) | 0x41) & ~0x1000;
            moby_sounds_stop(a, 1);
        }
        if ((((struct { u8 _p[0x174]; s16 v; } *)(st))->v) == 1 && (((struct { u8 _p[0x20]; u8 v; } *)(a))->v) != 1 && (((struct { u8 _p[0x20]; u8 v; } *)(a))->v) != 2 && func_003883C8(st + 0x196) != 0) {
            if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 0) {
                func_003BE4F0(a, 0, 0, 10);
            }
            moby_set_state(a, 7, 2);
            if ((((struct { u8 _p[0x1C4]; s32 v; } *)(st))->v) == 1) {
                restore_flags(a);
                if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 5) {
                    func_003BE4F0(a, 5, 2, 3);
                }
                (((struct { u8 _p[0x1D8]; f32 v; } *)(st))->v) = (((struct { u8 _p[0xF8]; f32 v; } *)(a))->v);
                moby_set_state(a, 6, -1);
            }
        } else if ((((struct { u8 _p[0x198]; s32 v; } *)(st))->v) != 0) {
            moby_set_state(a, 5, 1);
            (((struct { u8 _p[0x198]; s32 v; } *)(st))->v) = 0;
            if ((((struct { u8 _p[0x190]; s32 v; } *)(st))->v) < 300) {
                (((struct { u8 _p[0x190]; s32 v; } *)(st))->v) = func_0037E208(480, 600);
            }
        }
        break;
    case 4:
        if ((((struct { u8 _p[0x1C0]; s32 v; } *)(st))->v) != -1) {
            m = D_L08_001DF21C_0039B6B8 + ((((struct { u8 _p[0x1C0]; s32 v; } *)(st))->v) << 8);
            if ((((struct { u8 _p[0x1C4]; s32 v; } *)(st))->v) == 0) {
                if (m == 0 || (((struct { u8 _p[0x20]; u8 v; } *)(m))->v) == 0xFE || (((struct { u8 _p[0x20]; u8 v; } *)(m))->v) == 0xFD) {
                    restore_flags(a);
                    if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 2) {
                        func_003BE4F0(a, 2, 0, 10);
                    }
                    moby_set_state(a, 1, 2);
                }
            } else if ((((struct { u8 _p[0x1C4]; s32 v; } *)(st))->v) == 1 && moby_is_triggered(m) != 0) {
                restore_flags(a);
                if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 2) {
                    func_003BE4F0(a, 2, 0, 10);
                }
                moby_set_state(a, 1, 2);
            }
        } else if ((((struct { u8 _p[0x1C8]; s32 v; } *)(st))->v) != -1) {
            u8 *o = D_L08_001DF21C_0039B6B8 + ((((struct { u8 _p[0x1C8]; s32 v; } *)(st))->v) << 8);
            if (o == 0 || (((struct { u8 _p[0x20]; u8 v; } *)(o))->v) == 0xFE || (((struct { u8 _p[0x20]; u8 v; } *)(o))->v) == 0xFD) {
                restore_flags(a);
                if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 2) {
                    func_003BE4F0(a, 2, 0, 10);
                }
                moby_set_state(a, 1, 2);
            }
        }
        break;
    case 1:
        if ((((struct { u8 _p[0x174]; s16 v; } *)(st))->v) == 1 && (((struct { u8 _p[0x20]; u8 v; } *)(a))->v) != 1 && (((struct { u8 _p[0x20]; u8 v; } *)(a))->v) != 2) {
            if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 0) {
                func_003BE4F0(a, 0, 0, 10);
            }
            moby_set_state(a, 7, 2);
        } else if ((((struct { u8 _p[0x190]; s32 v; } *)(st))->v) == 0) {
            moby_set_state(a, 3, 0);
        }
        break;
    case 2:
        if ((((struct { u8 _p[0x174]; s16 v; } *)(st))->v) != 1 && moby_substate_entered(a) == 0) {
            moby_set_state(a, 4, 0);
            if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 0) {
                func_003BE4F0(a, 0, 0, 0);
            }
            (((struct { u8 _p[0x190]; s32 v; } *)(st))->v) = func_0037E208(580, 600);
        }
        break;
    case 3:
        if ((((struct { u8 _p[0x30]; f32 v; } *)(st))->v) <= 0.0f) {
            splitter_medium_split_us(a);
            splitter_medium_burst_us(a);
            (((struct { u8 _p[0x98]; s32 v; } *)(a))->v) = 0;
            (((struct { u8 _p[0x34]; u16 v; } *)(a))->v) |= 0x41;
            moby_set_state(a, 11, 5);
            return;
        }
        if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 0) {
            func_003BE4F0(a, 0, 0, 10);
        }
        moby_set_state(a, 7, 2);
        break;
    }

    switch ((((struct { u8 _p[0x20]; u8 v; } *)(a))->v)) {
    case 1:
        if (moby_state_entered(a) != 0) {
            if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 2) {
                func_003BE4F0(a, 2, 2, 3);
            }
            (((struct { u8 _p[0x36]; s16 v; } *)(st))->v) = 0x28;
                if (level_current_us == 0x1C) {
                    (((struct { u8 _p[0xA8]; s32 v; } *)(st))->v) |= 4;
                    (((struct { u8 _p[0x7C]; f32 v; } *)(st))->v) = (((struct { u8 _p[0x78]; f32 v; } *)(st))->v) = 0.7f;
                    (((struct { u8 _p[0x34]; u16 v; } *)(a))->v) |= 0x100;
                    (((struct { u8 _p[0x80]; f32 v; } *)(st))->v) = 12.566371f;
                    (((struct { u8 _p[0xA8]; s32 v; } *)(st))->v) |= 1;
                }
        }
        if (D_L08_001F1FC0_0039B6B8[0] != 1) {
            func_003BEC60(a + 0x18, func_003BE7F0(0.5f, a + 0x10, 0, 0), 0.0027222223579883575f, 0.0027222223579883575f, 0.13333334028720856f, st + 0x19C);
        }
        if ((((struct { u8 _p[0x60]; u8 v; } *)(a))->v) & 2) {
            moby_set_state(a, 3, -1);
            if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 1) {
                func_003BE4F0(a, 1, 0, 10);
            }
        }
    case 3:
        if ((D_L08_001F1FC0_0039B6B8[0] != 0 || (((struct { u8 _p[0x1C4]; s32 v; } *)(st))->v) == 0) && ((((struct { u8 _p[0x60]; u8 v; } *)(a))->v) & 2)) {
            if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 0) {
                func_003BE4F0(a, 0, 0, 10);
            }
            moby_set_state(a, 4, -1);
        }
        break;
    case 11:
        splitter_medium_death_puff(a);
        if ((((struct { u8 _p[0x96]; u16 v; } *)(a))->v) < 31) break;
        goto kill;
    case 4:
        if (moby_state_entered(a) != 0) {
            if (level_current_us == 0x1C) {
                (((struct { u8 _p[0xA8]; s32 v; } *)(st))->v) |= 4;
                (((struct { u8 _p[0x7C]; f32 v; } *)(st))->v) = (((struct { u8 _p[0x78]; f32 v; } *)(st))->v) = 0.7f;
                (((struct { u8 _p[0x34]; u16 v; } *)(a))->v) |= 0x100;
                (((struct { u8 _p[0x80]; f32 v; } *)(st))->v) = 12.566371f;
                (((struct { u8 _p[0xA8]; s32 v; } *)(st))->v) |= 1;
            }
            ang = func_0037E2A8();
            r = func_0037E250(4.0f, 8.0f);
            qzero(st + 0x1B0);
            (((struct { u8 _p[0x1B0]; f32 v; } *)(st))->v) = func_00388960(ang) * r;
            (((struct { u8 _p[0x1B4]; f32 v; } *)(st))->v) = func_00388978(ang) * r;
            vec_add_ab(st + 0x1B0, st + 0x1B0, st + 0x1A0);
            (((struct { u8 _p[0x194]; s16 v; } *)(st))->v) = func_0037E208(300, 530);
            walker_set_params(0.002222222276031971f, 0.03333333507180214f, 0.0069813174195587635f, 0.20943953096866608f, a);
        }
        if (level_current_us == 0x1C) {
            func_00388830(3.0f, &d, a + 0xC0);
            vec_add_ba(&v, a + 0x10, &d);
            walker_frame_move_to(a, &v);
            if (func_00389468((((struct { u8 _p[0xF8]; f32 v; } *)(a))->v), func_00388A28((((struct { u8 _p[0x1B0]; f32 v; } *)(st))->v) - (((struct { u8 _p[0x10]; f32 v; } *)(a))->v), (((struct { u8 _p[0x1B4]; f32 v; } *)(st))->v) - (((struct { u8 _p[0x14]; f32 v; } *)(a))->v))) > 0.17453292f) {
                func_00389158(a + 0xC0, a + 0xC0, a + 0xE0, 0.07563094049692154f);
                func_00389158(a + 0xD0, a + 0xD0, a + 0xE0, 0.07563094049692154f);
                (((struct { u8 _p[0xF8]; f32 v; } *)(a))->v) = func_00388A28((((struct { u8 _p[0xC0]; f32 v; } *)(a))->v), (((struct { u8 _p[0xC4]; f32 v; } *)(a))->v));
            }
        } else {
            u8 *rot2;
            walker_step((((struct { u8 _p[0xF8]; f32 v; } *)(a))->v), a, st + 0x1B0);
            rot2 = a + 0xF8;
            angle_approach(rot2, func_00388A28((((struct { u8 _p[0x1B0]; f32 v; } *)(st))->v) - (((struct { u8 _p[0x10]; f32 v; } *)(a))->v), (((struct { u8 _p[0x1B4]; f32 v; } *)(st))->v) - (((struct { u8 _p[0x14]; f32 v; } *)(a))->v)), 0.0034906587097793818f, 0.0034906587097793818f, 0.10471976548433304f, st + 0x19C, 0);
        }
        if (func_00388800(a + 0x10, st + 0x1B0) < 0.75f) {
            ang = func_0037E2A8();
            r = func_0037E250(2.0f, 6.0f);
            qzero(st + 0x1B0);
            (((struct { u8 _p[0x1B0]; f32 v; } *)(st))->v) = func_00388960(ang) * r;
            (((struct { u8 _p[0x1B4]; f32 v; } *)(st))->v) = func_00388978(ang) * r;
            vec_add_ab(st + 0x1B0, st + 0x1B0, st + 0x1A0);
        }
        if (func_003883C8(st + 0x194) != 0) {
            if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 1) {
                func_003BE4F0(a, 1, 0, 10);
            }
            moby_set_state(a, 3, -1);
        }
        splitter_medium_trail_us(a);
        break;
    case 6:
        rot = a + 0xF8;
        angle_approach(rot, func_00388A28((((struct { u8 _p[0x160]; f32 v; } *)(st))->v) - (((struct { u8 _p[0x10]; f32 v; } *)(a))->v), (((struct { u8 _p[0x164]; f32 v; } *)(st))->v) - (((struct { u8 _p[0x14]; f32 v; } *)(a))->v)), 0.003393695689737797f, 0.0013089969288557768f, 0.0581776462495327f, st + 0x19C, 0);
        if (moby_state_entered(a) != 0) {
            (((struct { u8 _p[0x1C4]; s32 v; } *)(st))->v) = 0;
            splitter_medium_burst_us(a);
            (((struct { u8 _p[0x1A8]; f32 v; } *)(st))->v) = (((struct { u8 _p[0x18]; f32 v; } *)(a))->v);
            (((struct { u8 _p[0x1B8]; f32 v; } *)(st))->v) = (((struct { u8 _p[0x18]; f32 v; } *)(a))->v);
        }
        f = moby_anim_frame_number(a);
        if ((((struct { u8 _p[0x42]; u8 v; } *)(a))->v) == 5) {
            (((struct { u8 _p[0x48]; f32 v; } *)(a))->v) = 0.7f;
            if (f > 6.0f && f < 18.0f) {
                dir.x = func_00388960((((struct { u8 _p[0x1D8]; f32 v; } *)(st))->v));
                dir.y = func_00388978((((struct { u8 _p[0x1D8]; f32 v; } *)(st))->v));
                dir.z = 0.0f;
                func_00388830(0.125f, &s, &dir);
                vec_add_ba(&v, a + 0x10, &s);
            }
            if (f > 6.0f && f < 14.0f) {
                func_003BEC60(&v.z, (((struct { u8 _p[0x1B8]; f32 v; } *)(st))->v) + 1.5f + 1.0f, 0.5625f, 1.125f, 0.140625f, st + 0x1D4);
            }
            if (f == 14.0f) {
                (((struct { u8 _p[0x1D4]; s32 v; } *)(st))->v) = 0;
            }
            if (f > 14.0f && f < 18.0f) {
                (((struct { u8 _p[0x48]; f32 v; } *)(a))->v) = 0.7f;
                pz = &v.z;
                func_003BEC60(pz, func_003BE7F0(0.5f, a + 0x10, 0, 0), 0.1875f, 2.25f, 0.1125f, st + 0x1D4);
            }
            if (f > 6.0f && f < 18.0f) {
                vec_sub_ab(&d, &v, a + 0x10);
                walker_move_by(a, &d);
            }
        }
        if (f > 21.0f) {
            (((struct { u8 _p[0x48]; f32 v; } *)(a))->v) = 1.0f;
            moby_set_state(a, 7, -1);
            if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 0) {
                func_003BE4F0(a, 0, 0, 7);
            }
        }
        break;
    case 7:
        if (moby_state_entered(a) != 0) {
            if (level_current_us == 0x1C) {
                (((struct { u8 _p[0xA8]; s32 v; } *)(st))->v) |= 4;
                (((struct { u8 _p[0x7C]; f32 v; } *)(st))->v) = (((struct { u8 _p[0x78]; f32 v; } *)(st))->v) = 0.7f;
                (((struct { u8 _p[0x34]; u16 v; } *)(a))->v) |= 0x100;
                (((struct { u8 _p[0x80]; f32 v; } *)(st))->v) = 12.566371f;
                (((struct { u8 _p[0xA8]; s32 v; } *)(st))->v) |= 1;
            }
            walker_set_params(0.004444444552063942f, 0.06666667014360428f, 0.0069813174195587635f, 0.20943953096866608f, a);
        }
        if (level_current_us == 0x1C) {
            walker_frame_move_to(a, st + 0x160);
            (((struct { u8 _p[0xF8]; f32 v; } *)(a))->v) = func_00388A28((((struct { u8 _p[0xC0]; f32 v; } *)(a))->v), (((struct { u8 _p[0xC4]; f32 v; } *)(a))->v));
        } else {
            walker_step_facing_point(a, st + 0x160);
        }
        if (func_00388800(a + 0x10, st + 0x160) < 1.5f
            && func_00389468((((struct { u8 _p[0xF8]; f32 v; } *)(a))->v), func_00388A28((((struct { u8 _p[0x160]; f32 v; } *)(st))->v) - (((struct { u8 _p[0x10]; f32 v; } *)(a))->v), (((struct { u8 _p[0x164]; f32 v; } *)(st))->v) - (((struct { u8 _p[0x14]; f32 v; } *)(a))->v))) < 0.43633232f) {
            if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 4) {
                func_003BE4F0(a, 4, 0, 10);
            }
            moby_set_state(a, 8, -1);
        }
        splitter_medium_trail_us(a);
        break;
    case 8:
        if (moby_state_entered(a) != 0) {
            if (level_current_us == 0x1C) {
                (((struct { u8 _p[0xA8]; s32 v; } *)(st))->v) |= 4;
                (((struct { u8 _p[0x7C]; f32 v; } *)(st))->v) = (((struct { u8 _p[0x78]; f32 v; } *)(st))->v) = 0.7f;
                (((struct { u8 _p[0x34]; u16 v; } *)(a))->v) |= 0x100;
                (((struct { u8 _p[0x80]; f32 v; } *)(st))->v) = 12.566371f;
                (((struct { u8 _p[0xA8]; s32 v; } *)(st))->v) |= 1;
            }
            walker_set_params(0.035555556416511536f, 0.46666669845581055f, 0.0069813174195587635f, 0.20943953096866608f, a);
        }
        if ((((struct { u8 _p[0x42]; u8 v; } *)(a))->v) == 4 && anim_frame_reached_us(30.0f, a) != 0) {
            moby_set_state(a, 9, -1);
            if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 3) {
                func_003BE4F0(a, 3, 1, 6);
            }
        }
        if (moby_anim_frame_number(a) > 11.0f && moby_anim_frame_number(a) < 18.0f && (((struct { u8 _p[0x42]; u8 v; } *)(a))->v) == 4) {
            ball_damage_pushed_at_joint(a, 0, (((struct { u8 _p[0x170]; s32 v; } *)(st))->v) == hero_moby[0] ? 1 : 0x10001, 0, 1, 0, 0.75f, (f32)(((struct { u8 _p[0x45]; u8 v; } *)(st))->v), 1.5f);
        }
        break;
    case 2: {
        if (moby_state_entered(a) != 0) {
            (((struct { u8 _p[0x200]; f32 v; } *)(st))->v) = func_0037E250(0.008333333767950535f, 0.011666666716337204f);
            (((struct { u8 _p[0x22D]; u8 v; } *)(st))->v) = 3;
            (((struct { u8 _p[0x210]; s32 v; } *)(st))->v) = 0x2CC;
            (((struct { u8 _p[0x218]; f32 v; } *)(st))->v) = 0.7f;
            (((struct { u8 _p[0x208]; f32 v; } *)(st))->v) = 0.0833333358168602f;
            (((struct { u8 _p[0x20C]; f32 v; } *)(st))->v) = 0.11666667461395264f;
            (((struct { u8 _p[0x214]; s32 v; } *)(st))->v) = 12;
            (((struct { u8 _p[0x244]; f32 v; } *)(st))->v) = (((struct { u8 _p[0x240]; f32 v; } *)(st))->v) = -1.0f;
            h = hero_us;
            q = func_00388A28((((struct { u8 _p[0x10]; f32 v; } *)(a))->v) - (((struct { u8 _p[0x80]; f32 v; } *)(h))->v), (((struct { u8 _p[0x14]; f32 v; } *)(a))->v) - (((struct { u8 _p[0x84]; f32 v; } *)(h))->v));
            if ((((struct { u8 _p[0x1DC]; s32 v; } *)(st))->v) != 0) {
                g = func_00389380(q, 0.17453292f);
            } else {
                g = func_00389380(q, -0.17453292f);
            }
            f = g;
            launch_start(f, a, st + 0x1F0, 6, 3, 0);
        }
        rot3 = a + 0xF8;
        angle_approach(rot3, func_00388A28((((struct { u8 _p[0x160]; f32 v; } *)(st))->v) - (((struct { u8 _p[0x10]; f32 v; } *)(a))->v), (((struct { u8 _p[0x164]; f32 v; } *)(st))->v) - (((struct { u8 _p[0x14]; f32 v; } *)(a))->v)), 0.0037330654449760914f, 0.0013089969288557768f, 0.07853981852531433f, st + 0x19C, 0);
        if (launch_step(a, st + 0x1F0) & 1) {
            moby_set_state(a, 1, 1);
        }
        if ((((struct { u8 _p[0x10]; f32 v; } *)(a))->v) < 2.0f || (((struct { u8 _p[0x10]; f32 v; } *)(a))->v) > 1021.0f || (((struct { u8 _p[0x14]; f32 v; } *)(a))->v) < 2.0f || (((struct { u8 _p[0x14]; f32 v; } *)(a))->v) > 1021.0f
            || (((struct { u8 _p[0x18]; f32 v; } *)(a))->v) < 2.0f || (((struct { u8 _p[0x18]; f32 v; } *)(a))->v) > 1021.0f) {
        kill:
            func_003BD360(a);
            return;
        }
        break;
    }
    case 9:
        if ((((struct { u8 _p[0x60]; u8 v; } *)(a))->v) & 2) {
            moby_set_state(a, 7, -1);
            if ((((struct { u8 _p[0x43]; u8 v; } *)(a))->v) != 0) {
                func_003BE4F0(a, 0, 0, 10);
            }
        }
        break;
    }
    splitter_medium_visuals_us(a);
}
/* localdecomp:end func_L08_0039B6B8 */
