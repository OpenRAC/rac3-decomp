#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l08_001e1d40.h"
#include "names/variants/levels/08_aquatos/gameplay/aquatos_scripted_actor_update.h"
#include "vu0.h"

LINKER_REMNANT("asm/levels", func_L08_00399950);

/* localdecomp:start func_L08_00399970 */
/* Returns 0x600, probably the size of this class's pvars. */
s32 func_L08_00399970(void) {
    return 0x600;
}
/* localdecomp:end func_L08_00399970 */

/* localdecomp:start func_L08_00399978 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L08_001E13B0, 4");
__asm__(".extern D_L08_001E13B4, 4");
__asm__(".extern D_L08_001E13B8, 4");
__asm__(".extern D_L08_001E13BC, 4");
__asm__(".extern D_L08_001DDFB0, 4");
__asm__(".extern D_L08_001DDFC0, 8");
__asm__(".extern D_L08_001DDFD0, 8");
__asm__(".extern D_L08_001DDFE0, 1");

extern s32 game_mode_current_aquatos_us;
extern s32 aquatos_actor_last_hero_health;
extern s32 aquatos_actor_last_health_set;
extern s32 aquatos_actor_last_max_health;
extern s32 aquatos_actor_last_max_health_set;
extern f32 aquatos_actor_walk_anim_rate;
extern s32 D_L08_001DDFC0[2];
extern s32 aquatos_actor_attach_offset[2];
extern u8 aquatos_actor_near_line_played;
extern u8 *moby_array;
extern u8 D_L08_001D9A20[] __attribute__((section(".sdata")));
extern u8 camera_position[];
extern u8 hero[];
extern u8 hero_position[];
extern s32 player_bolts[];

extern void aquatos_actor_joints_update(u8 *);
extern s32 game_mode_in_cutscene(void);
extern s32 moby_state_entered(u8 *);
extern s32 moby_phase_entered(u8 *);
extern void controller_set_action_done(u8 *, s32);
extern s32 controller_queue_line(u8 *, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void moby_sounds_stop(u8 *, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_set_phase(u8 *, s32);
extern void moby_attach_to_joint(u8 *, s32, s32, s32);
extern s32 walker_step_in_place(u8 *);
extern void walker_set_params(f32, f32, f32, f32, u8 *);
extern s32 walker_jump_step(f32, f32, f32, u8 *);
extern s32 anim_frame_reached(f32, u8 *);
extern f32 angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern void enemy_find_target(u8 *, s32, f32, f32, void *, s32, s32, s32, f32, s32, s32, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 rand_below(s32);
extern s32 timer_tick_short(void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_add(f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern f32 lerp(f32, f32, f32);
extern void moby_change_to_state_2(u8 *);
extern s32 moby_is_in_state_3_aquatos(u8 *);

#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S32(p, o) (((struct { u8 _p[o]; s32 v; } *)(p))->v)
#define F32(p, o) (((struct { u8 _p[o]; f32 v; } *)(p))->v)
#define PTR(p, o) (((struct { u8 _p[o]; u8 *v; } *)(p))->v)
#define Q128(p, o) (((struct { u8 _p[o]; vu0_q v; } *)(p))->v)

/* Update of a controller-driven character. Its state selects what it does: wait, walk to a
   point, jump, probably fight (in phases kept at +0xBC), or move onto another moby. It reports
   finished actions to its controller and plays voice lines, including a periodic one. */
void aquatos_scripted_actor_update(u8 *moby) {
    vu0_v4 goal;
    vu0_v4 start;
    u8 *v;
    f32 angle;
    s32 phase;
    s32 one;

    aquatos_actor_joints_update(moby);
    v = PTR(moby, 0x68);
    if (game_mode_current_aquatos_us == 2) {
        U8(moby, 0x31) = 0;
        U16(moby, 0x34) |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        U8(moby, 0x31) = 1;
        U16(moby, 0x34) &= 0xFFFE;
    }
    if (aquatos_actor_last_health_set == 0) {
        aquatos_actor_last_health_set = 1;
        aquatos_actor_last_hero_health = S32(hero, 0x2850);
    }
    if (aquatos_actor_last_max_health_set == 0) {
        aquatos_actor_last_max_health_set = 1;
        aquatos_actor_last_max_health = player_bolts[2];
    }

    switch (U8(moby, 0x20)) {
    case 0:
        S32(moby, 0x98) = 0;
        U16(moby, 0x34) = (U16(moby, 0x34) | 0x43) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby_set_state(moby, 1, -1);
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            moby_anim_blend(moby, 0, 0, 0);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            moby_anim_blend(moby, 0, 0, S32(v, 0x47C));
        }
        S32(v, 0x3AC) = 1;
        S32(v, 0x3CC) = 2;
        walker_step_in_place(moby);
        if (U8(v, 0x490) != 0 && (U8(moby, 0x60) & 2) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            moby_anim_blend(moby, 1, 0, S32(v, 0x47C));
        }
        S32(v, 0x3CC) = 0;
        S32(v, 0x3AC) = 1;
        walker_step_in_place(moby);
        if (U8(v, 0x490) != 0 && (U8(moby, 0x60) & 2) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            moby_anim_blend(moby, 2, 0, S32(v, 0x47C));
        }
        S32(v, 0x3CC) = 0;
        S32(v, 0x3AC) = 1;
        walker_step_in_place(moby);
        if (U8(v, 0x490) != 0 && (U8(moby, 0x60) & 2) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            moby_anim_blend(moby, 0xC, 0, S32(v, 0x47C));
        }
        S32(v, 0x3AC) = 1;
        Q128(v, 0x280) = Q128(v, 0x4A0);
        walker_step_in_place(moby);
        if ((U8(moby, 0x60) & 2) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            walker_set_params(0.0028000001f, 0.050000004f, 0.020106195f, 2.0106194f, moby);
            moby_anim_blend(moby, 3, 0, S32(v, 0x47C));
        }
        {
            f32 q = F32(v, 0x240) / F32(v, 0x1B8);
            if (q < 0.7f) {
                q = 0.7f;
            }
            F32(moby, 0x48) = q;
        }
        S32(v, 0x3AC) = 0;
        if (U8(v, 0x490) != 0 && (U8(moby, 0x60) & 2) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            walker_set_params(0.0064000003f, 0.13000001f, 0.020106195f, 2.0106194f, moby);
            moby_anim_blend(moby, 4, 0, S32(v, 0x47C));
        }
        {
            f32 q = F32(v, 0x240) / F32(v, 0x1B8);
            if (q < 0.7f) {
                q = 0.7f;
            }
            F32(moby, 0x48) = q;
        }
        S32(v, 0x3AC) = 0;
        if (U8(v, 0x490) != 0 && (U8(moby, 0x60) & 2) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 9:
    case 15: {
        u8 *rot;
        u8 *w;
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            walker_set_params(0.0064000003f, 0.13000001f, 0.0050265486f, 0.50265485f, moby);
            moby_anim_blend(moby, 3, 0, S32(v, 0x47C));
        }
        rot = moby + 0xF8;
        w = PTR(PTR(moby, 0xB8), 0x68);
        angle = fast_atan2(F32(v, 0x4A0) - F32(moby, 0x10), F32(v, 0x4A4) - F32(moby, 0x14));
        angle_approach(rot, angle, F32(v, 0x1A4), F32(v, 0x1A8), F32(v, 0x1AC), w + 0x74, 0);
        F32(moby, 0x48) = F32(w, 0x74) / F32(v, 0x1AC) * aquatos_actor_walk_anim_rate;
        S32(v, 0x3AC) = 1;
        Q128(v, 0x280) = Q128(v, 0x4A0);
        if (U8(moby, 0x20) == 9 && U8(v, 0x490) != 0 && (U8(moby, 0x60) & 2) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
            break;
        }
        if (U8(moby, 0x20) == 0xF) {
            angle = fast_atan2(F32(v, 0x4A0) - F32(moby, 0x10), F32(v, 0x4A4) - F32(moby, 0x14));
            if (angle_between(F32(moby, 0xF8), angle) <= 0.034906585f) {
                moby_set_state(moby, 0x10, -1);
            }
        }
        break;
    }
    case 10:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            walker_set_params(0.0064000003f, 0.13000001f, 0.020106195f, 2.0106194f, moby);
            moby_anim_blend(moby, 0xE, 0, S32(v, 0x47C));
            vec_scale(v + 0x230, moby + 0xC0, 0.16000001f);
            S32(v, 0x268) = -1;
            qzero(v + 0x1E0);
            F32(v, 0x238) = 0.96000004f;
            S32(v, 0x220) = 0;
            S32(v, 0x218) = 0;
            S32(v, 0x21C) = 0;
        }
        angle = F32(v, 0x238) - 0.019200001f;
        F32(v, 0x230) = F32(v, 0x230) * 0.99000001f;
        F32(v, 0x234) = F32(v, 0x234) * 0.99000001f;
        S32(v, 0x3AC) = 1;
        S32(v, 0x3CC) = 1;
        F32(v, 0x238) = angle;
        if (angle < -0.80000007f) {
            F32(v, 0x238) = -0.80000007f;
        }
        if (walker_jump_step(11.0f, 18.0f, 28.0f, moby) != 0) {
            F32(moby, 0x48) = 1.0f;
            walker_step_in_place(moby);
            if (U8(v, 0x490) != 0) {
                controller_set_action_done(PTR(moby, 0xB8), 1);
            }
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            walker_set_params(0.0064000003f, 0.13000001f, 0.0050265486f, 0.50265485f, moby);
            aquatos_actor_near_line_played = 0;
            moby_set_phase(moby, 0);
        }
        enemy_find_target(moby, -1, 10.0f, 10.0f, 0, 0, 1, 1, 1.0f, 3, 0, 0, 0);
        walker_step_in_place(moby);
        phase = U8(moby, 0xBC);
        if (phase == 0) {
            if (moby_phase_entered(moby) != 0 || (U8(moby, 0x60) & 2) != 0) {
                if (rand_below(5) != 0) {
                    moby_anim_blend(moby, 0, 0, S32(v, 0x47C));
                } else {
                    moby_anim_blend(moby, 1, 0, S32(v, 0x47C));
                }
            }
            S32(v, 0x3AC) = 1;
            S32(v, 0x3CC) = 2;
            if (S16(v, 0xC4) == 1) {
                moby_set_phase(moby, 2);
            } else {
                angle = fast_atan2(F32(hero, 0x80) - F32(moby, 0x10), F32(hero, 0x84) - F32(moby, 0x14));
                if (1.3089969f < angle_between(F32(moby, 0xF8), angle)) {
                    moby_set_phase(moby, 1);
                }
            }
            if (vec_distance_xy(moby + 0x10, hero_position) < 10.0f) {
                if (aquatos_actor_near_line_played == 0) {
                    u8 *h = v + 0x5EC;
                    controller_queue_line(moby, *(s32 *)(h + rand_below(5) * 4));
                    aquatos_actor_near_line_played = 1;
                }
            }
            if (U8(v, 0x490) != 0) {
                controller_set_action_done(PTR(moby, 0xB8), 1);
            }
        } else if (one = 1, phase == one) {
            u8 *u = PTR(PTR(moby, 0xB8), 0x68);
            u8 *ratchet;
            u8 *rot;
            if (moby_phase_entered(moby) != 0) {
                moby_anim_blend(moby, 3, 0, S32(v, 0x47C));
            }
            ratchet = hero;
            rot = moby + 0xF8;
            angle = fast_atan2(F32(ratchet, 0x80) - F32(moby, 0x10), F32(ratchet, 0x84) - F32(moby, 0x14));
            angle_approach(rot, angle, F32(v, 0x1A4), F32(v, 0x1A8), F32(v, 0x1AC), u + 0x74, 0);
            F32(moby, 0x48) = F32(u, 0x74) / F32(v, 0x1AC) * aquatos_actor_walk_anim_rate;
            S32(v, 0x3AC) = phase;
            Q128(v, 0x280) = Q128(ratchet, 0x80);
            if (S16(v, 0xC4) == phase) {
                moby_set_phase(moby, 2);
            } else {
                angle = fast_atan2(F32(ratchet, 0x80) - F32(moby, 0x10), F32(ratchet, 0x84) - F32(moby, 0x14));
                if (angle_between(F32(moby, 0xF8), angle) <= 0.034906585f) {
                    moby_set_phase(moby, 0);
                }
            }
            if (U8(v, 0x490) != 0) {
                controller_set_action_done(PTR(moby, 0xB8), 1);
            }
        } else if (phase == 2) {
            if (moby_phase_entered(moby) != 0) {
                moby_anim_blend(moby, 5, 0, S32(v, 0x47C));
            }
            S32(v, 0x3AC) = 0;
            if ((U8(moby, 0x60) & 2) != 0) {
                moby_set_phase(moby, 3);
            }
        } else if (phase == 3) {
            if (moby_phase_entered(moby) != 0) {
                S16(v, 0x5D4) = 0x32;
                moby_anim_blend(moby, 6, 0, 0);
            }
            S32(v, 0x3AC) = 0;
            if (U8(v, 0x490) != 0 || (S16(v, 0xC4) != one && timer_tick_short(v + 0x5D4) != 0)) {
                moby_set_phase(moby, 4);
            } else if (S16(v, 0xC4) == one) {
                S16(v, 0x5D4) = 0x32;
            }
        } else if (phase == 4) {
            if (moby_phase_entered(moby) != 0) {
                moby_anim_blend(moby, 7, 0, 0);
            }
            S32(v, 0x3AC) = 0;
            if (anim_frame_reached(28.0f, moby) != 0) {
                if (U8(v, 0x490) != 0) {
                    controller_set_action_done(PTR(moby, 0xB8), 1);
                } else {
                    moby_set_phase(moby, 0);
                }
            }
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            moby_anim_blend(moby, 5, 0, S32(v, 0x47C));
        }
        S32(v, 0x3AC) = 0;
        if ((U8(moby, 0x60) & 2) != 0) {
            moby_set_state(moby, 0xD, -1);
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            moby_anim_blend(moby, 6, 0, 0);
        }
        S32(v, 0x3AC) = 0;
        if (U8(v, 0x490) != 0) {
            moby_set_state(moby, 0xE, -1);
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            moby_anim_blend(moby, 7, 0, 0);
        }
        S32(v, 0x3AC) = 0;
        if (U8(v, 0x490) != 0 && anim_frame_reached(28.0f, moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    /* States 16-18 ease onto the moby named by the linked moby's pvars +0x60, then wait for it
       to reach state 3. */
    case 16: {
        u8 *w;
        f32 f20;
        s32 idx;
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            controller_queue_line(PTR(moby, 0xB8), rand_below(2) == 0 ? S32(v, 0x5E8) : S32(v, 0x5E4));
            S16(v, 0x5D4) = U16(v, 0x47C);
            F32(v, 0x5D8) = 1.0f / (f32)S16(v, 0x47C);
            moby_anim_blend(moby, 9, 0, S32(v, 0x47C));
        }
        idx = S32(PTR(PTR(PTR(moby, 0xB8), 0xB8), 0x68), 0x60);
        S32(v, 0x3AC) = 0;
        Q128(v, 0x530) = *(vu0_q *)D_L08_001DDFC0;
        w = moby_array + (idx << 8);
        if (timer_tick_short(v + 0x5D4) == 0) {
            f20 = (f32)S16(v, 0x5D4) * F32(v, 0x5D8);
            vec_rotate_axis(&goal, aquatos_actor_attach_offset, D_L08_001D9A20, F32(w, 0xF8));
            vec_add_ba(&goal, w + 0x10, &goal);
            *(vu0_q *)&start = Q128(moby, 0x10);
            math_lerp_vec4(moby + 0x10, &goal, &start, f20);
            F32(moby, 0xF8) = lerp(angle_add(F32(w, 0xF8), 3.1415927f), F32(moby, 0xF8), f20);
        } else {
            vec_rotate_axis(&goal, aquatos_actor_attach_offset, D_L08_001D9A20, F32(w, 0xF8));
            vec_add_ab(&goal, w + 0x10, &goal);
            Q128(moby, 0x10) = *(vu0_q *)&goal;
            F32(moby, 0xF8) = angle_add(F32(w, 0xF8), 3.1415927f);
        }
        if ((U8(moby, 0x60) & 2) != 0) {
            s32 j = S32(PTR(PTR(PTR(moby, 0xB8), 0xB8), 0x68), 0x60);
            if (j != -1) {
                moby_change_to_state_2(moby_array + (j << 8));
            }
            moby_set_state(moby, 0x11, -1);
        }
        break;
    }
    case 17: {
        s32 idx;
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            moby_anim_blend(moby, 0xA, 0, 0);
        }
        {
            u8 *m = PTR(PTR(PTR(moby, 0xB8), 0xB8), 0x68);
            S32(v, 0x3AC) = 0;
            Q128(v, 0x530) = *(vu0_q *)D_L08_001DDFC0;
            idx = S32(m, 0x60);
        }
        if (idx != -1) {
            if (moby_is_in_state_3_aquatos(moby_array + (idx << 8)) != 0) {
                moby_set_state(moby, 0x12, -1);
            }
        }
        break;
    }
    case 18:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            moby_anim_blend(moby, 0xB, 0, 2);
        }
        S32(v, 0x3AC) = 0;
        if (anim_frame_reached(26.0f, moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    }

    if (U8(moby, 0x31) != 0) {
        if (vec_distance_squared(camera_position, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            U8(moby, 0x6F) = 0x16;
        }
    }
    if (U8(moby, 0x20) >= 2) {
        if (timer_tick_short(v + 0x5D6) != 0) {
            if (aquatos_actor_last_max_health == player_bolts[2]) {
                if ((f32)aquatos_actor_last_max_health * 0.1f <= (f32)(aquatos_actor_last_hero_health - S32(hero, 0x2850))) {
                    controller_queue_line(PTR(moby, 0xB8), rand_below(2) == 0 ? S32(v, 0x5DC) : S32(v, 0x5E0));
                    S16(v, 0x5D6) = 0x5DC;
                }
            }
        }
    }
    aquatos_actor_last_hero_health = S32(hero, 0x2850);
    aquatos_actor_last_max_health = player_bolts[2];
    S32(moby, 0xF0) = 0;
    S32(moby, 0xF4) = 0;
    if (U8(moby, 0x20) >= 2) {
        moby_attach_to_joint(moby, S32(v, 0x5D0), 0, 2);
    }
}
/* localdecomp:end func_L08_00399978 */
