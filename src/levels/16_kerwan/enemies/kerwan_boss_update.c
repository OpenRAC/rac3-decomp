#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "names/variants/levels/16_kerwan/enemies/kerwan_boss_update.h"
#include "vu0.h"

typedef struct { u8 pad0[0x80]; vu0_v4 pos; } KerwanBossHeroPos;

/* localdecomp:start func_L16_003C9768 */
/* `kerwan_boss_update`: Kerwan boss/enemy state machine (7348 bytes, level 16), matched by c5 from the
   retail asm state by state. Needs "-mvu0-use-vf0-vf2 ... @ps2as" on the file and the
   config/levels/divs_nops.txt line "`kerwan_boss_update` 1 0 0 1 0". Notes: the per-case locals
   (e5, ang8/ang8a, k, pp11/pp12) keep each case's own pseudo (lesson 3); the path-node lookups
   are a per-arm macro (NODE) or inline pointer helpers so the base is added first; "cur" is an
   unsigned long so the 0x218/0x214 compare loads with lwu. */
#include "vu0.h"
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 vec_length(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 dist2_xy(void *, void *);
extern s32 moby_state_entered(u8 *);
extern s32 moby_substate_entered(void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 level_chunk_is_current_at(void *);
extern s32 moby_is_triggered(void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_point_position(u8 *, s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_triggered(u8 *, s32);
extern s32 func_L03_00507030(void *);
extern f32 moby_anim_frame_number(void *);
extern s32 moby_set_state(void *, s32, s32);
extern s32 anim_frame_reached(void *, f32);
extern s32 kerwan_boss_upkeep(void *);
extern void kerwan_boss_timers_update(u8 *a0);
extern s32  kerwan_boss_move(void *, void *, f32, s32);
extern void kerwan_boss_lead_target(void *, f32 *, void *, f32 *, f32);
extern s32 kerwan_boss_mark_aim(void *);
extern s32 kerwan_boss_aim_point(void *, f32 *);
extern s32 kerwan_boss_jet_particles(void *);
extern void *kerwan_energy_ball_spawn(void *, f32 *, f32, f32);
extern s32 kerwan_energy_ball_launch(void *, f32 *, void *, s32);
extern s32  kerwan_energy_ball_hold(void *, f32, f32 *, void *);
extern s32 kerwan_boss_shot_spawn(void *, f32 *, f32 *, void *, f32, f32);

extern KerwanBossHeroPos hero;
extern s32 hero_health[];
extern s32 D_001A73E8[];
extern s16 D_001A4DBC[];
extern u8 hero_position[];
extern s32 frame_counter;
extern u8 *moby_array;
extern f32 kerwan_boss_hover_height;
__asm__(".extern D_L16_001DE91C, 4");
extern f32 kerwan_boss_throw_anim_speed;
__asm__(".extern D_L16_001DE92C, 4");
extern f32 kerwan_boss_quad_throw_anim_speed;
__asm__(".extern D_L16_001DE930, 4");
extern f32 kerwan_boss_ball_throw_speed;
__asm__(".extern D_L16_001DE934, 4");
extern f32 kerwan_boss_throw_max_offset;
__asm__(".extern D_L16_001DE938, 4");
extern f32 kerwan_boss_shot_sweep_start;
__asm__(".extern D_L16_001DE93C, 4");
extern f32 kerwan_boss_takeoff_frame;
__asm__(".extern D_L16_001DE940, 4");
extern f32 kerwan_boss_takeoff_anim_speed;
__asm__(".extern D_L16_001DE944, 4");
extern f32 kerwan_boss_liftoff_anim_speed;
__asm__(".extern D_L16_001DE948, 4");
extern f32 kerwan_boss_landing_anim_speed;
__asm__(".extern D_L16_001DE94C, 4");
extern s32 kerwan_boss_taunt_cooldown;
__asm__(".extern D_L16_001DE950, 4");
extern s32 kerwan_boss_shot_cooldown;
__asm__(".extern D_L16_001DE954, 4");
extern s32 kerwan_boss_throw_cooldown;
__asm__(".extern D_L16_001DE958, 4");
extern s32 kerwan_boss_anchor_max_frames;
__asm__(".extern D_L16_001DE95C, 4");
extern f32 kerwan_boss_shot_anim_speed;
__asm__(".extern D_L16_001DE960, 4");

#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S32(p, o) (((struct { u8 _p[o]; s32 v; } *)(p))->v)
#define U32(p, o) (((struct { u8 _p[o]; u32 v; } *)(p))->v)
#define F32(p, o) (((struct { u8 _p[o]; f32 v; } *)(p))->v)
#define P8(p, o) (((struct { u8 _p[o]; u8 *v; } *)(p))->v)
#define HX D_001A4BE0.pos.x
#define HY D_001A4BE0.pos.y
/* The pvars viewed as words, shifted by the destination anchor slot. */
static inline s32 *path_of(u8 *pvars) { return (s32 *)pvars + S16(pvars, 0x21A); }
/* The pvars viewed as words, shifted by two minus the boss's current anchor slot. */
static inline s32 *path2_of(u8 *pvars) { return (s32 *)pvars + (2 - S16(pvars, 0x212)); }
/* Address of word i from p. */
static inline s32 *ent(u8 *words, s32 index) { return (s32 *)words + index; }
#define NODE(st, s, i) (S16(st, s) != 0 ? D_L16_001E015C + (*ent((st) + 0x1FC, S16(st, i)) << 8) \
                                        : D_L16_001E015C + (*ent((st) + 0x1F0, S16(st, i)) << 8))

/* Per-frame update of a Kerwan boss: after the shared upkeep (`kerwan_boss_upkeep`), runs its state
   machine, in which it moves between anchor mobys, throws energy balls, fires bursts of shots,
   taunts, flinches and dies. */
void kerwan_boss_update(u8 *moby) {
    u8 *pvars;
    u8 *moby_class;
    s32 i, k;
    s32 ok;
    s32 near_target, want_move, want_melee, want_attack, throw_four, shoot, pick_node, same_as_current;
    f32 dist_next, dist_other, charge_start_frame, charge_end_frame, flight_frames, charge, late_charge, target_yaw, throw_speed;
    f32 throw_yaw, flat_speed, scatter_yaw, scatter_radius, dist_first, dist_last, shot_frames;
    unsigned long cur;
    u8 *node_moby, *dest_moby, *pos;
    void **balls, **pp11, **pp12;
    s32 i11, i12;
    vu0_v4 muzzle_pos, v10, v20, v30;
    if (level_chunk_is_current_at(moby + 0x10) == 0) {
        return;
    }
    pvars = P8(moby, 0x68);
    kerwan_boss_upkeep(moby);
    switch (U8(moby, 0x95)) {
    case 0:
        break;
    case 1:
        if (moby_substate_entered(moby) != 0) {
            S32(pvars, 0x220) = hero_health[0];
            S32(pvars, 0x224) = 0;
        }
        break;
    case 2:
        moby_class = P8(moby, 0x24);
        *(u16 *)(moby + 0x34) &= ~0x41;
        *(u16 *)(moby + 0x34) |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
        *(u16 *)(moby + 0x34) &= ~0x80;
        break;
    }
    switch (U8(moby, 0x20)) {
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (S32(pvars, 0x1BC) == 2) {
                F32(pvars, 0x198) = kerwan_boss_hover_height;
                if (U8(moby, 0x43) != 6) {
                    moby_anim_blend(moby, 6, 0, 10);
                }
            } else if (U8(moby, 0x43) != 0) {
                moby_anim_blend(moby, 0, 0, 10);
            }
        }
        kerwan_boss_move(moby, moby + 0x10, F32(moby, 0xF8), -1);
        moby_set_state(moby, 10, 2);
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (S32(pvars, 0x1BC) != 2) {
                if (U8(moby, 0x43) != 5) {
                    moby_anim_blend(moby, 5, 0, 0x11);
                }
                F32(moby, 0x48) = kerwan_boss_takeoff_anim_speed;
            } else if (U8(moby, 0x43) != 6) {
                moby_anim_blend(moby, 6, 0, 10);
            }
        }
        if (U8(moby, 0x43) == 5) {
            if (anim_frame_reached(moby, kerwan_boss_takeoff_frame) != 0) {
                F32(moby, 0x48) = kerwan_boss_liftoff_anim_speed;
                S32(pvars, 0x1BC) = 2;
                S32(pvars, 0x198) = 0;
            } else if ((U8(moby, 0x60) & 2) && U8(moby, 0x42) == U8(moby, 0x43) && U8(moby, 0x42) != 6) {
                moby_anim_blend(moby, 6, 0, 0);
            }
        }
        kerwan_boss_move(moby, moby + 0x10, F32(moby, 0xF8), -1);
        if (U8(moby, 0x43) == 6 && U8(moby, 0x42) == U8(moby, 0x43)) {
            moby_set_state(moby, U8(moby, 0x94), -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (S32(pvars, 0x1BC) != 2 && U8(moby, 0x43) != 0) {
                moby_anim_blend(moby, 0, rand_below(U8(P8(P8(moby, 0x24), 0x48), 0x10)), 10);
            }
        }
        ok = 0;
        if (S32(pvars, 0x1BC) == 2 && dist2_xy(moby + 0x10, pvars + 0x260) < 1.0f) {
            ok = 1;
        }
        if (ok) {
            if (U8(moby, 0x43) != 10) {
                moby_anim_blend(moby, 10, 0, 10);
            }
            F32(moby, 0x48) = kerwan_boss_landing_anim_speed;
            S32(pvars, 0x1BC) = 0;
        }
        if (S32(pvars, 0x1BC) == 2) {
            kerwan_boss_move(moby, pvars + 0x260, fast_atan2(HX - F32(moby, 0x10), HY - F32(moby, 0x14)), -1);
        } else {
            kerwan_boss_move(moby, moby + 0x10, fast_atan2(HX - F32(moby, 0x10), HY - F32(moby, 0x14)), -1);
        }
        if (U8(moby, 0x43) == 10 && (U8(moby, 0x60) & 2) && U8(moby, 0x42) == U8(moby, 0x43)) {
            moby_anim_blend(moby, 0, rand_below(U8(P8(P8(moby, 0x24), 0x48), 0x10)), 10);
        }
        if (U8(moby, 0x43) == 0 && U8(moby, 0x42) == 0) {
            moby_set_state(moby, U8(moby, 0x94), -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            S32(pvars, 0x198) = 0;
            S32(pvars, 0x1BC) = 2;
            if (U8(moby, 0x43) != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            S32(pvars, 0x250) = 0;
            F32(pvars, 0x258) = 1.618f;
            S32(pvars, 0x254) = 0;
        }
        if (S16(pvars, 0x218) != 0) {
            node_moby = moby_array + (S32(path_of(pvars), 0x1FC) << 8);
        } else {
            node_moby = moby_array + (S32(path_of(pvars), 0x1F0) << 8);
        }
        vec_rotate_by_matrix(pvars + 0x260, pvars + 0x250, node_moby + 0xC0);
        vec_add_ba(pvars + 0x260, pvars + 0x260, node_moby + 0x10);
        kerwan_boss_move(moby, pvars + 0x260, fast_atan2(HX - F32(moby, 0x10), HY - F32(moby, 0x14)), -1);
        if (dist2_xy(moby + 0x10, pvars + 0x260) < 5.0f) {
            moby_set_state(moby, 7, 2);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            if (S32(pvars, 0x1BC) == 2) {
                F32(pvars, 0x198) = kerwan_boss_hover_height;
                if (U8(moby, 0x43) != 6) {
                    moby_anim_blend(moby, 6, 0, 10);
                }
            } else if ((S32(pvars, 0x1B8) == 2 && S32(pvars, 0x1D4) >= 0x65) || (S32(pvars, 0x1B8) == 1 && S32(pvars, 0x1D8) >= 0x65)
                       || S32(pvars, 0x1B0) != 0) {
                if (U8(moby, 0x43) != 1) {
                    moby_anim_blend(moby, 1, 0, 10);
                }
            } else if (U8(moby, 0x43) != 0) {
                moby_anim_blend(moby, 0, 0, 10);
            }
        }
        if (U8(moby, 0x42) == U8(moby, 0x43) && U8(moby, 0x42) == 1 && (U8(moby, 0x60) & 2)) {
            moby_anim_blend(moby, 0, 0, 10);
            S32(pvars, 0x1B0) = 0;
        }
        if (S32(pvars, 0x1B8) == 0) {
            S32(pvars, 0x1B8) = 2;
        }
        target_yaw = fast_atan2(HX - F32(moby, 0x10), HY - F32(moby, 0x14));
        if (S32(pvars, 0x1BC) == 2) {
            kerwan_boss_move(moby, pvars + 0x260, target_yaw, -1);
        } else {
            kerwan_boss_move(moby, moby + 0x10, target_yaw, -1);
        }
        near_target = 0;
        if (S32(pvars, 0x1BC) == 2 && dist2_xy(moby + 0x10, pvars + 0x260) < 1.0f) {
            near_target = 1;
        }
        want_move = 0;
        if (S32(pvars, 0x1B0) == 0) {
            cur = U32(pvars, 0x218);
            if (cur == U32(pvars, 0x214) || kerwan_boss_anchor_max_frames < S32(pvars, 0x1AC)) {
                want_move = 1;
            }
            if (S32(pvars, 0x1B8) == 2 && U8(moby, 0x94) != 5) {
                if (S16(pvars, 0x216) == 1) {
                    dist_next = dist2_xy(&hero.pos, (S16(pvars, 0x218) != 0 ? moby_array + (S32(path_of(pvars), 0x1FC) << 8)
                                                                                 : moby_array + (S32(path_of(pvars), 0x1F0) << 8)) + 0x10);
                    dist_other = dist2_xy(&hero.pos, (S16(pvars, 0x210) == 0 ? moby_array + (S32(path2_of(pvars), 0x1F0) << 8)
                                                                                  : moby_array + (S32(path2_of(pvars), 0x1FC) << 8)) + 0x10);
                    if (dist_next < dist_other) {
                        want_move = 1;
                    }
                } else if (S16(pvars, 0x212) != 2 - S16(pvars, 0x216)) {
                    want_move = 1;
                }
            }
            if (S32(pvars, 0x190) == 2 && S32(pvars, 0x1B0) == 0) {
                if ((near_target && U8(moby, 0x94) != 5) || S32(pvars, 0x1BC) == 0) {
                    want_move = 1;
                }
            }
        }
        want_melee = 0;
        if (want_move == 0) {
            if ((S32(pvars, 0x190) == 1 && near_target) || (S32(pvars, 0x190) == 3 && near_target && rand_below(2) != 0)) {
                want_melee = 1;
            }
            if (S32(pvars, 0x1B0) != 0 && near_target) {
                want_melee = 1;
            }
        }
        want_attack = 0;
        if (want_move == 0 && want_melee == 0 && S32(pvars, 0x1B0) == 0) {
            if (S32(pvars, 0x1B8) == 2) {
                want_attack = S32(pvars, 0x1D4) < 1;
            }
            if (S32(pvars, 0x1B8) == 1 && S32(pvars, 0x1D8) <= 0) {
                want_attack = 1;
            }
            if (angle_between(target_yaw, F32(moby, 0xF8)) > 0.017453292f) {
                want_attack = 0;
            }
            if (S32(pvars, 0x1BC) == 2) {
                if (S32(pvars, 0x190) == 1) {
                    want_attack = 0;
                }
                if (!near_target && S32(pvars, 0x1B8) == 2) {
                    want_attack = 0;
                }
            }
        }
        if (S32(pvars, 0x224) != 0) {
            moby_set_state(moby, 10, -1);
        } else if (want_melee) {
            moby_set_state(moby, 4, -1);
        } else if (want_move) {
            moby_set_state(moby, 5, -1);
        } else if (want_attack) {
            if (S32(pvars, 0x1B8) == 2) {
                moby_set_state(moby, 8, -1);
            } else if (S32(pvars, 0x1B8) == 1) {
                moby_set_state(moby, 9, -1);
            }
        }
        break;
    case 8:
        if (S32(pvars, 0x1E0) == 0) {
            throw_four = 0;
            if (S32(pvars, 0x190) == 3) {
                throw_four = rand_below(2) != 0;
            }
            S32(pvars, 0x1DC) = 1;
            S32(pvars, 0x1E0) = throw_four ? 2 : 3;
            S32(pvars, 0x1D0) = throw_four;
        }
        if (moby_state_entered(moby) != 0) {
            if (S32(pvars, 0x1BC) == 2) {
                if (U8(moby, 0x43) != 8) {
                    moby_anim_blend(moby, 8, 0, 10);
                }
            } else if (U8(moby, 0x43) != 12) {
                moby_anim_blend(moby, 12, 0, 10);
            }
        }
        if (U8(moby, 0x42) == U8(moby, 0x43)) {
            if (S32(pvars, 0x1C0) == 0 && S32(pvars, 0x1C4) == 0 && S32(pvars, 0x1C8) == 0 && S32(pvars, 0x1CC) == 0) {
                if (anim_frame_reached(moby, S32(pvars, 0x1BC) == 2 ? 14.0f : 5.0f) != 0) {
                    F32(moby, 0x48) = S32(pvars, 0x1D0) != 0 ? kerwan_boss_quad_throw_anim_speed : kerwan_boss_throw_anim_speed;
                    moby_point_position(moby, 4, &v10);
                    moby_point_position(moby, 5, &v20);
                    vec_add_ab(&muzzle_pos, &v10, &v20);
                    vec_scale(&muzzle_pos, &muzzle_pos, 0.5f);
                    if (S32(pvars, 0x1D0) != 0) {
                        P8(pvars, 0x1C0) = kerwan_energy_ball_spawn(moby, (f32 *)&muzzle_pos, 0.333f, U8(pvars, 0x56));
                        P8(pvars, 0x1C4) = kerwan_energy_ball_spawn(moby, (f32 *)&muzzle_pos, 0.333f, U8(pvars, 0x56));
                        P8(pvars, 0x1C8) = kerwan_energy_ball_spawn(moby, (f32 *)&muzzle_pos, 0.333f, U8(pvars, 0x56));
                        P8(pvars, 0x1CC) = kerwan_energy_ball_spawn(moby, (f32 *)&muzzle_pos, 0.333f, U8(pvars, 0x56));
                    } else {
                        P8(pvars, 0x1C0) = kerwan_energy_ball_spawn(moby, (f32 *)&muzzle_pos, 1.0f, U8(pvars, 0x55));
                        P8(pvars, 0x1C4) = 0;
                        P8(pvars, 0x1C8) = 0;
                        P8(pvars, 0x1CC) = 0;
                    }
                } else if (anim_frame_reached(moby, 35.0f) != 0) {
                    if (--S32(pvars, 0x1E0) == 0) {
                        S32(pvars, 0x1D4) = kerwan_boss_throw_cooldown;
                        S32(pvars, 0x1D8) = *(s32 *)(pvars + 0x1D8) > 0x31 ? *(s32 *)(pvars + 0x1D8) : 0x32;
                        S32(pvars, 0x1B8) = 1;
                        S32(pvars, 0x1B0) = 1;
                    } else {
                        S32(pvars, 0x1D4) = 0x32;
                    }
                    if (F32(pvars, 0x1A0) < 0.0f) {
                        F32(pvars, 0x1A0) = 0.0f;
                    }
                    moby_set_state(moby, 7, -1);
                }
            } else {
                if (anim_frame_reached(moby, S32(pvars, 0x1BC) == 2 ? 15.0f : 7.0f) != 0) {
                    moby_play_sound(0, 0, moby);
                }
                charge_start_frame = S32(pvars, 0x1BC) == 2 ? 14.0f : 5.0f;
                charge_end_frame = S32(pvars, 0x1BC) == 2 ? 21.0f : 15.0f;
                charge = (moby_anim_frame_number(moby) - charge_start_frame) / (charge_end_frame - charge_start_frame);
                if (charge > 1.0f) {
                    charge = 1.0f;
                } else if (charge < 0.0f) {
                    charge = 0.0f;
                }
                moby_point_position(moby, 4, &v10);
                moby_point_position(moby, 5, &v20);
                vec_add_ab(&muzzle_pos, &v10, &v20);
                vec_scale(&muzzle_pos, &muzzle_pos, 0.5f);
                balls = (void **)(pvars + 0x1C0);
                for (i = 0; i < 4; i++) {
                    if (balls[i] != 0) {
                        kerwan_energy_ball_hold(balls[i], charge, (f32 *)&muzzle_pos, pvars + 0x240);
                    }
                }
                if (charge >= 1.0f || S32(pvars, 0x1D0) != 0) {
                    for (k = 0; k < (S32(pvars, 0x1D0) != 0 ? 4 : 1); k++) {
                        if (S32(pvars, 0x1D0) != 0) {
                            late_charge = (charge - 0.5f) + (charge - 0.5f);
                            if (late_charge < 0.0f || (s32)(late_charge * 3.0f + 0.1f) < k) {
                                continue;
                            }
                        }
                        if (balls[k] != 0) {
                            kerwan_energy_ball_hold(balls[k], 1.0f, (f32 *)&muzzle_pos, pvars + 0x240);
                            vec_sub_ab(&v20, moby + 0x10, &hero.pos);
                            if (S32(pvars, 0x1D0) != 0) {
                                vec_set_length(&v20, &v20, vec_length(&v20) * 0.5f < kerwan_boss_throw_max_offset ? vec_length(&v20) * 0.5f : kerwan_boss_throw_max_offset);
                                scatter_yaw = rand_angle();
                                scatter_radius = rand_range(0.0f, kerwan_boss_throw_max_offset);
                                v30.x = fast_cos(scatter_yaw) * scatter_radius;
                                v30.y = fast_sin(scatter_yaw) * scatter_radius;
                                v30.z = 0.0f;
                                vec_add_ab(&v20, &v20, &v30);
                            } else {
                                vec_set_length(&v20, &v20, vec_length(&v20) * 0.5f < kerwan_boss_throw_max_offset ? vec_length(&v20) * 0.5f : kerwan_boss_throw_max_offset);
                            }
                            vec_add_ab(&v10, &hero.pos, &v20);
                            throw_speed = kerwan_boss_ball_throw_speed;
                            if (S32(pvars, 0x1D0) != 0) {
                                throw_speed *= rand_range(0.8f, 1.4f);
                            }
                            flight_frames = vec_distance_xy((u8 *)balls[k] + 0x10, &v10) / throw_speed;
                            kerwan_boss_lead_target(moby, (f32 *)&v10, pvars + 0x240, (f32 *)&v10, flight_frames);
                            v10.z = F32(NODE(pvars, 0x214, 0x216), 0x18) + 2.618f;
                            throw_yaw = fast_atan2(v10.x - F32(moby, 0x10), v10.y - F32(moby, 0x14));
                            flat_speed = vec_distance_xy((u8 *)balls[k] + 0x10, &v10) / flight_frames;
                            v20.x = fast_cos(throw_yaw) * flat_speed;
                            v20.y = fast_sin(throw_yaw) * flat_speed;
                            *(s32 *)&v20.z = 0;
                            v20.z = -fabs_asm(F32(balls[k], 0x18) - v10.z) / flight_frames;
                            vec_add_ab(&v20, &v20, pvars + 0x240);
                            kerwan_energy_ball_launch(balls[k], (f32 *)&v20, pvars + 0x240, NODE(pvars, 0x214, 0x216));
                            balls[k] = 0;
                            if (S32(pvars, 0x1D0) == 0 || k == 3) {
                                F32(moby, 0x48) = 1.0f;
                            }
                        }
                    }
                }
            }
        }
        kerwan_boss_move(moby, moby + 0x10, F32(moby, 0xF8), -1);
        break;
    case 9:
        if (S32(pvars, 0x1E0) == 0) {
            S32(pvars, 0x1DC) = 0;
            S32(pvars, 0x1E0) = 4;
        }
        if (S32(pvars, 0x1DC) == 0) {
            kerwan_boss_mark_aim(moby);
            S32(pvars, 0x1DC) = 20;
            F32(pvars, 0x1EC) = kerwan_boss_shot_sweep_start;
        }
        if (moby_state_entered(moby) != 0) {
            if (S32(pvars, 0x1BC) == 2) {
                if (U8(moby, 0x43) != 7) {
                    moby_anim_blend(moby, 7, 0, 10);
                }
            } else if (U8(moby, 0x43) != 11) {
                moby_anim_blend(moby, 11, 0, 10);
            }
            F32(moby, 0x48) = kerwan_boss_shot_anim_speed;
        }
        pos = moby + 0x10;
        *(vu0_q *)&muzzle_pos = *(vu0_q *)pos;
        muzzle_pos.z += 5.0f;
        F32(pvars, 0x354) = F32(pvars, 0x2D4) = -fast_atan2(vec_distance_xy(&muzzle_pos, &hero.pos), hero.pos.z - muzzle_pos.z);
        if (S32(pvars, 0x1BC) == 2) {
            pos = pvars + 0x260;
            kerwan_boss_move(moby, pos, fast_atan2(HX - F32(moby, 0x10), HY - F32(moby, 0x14)), -1);
        } else {
            kerwan_boss_move(moby, pos, F32(moby, 0xF8), -1);
        }
        shoot = 0;
        if (U8(moby, 0x42) == U8(moby, 0x43)) {
            if (anim_frame_reached(moby, S32(pvars, 0x1BC) == 2 ? 8.0f : 6.5f) != 0) {
                moby_point_position(moby, 2, &muzzle_pos);
                shoot = 1;
            } else if (anim_frame_reached(moby, 0.5f) != 0) {
                moby_point_position(moby, 3, &muzzle_pos);
                shoot = 1;
            }
        }
        if (shoot) {
            kerwan_boss_aim_point(moby, (f32 *)&v20);
            vec_sub_ba(&v30, moby + 0x10, &v20);
            vec_set_length(&v30, &v30, F32(pvars, 0x1EC));
            vec_add_ab(&v20, &v20, &v30);
            shot_frames = vec_distance_xy(&muzzle_pos, &v20) / 0.80000007f;
            kerwan_boss_lead_target(moby, (f32 *)&v20, pvars + 0x240, (f32 *)&v10, shot_frames);
            kerwan_boss_shot_spawn(moby, (f32 *)&muzzle_pos, (f32 *)&v10, pvars + 0x240, 0.5f, U8(pvars, 0x54));
            F32(pvars, 0x1EC) -= 1.0f;
            if (--S32(pvars, 0x1DC) == 0) {
                if (--S32(pvars, 0x1E0) == 0) {
                    S32(pvars, 0x1D8) = kerwan_boss_shot_cooldown;
                    S32(pvars, 0x1B8) = 2;
                    S32(pvars, 0x1D4) = *(s32 *)(pvars + 0x1D4) > 0x31 ? *(s32 *)(pvars + 0x1D4) : 0x32;
                    S32(pvars, 0x1B0) = 1;
                } else {
                    S32(pvars, 0x1D8) = 0x4B;
                }
                if (F32(pvars, 0x1A0) < 0.0f) {
                    F32(pvars, 0x1A0) = 0.0f;
                }
                moby_set_state(moby, 7, -1);
            }
        }
        break;
    case 5:
        pick_node = 0;
        if (moby_state_entered(moby) != 0) {
            if (U8(moby, 0x94) == 4) {
                moby_set_state(moby, 7, -1);
            } else if (S32(pvars, 0x1BC) != 2) {
                moby_set_state(moby, 3, -1);
            } else {
                cur = U32(pvars, 0x210);
                if (cur == U32(pvars, 0x214)
                    || (S16(pvars, 0x210) != S16(pvars, 0x214) && abs_asm(S16(pvars, 0x212) - S16(pvars, 0x216)) == 2)
                    || U8(moby, 0x94) == 3 || U8(moby, 0x94) == 7) {
                    pick_node = 1;
                }
                if (U8(moby, 0x43) != 6) {
                    moby_anim_blend(moby, 6, rand_below(U8(P8(P8(moby, 0x24), 0x60), 0x10)), 10);
                }
            }
        }
        if (S32(pvars, 0x1B8) == 2) {
            if (pick_node) {
                if (S32(pvars, 0x1E8) != 0) {
                    S16(pvars, 0x218) = 1 - U16(pvars, 0x214);
                } else {
                    S16(pvars, 0x218) = U16(pvars, 0x210);
                }
                if (S16(pvars, 0x216) == 1) {
                    dist_first = dist2_xy(&hero.pos, moby_array + ((S16(pvars, 0x218) == 0 ? S32(pvars, 0x1F0) : S32(pvars, 0x1FC)) << 8) + 0x10);
                    dist_last = dist2_xy(&hero.pos, moby_array + ((S16(pvars, 0x218) == 0 ? S32(pvars, 0x1F8) : S32(pvars, 0x204)) << 8) + 0x10);
                    S16(pvars, 0x21A) = dist_first < dist_last ? 2 : 0;
                } else {
                    S16(pvars, 0x21A) = 2 - U16(pvars, 0x216);
                }
                F32(pvars, 0x250) = S16(pvars, 0x21A) < S16(pvars, 0x216) ? 6.0f : -6.0f;
                F32(pvars, 0x258) = 1.618f;
                S32(pvars, 0x254) = 0;
                if (S16(pvars, 0x218) != 0) {
                    dest_moby = moby_array + (S32(path_of(pvars), 0x1FC) << 8);
                } else {
                    dest_moby = moby_array + (S32(path_of(pvars), 0x1F0) << 8);
                }
                vec_rotate_by_matrix(pvars + 0x260, pvars + 0x250, dest_moby + 0xC0);
                vec_add_ba(pvars + 0x260, pvars + 0x260, dest_moby + 0x10);
            }
        } else {
            if (pick_node) {
                do {
                    S16(pvars, 0x218) = S32(pvars, 0x1E8) != 0 ? rand_int(0, 1) : 0;
                    S16(pvars, 0x21A) = rand_int(0, 2);
                    F32(pvars, 0x250) = rand_range(-6.0f, 6.0f);
                    F32(pvars, 0x258) = 1.618f;
                    S32(pvars, 0x254) = 0;
                    same_as_current = 0;
                    if (NODE(pvars, 0x218, 0x21A) == NODE(pvars, 0x210, 0x212) || NODE(pvars, 0x218, 0x21A) == NODE(pvars, 0x214, 0x216)) {
                        same_as_current = 1;
                    }
                    pick_node = same_as_current;
                } while (pick_node);
            }
            if (S16(pvars, 0x218) != 0) {
                dest_moby = moby_array + (S32(path_of(pvars), 0x1FC) << 8);
            } else {
                dest_moby = moby_array + (S32(path_of(pvars), 0x1F0) << 8);
            }
            vec_rotate_by_matrix(pvars + 0x260, pvars + 0x250, dest_moby + 0xC0);
            vec_add_ba(pvars + 0x260, pvars + 0x260, dest_moby + 0x10);
        }
        if (S32(pvars, 0x1BC) == 2) {
            kerwan_boss_move(moby, pvars + 0x260, fast_atan2(HX - F32(moby, 0x10), HY - F32(moby, 0x14)), -1);
            if (S32(pvars, 0x190) != 1 && S32(pvars, 0x1B8) == 1) {
                moby_set_state(moby, 7, -1);
            } else if (dist2_xy(moby + 0x10, pvars + 0x260) < 1.0f) {
                if (S32(pvars, 0x190) == 1 || (S32(pvars, 0x190) == 3 && rand_below(2) != 0)) {
                    moby_set_state(moby, 4, -1);
                } else {
                    moby_set_state(moby, 7, -1);
                }
            }
        } else {
            kerwan_boss_move(moby, moby + 0x10, F32(moby, 0xF8), -1);
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            if (S32(pvars, 0x1BC) == 2) {
                moby_set_state(moby, 4, -1);
            } else {
                if (U8(moby, 0x43) != 2) {
                    moby_anim_blend(moby, 2, 0, 10);
                }
                S32(pvars, 0x224) = 0;
                S32(pvars, 0x1B0) = 0;
                S32(pvars, 0x1E4) = kerwan_boss_taunt_cooldown;
                D_001A73E8[0] = 0;
            }
        }
        if (U8(moby, 0x43) == 2 && U8(moby, 0x42) == U8(moby, 0x43) && (U8(moby, 0x60) & 2)) {
            moby_set_state(moby, 7, -1);
        }
        kerwan_boss_move(moby, moby + 0x10, F32(moby, 0xF8), -1);
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            pp11 = (void **)(pvars + 0x1C0);
            for (i11 = 0; i11 < 4; i11++) {
                if (*pp11 != 0) {
                    func_L03_00507030(*pp11);
                    *pp11 = 0;
                }
                pp11++;
            }
            if (S32(pvars, 0x1BC) == 2) {
                if (U8(moby, 0x43) != 9) {
                    moby_anim_blend(moby, 9, 0, 7);
                }
            } else if (U8(moby, 0x43) != 13) {
                moby_anim_blend(moby, 13, 0, 7);
            }
        }
        S32(pvars, 0x19C) = frame_counter + 2;
        if ((U8(moby, 0x43) == 9 && anim_frame_reached(moby, 32.0f) != 0)
            || (U8(moby, 0x43) == 13 && anim_frame_reached(moby, 25.0f) != 0)) {
            switch (U8(moby, 0x95)) {
            case 1:
                moby_set_state(moby, 2, -1);
            case 2:
                moby_set_state(moby, 5, -1);
            }
        }
        kerwan_boss_move(moby, moby + 0x10, F32(moby, 0xF8), -1);
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            pp12 = (void **)(pvars + 0x1C0);
            for (i12 = 0; i12 < 4; i12++) {
                if (*pp12 != 0) {
                    func_L03_00507030(*pp12);
                    *pp12 = 0;
                }
                pp12++;
            }
            if (U8(moby, 0x43) != 14) {
                moby_anim_blend(moby, 14, 0, 10);
            }
        }
        if (moby_is_triggered(moby) == 0) {
            D_001A4DBC[0] = 2;
        }
        if ((U8(moby, 0x60) & 2) && U8(moby, 0x42) == U8(moby, 0x43)) {
            S32(moby, 0x48) = 0;
            moby_set_triggered(moby, 1);
        }
        kerwan_boss_move(moby, moby + 0x10, F32(moby, 0xF8), -1);
        break;
    case 1:
        break;
    }
    kerwan_boss_jet_particles(moby);
    kerwan_boss_timers_update(moby);
}
/* localdecomp:end func_L16_003C9768 */

/* localdecomp:start func_L16_003CB420 */
#include "vu0.h"
extern u8 kerwan_boss_attempt_counted;
__asm__(".extern D_001DE970_sda, 1");
extern s32 kerwan_boss_attempt_count;
__asm__(".extern D_001DE96C_sda, 4");
extern u8 *moby_array_sda;
__asm__(".extern D_001E015C_sda, 4");
typedef struct { u8 pad[0x144]; void *owner; s32 timer; } KerwanBossHealthBar;
extern KerwanBossHealthBar kerwan_boss_health_bar;
typedef struct {u8 pad[0x20]; void *source; u8 pad28[8]; f32 damage;} KerwanBossHit;
typedef struct {u8 pad0[0x35C]; void *node; u8 pad1[0x25C0-0x360]; s32 clock; u8 pad2[0x2850-0x25C4]; s32 count;} KerwanBossHeroView;
typedef struct {
    u8 pad30[48];
    s16 f30;
    u8 pad37[5];
    u8 f37;
    u8 pad40[8];
    f32 f40;
    s16 f44;
    u8 pad57[17];
    u8 f57;
    u8 pad108[176];
    void *f108;
    u8 pad180[116];
    s32 f180;
    s16 f184;
    u8 pad190[10];
    s32 f190;
    u8 pad19c[8];
    s32 f19c;
    f32 f1a0;
    void * f1a4;
    void * f1a8;
    s32 f1ac;
    u8 pad1bc[12];
    s32 f1bc;
    u8 pad1e4[36];
    s32 f1e4;
    u8 pad1f0[8];
    s32 f1f0[3];
    s32 f1fc[3];
    u8 pad20c[4];
    s32 f20c;
    s16 f210;
    s16 f212;
    s16 f214;
    s16 f216;
    s16 f218;
    s16 f21a;
    u8 pad220[4];
    s32 f220;
    s32 f224;
} KerwanBossUpkeepVars;
/* Shared upkeep of the Kerwan boss each frame: initializes it, applies hits (with a flinch once
   enough damage has built up), sends it back to an anchor moby when it has strayed far, sets the
   fight phase from its health, shows the boss health bar, and tracks which anchor mobys the hero
   and the boss are on. */
s32 kerwan_boss_upkeep(void *self) {
    extern void kerwan_boss_init(void *);
    extern KerwanBossHit *damage_queue_get(void *, s32, s32);
    extern s32 moby_weapon_item(void *);
    extern void moby_hit_flash_start_front(void *, void *);
    extern s32 moby_set_state(void *, s32, s32);
    extern s32 moby_killed(void *, s32, s32);
    extern void hud_l01_health_gauge_show(s32, s32, f32);
    extern void moby_colour_pulse_update(void *, void *);
    extern void moby_set_colour_packed(void *, s32);
    extern void enemy_roster_add(void *, s32);
    extern u8 *moby_moving_collision(void *);
    u8 *moby = self;
    KerwanBossUpkeepVars *pvars = *(KerwanBossUpkeepVars **)(moby+0x68);
    u8 *e, *collision;
    s32 i, j, best_group, best_index, state, node;
    s32 *path, *path2, *path3, *path4;
    f32 dist, best_dist, health_fraction;
    if (moby[0x20] == 0) kerwan_boss_init(moby);
    if (!kerwan_boss_attempt_counted && moby[0x95]) { kerwan_boss_attempt_counted=1; kerwan_boss_attempt_count++; }
    e=(u8 *)damage_queue_get(moby,-1,0);
    if (e) {
        if (frame_counter >= pvars->f19c && moby[0x20]!=11 && moby[0x95]!=3 && moby[0x95]!=0) {
            if (((KerwanBossHit *)e)->source) pvars->f57=moby_weapon_item(((KerwanBossHit *)e)->source);
            pvars->f40-=((KerwanBossHit *)e)->damage;
            pvars->f19c=frame_counter+8;
            pvars->f37=255;
            moby_hit_flash_start_front(moby,(u8 *)pvars+0x30);
            pvars->f1a0+=((KerwanBossHit *)e)->damage;
            if (pvars->f1a0 >= (f32)pvars->f44/10.0f) {
                moby_set_state(moby,11,-1);
                pvars->f1a0=-1000.0f;
            }
        }
        moby[0xA8]=255;
    }
    if ((frame_counter&31)==(((s32)moby>>8)&31) && moby[0x20]!=8 && moby[0x20]!=9) {
        best_group=-1; best_index=-1; best_dist=1000000.0f;
        for(i=0;i<3;i++) {
            dist=dist2_xy(moby+0x10,moby_array+(pvars->f1f0[i]<<8)+0x10);
            if(dist<best_dist) {best_dist=dist;best_group=0;best_index=i;}
            dist=dist2_xy(moby+0x10,moby_array+(pvars->f1fc[i]<<8)+0x10);
            if(dist<best_dist) {best_dist=dist;best_group=1;best_index=i;}
        }
        if(best_dist>400.0f) {pvars->f218=best_group;pvars->f21a=best_index;moby_set_state(moby,6,-1);}
    }
    health_fraction=pvars->f40/(f32)pvars->f44;
    if(health_fraction<=0.0f) {
        if(pvars->f1bc==0) {
            if(moby[0x95]!=3) moby_killed(moby,0x200,3);
            moby_set_state(moby,12,3);
        } else moby_set_state(moby,4,-1);
    }
    if(health_fraction>0.666f) pvars->f190=1; else if(health_fraction>0.333f) pvars->f190=2; else pvars->f190=3;
    if(pvars->f1bc==2) {
        if(pvars->f218) e=moby_array_sda+(pvars->f1fc[pvars->f21a]<<8);
        else e=moby_array_sda+(pvars->f1f0[pvars->f21a]<<8);
        vec_rotate_by_matrix((u8 *)pvars+0x260,(u8 *)pvars+0x250,e+0xC0);
        vec_add_ba((u8 *)pvars+0x260,(u8 *)pvars+0x260,e+0x10);
    }
    if(((KerwanBossHeroView *)&hero)->count<pvars->f220 && pvars->f1e4<=0) pvars->f224=1;
    pvars->f220=((KerwanBossHeroView *)&hero)->count;
    if(moby[0x95] && moby[0x95]!=3) {
        hud_l01_health_gauge_show(4,0,health_fraction<0.0f?0.0f:health_fraction);
        if(!kerwan_boss_health_bar.owner) {kerwan_boss_health_bar.owner=moby;kerwan_boss_health_bar.timer=0;}
    } else if(kerwan_boss_health_bar.owner==moby) kerwan_boss_health_bar.owner=0;
    moby_colour_pulse_update(moby,(u8 *)pvars+0x30);
    if(!pvars->f30) moby_set_colour_packed(moby,pvars->f20c);
    enemy_roster_add(moby,3);
    qzero((u8 *)pvars+0x2D0);qzero((u8 *)pvars+0x350);
    pvars->f180=((KerwanBossHeroView *)&hero)->clock;
    pvars->f184=1;
    if(pvars->f108) pvars->f1a4=pvars->f108;
    if(pvars->f1a4) {
        for(j=0;j<3;j++) {
            if(((KerwanBossHeroView *)&hero)->node==moby_array+(pvars->f1f0[j]<<8)) {pvars->f214=0;pvars->f216=j;}
            else if(((KerwanBossHeroView *)&hero)->node==moby_array+(pvars->f1fc[j]<<8)) {pvars->f214=1;pvars->f216=j;}
            if(pvars->f1a4==moby_array+(pvars->f1f0[j]<<8)) {pvars->f210=0;pvars->f212=j;}
            else if(pvars->f1a4==moby_array+(pvars->f1fc[j]<<8)) {pvars->f210=1;pvars->f212=j;}
        }
        if(pvars->f21a==-1) pvars->f21a=pvars->f212;
        if(pvars->f218==-1) pvars->f218=pvars->f210;
        collision=moby_moving_collision(pvars->f1a4);
        if(collision) *(vu0_q *)((u8 *)pvars+0x240)=*(vu0_q *)(collision+0x10);
        if(pvars->f1a8!=pvars->f1a4) {pvars->f1a8=pvars->f1a4;pvars->f1ac=0;}
    }
}
/* localdecomp:end func_L16_003CB420 */
