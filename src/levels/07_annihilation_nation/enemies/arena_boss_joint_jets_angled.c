#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/enemies/arena_boss_joint_jets_angled.h"

/* localdecomp:start func_L07_003B7408 */
#include "vu0.h"
typedef union { vu0_q q; f32 f[4]; } V_003B7408;
__asm__(".extern D_L07_001DE480,4");
extern V_003B7408 jumping_boss_jet_params __attribute__((section(".sdata")));
/* Sprays three jet particles from a joint of the moby: the direction is the reverse of the
   joint's third axis, turned by angle about its second axis, and the particles start offset
   units along it. */
void arena_boss_joint_jets_angled(void *moby, s32 joint, f32 offset, f32 angle) {
    extern void moby_joint_matrix(void *,s32,void *);
    extern void vec_rotate_axis(void *,void *,void *,f32);
    extern void vec_set_length(void *,void *,f32);
    extern void vec_jitter(void *,f32);
    extern f32 rand_range(f32,f32);
    extern void vec_scale(void *,void *,f32);
    extern void particle_spawn_jet(s32,void *,void *,void *,s32);
    V_003B7408 matrix[4],direction,offset_vector,origin,position,velocity;
    V_003B7408 *config=&jumping_boss_jet_params;
    s32 i;
    moby_joint_matrix(moby,joint,matrix);
    vec_neg(&direction,&matrix[2]);
    vec_rotate_axis(&direction,&direction,&matrix[1],angle);
    vec_set_length(&direction,&direction,1.0f);
    vec_scale(&offset_vector,&direction,offset);
    vec_add_ab(&origin,&matrix[3],&offset_vector);
    for(i=0;i<3;i++) {
        position.q=origin.q;
        vec_jitter(&position,0.1f);
        vec_scale(&velocity,&direction,rand_range(0.20000001788139343f,0.24000000953674316f));
        particle_spawn_jet(0,&position,&velocity,config,i<2);
        config++;
    }
}
/* localdecomp:end func_L07_003B7408 */

/* localdecomp:start func_L07_003B7548 */
#include "vu0.h"
typedef struct { u8 b[16]; } ArenaBossDamageBlock;
extern u8 annihilation_camera[];
extern u8 *annihilation_moby_base;
extern s32 zero_vector;
__asm__(".extern D_L07_001D66B0, 16");
extern void arena_boss_init(u8 *);
extern void arena_boss_take_damage(u8 *);
extern s32 walker_step_in_place(void *);
extern s32 timer_tick_short(void *);
extern void arena_boss_set_state(void *, s32);
extern void arena_boss_leap_to_cuboid(u8 *);
extern s32 moby_state_entered(void *);
extern void sound_stream_queue_add(s32, void *, s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern void arena_boss_flame_burst(u8 *);
extern void cone_wave_spawn(void *, void *, s32, f32);
extern void arena_boss_return_and_attack(u8 *);
extern f32 moby_anim_frame_number(void *);
extern void whip_request_hit(s32);
extern void whip_set_state(s32, s32, s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void arena_boss_leap_around_target(u8 *);
extern void arena_boss_jets(void *);
extern void arena_boss_face_target(u8 *);
extern s32 walker_step_facing_point(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 rand_below(s32);
extern void arena_boss_leap_near_target(u8 *);
extern void moby_set_colour(void *, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32);
extern void enemy_group_kill(void *);
extern void arena_boss_run_travel_callback(int, void (*)(void));

/* Per-frame update of a large arena enemy with a three-phase health bar, probably a boss: runs
   setup and damage handling, then its state machine of attacks, leaps and death. */
void arena_boss_update(u8 *moby) {
    u8 *vars;

    if (moby[0x20] == 0) arena_boss_init(moby);
    arena_boss_take_damage(moby);
    vars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 1:
        break;
    case 2:
        walker_step_in_place(moby);
        if (timer_tick_short(vars + 0x19E)) arena_boss_set_state(moby, 3);
        break;
    case 3:
        vars[0x1AE] = 1;
        arena_boss_leap_to_cuboid(moby);
        break;
    case 5:
        if (moby_state_entered(moby)) {
            *(u16 *)(moby + 0x34) |= 0x5000;
            if (*(s16 *)(vars + 0x29C) == 0) {
                ((s32 (*)(s32, void *, s32, s32))sound_stream_queue_add)(16, moby, 0, 100);
                *(s16 *)(vars + 0x29C) = 333;
            }
        }
        if (moby[0x60] & 2) arena_boss_set_state(moby, 6);
        break;
    case 6:
        if (moby_state_entered(moby)) vars[0x29A] = 0;
        walker_step_in_place(moby);
        *(f32 *)(vars + 0x218) = angle_sub(fast_atan2(*(f32 *)(vars + 0x70) - *(f32 *)(moby + 0x10),
                                                          *(f32 *)(vars + 0x74) - *(f32 *)(moby + 0x14)),
                                            *(f32 *)(moby + 0xF8));
        if (moby[0x42] == 6 && anim_frame_reached(moby, 20.5f)) {
            vu0_v4 pos;
            {
                u8 *g = annihilation_camera;
                f32 a;
                vars[0x29A]++;
                *(f32 *)(g + 0x20) = 0.1f;
                *(s32 *)(g + 0x28) = 25;
                *(s32 *)(g + 0x2C) = 0;
                *(f32 *)(g + 0x40) = 0.1f;
                *(s32 *)(g + 0x48) = 25;
                arena_boss_flame_burst(moby);
                pos = *(vu0_v4 *)(moby + 0x10);
                a = angle_add(*(f32 *)(moby + 0xF8), *(f32 *)(vars + 0x1F8));
                cone_wave_spawn(moby, &pos, vars[0x44], a);
            }
        }
        if (moby[0x60] & 2) {
            if (vars[0x296] == 0) {
                if (vars[0x29A] >= 4) arena_boss_set_state(moby, 7);
            } else if (vars[0x29A] >= 5) {
                arena_boss_return_and_attack(moby);
            }
        }
        break;
    case 7:
        walker_step_in_place(moby);
        if (moby[0x60] & 2) arena_boss_return_and_attack(moby);
        break;
    case 8:
        if (moby[0x42] == 4) {
            f32 d = moby_anim_frame_number(moby);
            if (d >= 30.0f && d <= 50.0f) whip_request_hit(*(s32 *)(vars + 0x288));
            if (anim_frame_reached(moby, 20.0f)) whip_set_state(*(s32 *)(vars + 0x288), 1, 8);
            if (anim_frame_reached(moby, 45.0f)) {
                class_sound_play(10, 0, moby, 0x1A1F);
                whip_set_state(*(s32 *)(vars + 0x288), 2, 8);
            }
        }
        walker_step_in_place(moby);
        if (moby[0x60] & 2) {
            whip_set_state(*(s32 *)(vars + 0x288), 0, 8);
            arena_boss_leap_around_target(moby);
        }
        break;
    case 9:
        if (moby[0x42] == 5) {
            f32 d = moby_anim_frame_number(moby);
            if (d >= 30.0f && d <= 90.0f) whip_request_hit(*(s32 *)(vars + 0x288));
            if (anim_frame_reached(moby, 15.0f) || anim_frame_reached(moby, 55.0f))
                whip_set_state(*(s32 *)(vars + 0x288), 1, 8);
            if (anim_frame_reached(moby, 45.0f) || anim_frame_reached(moby, 80.0f)) {
                class_sound_play(10, 0, moby, 0x1A1F);
                whip_set_state(*(s32 *)(vars + 0x288), 2, 8);
            }
        }
        walker_step_in_place(moby);
        if (moby[0x60] & 2) {
            whip_set_state(*(s32 *)(vars + 0x288), 0, 8);
            arena_boss_leap_around_target(moby);
        }
        break;
    case 10:
        if (moby_state_entered(moby)) {
            u8 *q = vars + 0x90;
            *(s32 *)(q + 0x38) |= 0x415;
            *(f32 *)(q + 0x20) = 0.072000004f;
            *(f32 *)(q + 0x28) = 0.40000004f;
            *(f32 *)(q + 0x24) = 0.072000004f;
        }
        if (moby[0x42] == 1 && moby_anim_frame_number(moby) > 5.0f) {
            arena_boss_jets(moby);
            arena_boss_face_target(moby);
            walker_step_facing_point(moby, vars + 0x270);
        } else {
            walker_step_in_place(moby);
        }
        if (moby[0x60] & 2) arena_boss_set_state(moby, 11);
        break;
    case 11: {
        vu0_v4 v;
        vu0_v4 *pv;
        f32 t;
        if (moby_state_entered(moby)) *(f32 *)(vars + 0x28C) = vec_distance_xy(moby + 0x10, vars + 0x270);
        arena_boss_jets(moby);
        arena_boss_run_travel_callback((s32)moby, *(void (**)(void))(vars + 0x290));
        arena_boss_face_target(moby);
        pv = &v;
        *pv = *(vu0_v4 *)(vars + 0x270);
        t = vec_distance_xy(moby + 0x10, pv);
        v.z += t * 20.0f / *(f32 *)(vars + 0x28C) + 2.0f;
        if (walker_step_facing_point(moby, pv) & 0x80) arena_boss_set_state(moby, 12);
        break;
    }
    case 12:
        arena_boss_run_travel_callback((s32)moby, *(void (**)(void))(vars + 0x290));
        if (moby[0x42] != 3 || moby_anim_frame_number(moby) <= 3.0f) {
            arena_boss_jets(moby);
            arena_boss_face_target(moby);
            walker_step_facing_point(moby, vars + 0x270);
        } else {
            if (moby_state_entered(moby)) {
                if (vars[0x297] != 14) {
                    u8 *g = annihilation_camera;
                    *(s32 *)(g + 0x2C) = 0;
                    *(f32 *)(g + 0x20) = 0.05f;
                    *(s32 *)(g + 0x28) = 12;
                    *(s32 *)(g + 0x48) = 12;
                    *(f32 *)(g + 0x40) = 0.05f;
                }
                arena_boss_flame_burst(moby);
            }
            *(s32 *)(vars + 0xC8) &= ~0x415;
            walker_step_in_place(moby);
        }
        if (moby[0x60] & 2) {
            if (vars[0x296] == 0 && (vars[0x29B] & 1)) {
                ((s32 (*)(s32, void *, s32, s32))sound_stream_queue_add)(9, moby, 0, 100);
                vars[0x29B] |= 1;
            }
            arena_boss_set_state(moby, vars[0x297]);
        }
        break;
    case 13:
        if (moby_state_entered(moby)) {
            *(s32 *)(vars + 0xC8) &= ~0x415;
            *(u16 *)(moby + 0x34) &= ~0x5000;
            if (*(f32 *)(vars + 0x138) > 0.0f) *(f32 *)(vars + 0x138) = 0.0f;
            if (vars[0x296] == 1) sound_stream_queue_add(3, annihilation_moby_base + (*(s32 *)(vars + 0x280) << 8), 0, 100);
        }
        walker_step_in_place(moby);
        if (moby[0x60] & 2) arena_boss_leap_to_cuboid(moby);
        break;
    case 14:
        if (moby_state_entered(moby)) *(s16 *)(vars + 0x294) = rand_below(100) + 200;
        walker_step_in_place(moby);
        timer_tick_short(vars + 0x294);
        if (moby[0xBC] == 3) {
            arena_boss_leap_near_target(moby);
        } else if (*(s16 *)(vars + 0x294) == 0) {
            if (moby[0xBC] == 2) {
                arena_boss_set_state(moby, 15);
                moby[0xBC] = 0;
            } else if (moby[0xBC] == 1) {
                arena_boss_set_state(moby, 16);
                moby[0xBC] = 0;
            }
        }
        break;
    case 15:
    case 16:
        walker_step_in_place(moby);
        if (moby[0x60] & 2) arena_boss_set_state(moby, 14);
        break;
    /* State 17 is death: recolor, announcer line, burst of debris, then remove the group. */
    case 17:
        walker_step_in_place(moby);
        if (moby[0x60] & 2) {
            ArenaBossDamageBlock saved = *(ArenaBossDamageBlock *)(vars + 0x180);
            moby_set_colour(moby, saved.b[4], saved.b[5], saved.b[6]);
            sound_stream_queue_add(7, annihilation_moby_base + (*(s32 *)(vars + 0x280) << 8), 0, 100);
            func_L01_00451FE0(moby, 0x3FFF, &zero_vector, 3.0f, 6.0f, 10.0f, 16.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                              255, 180, 0, 0, 35, 0, 3);
            enemy_group_kill(moby);
        }
        break;
    }
}
/* localdecomp:end func_L07_003B7548 */

/* localdecomp:start func_L07_003B7E40 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 moby_get_colour_packed(void *);
extern void arena_boss_reset(void *);
extern void arena_boss_start(void *);

/* One-time setup of the boss: fills in the tuning values and walker speeds in its pvars, stores
   the reset and start callbacks and resets it. */
void arena_boss_init(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u16 max_health;

    vars[0x58] = 0x14;
    vars[0x5A] = 0xE;
    *(f32 *)(vars + 0x40) = 1.0f;
    vars[0x3E] = 3;
    *(u16 *)(vars + 0x2A0) = *(u16 *)(vars + 0x34);
    vars[0x3F] = 0;
    vars[0x64] = 0;
    max_health = *(u16 *)(moby + 0xB6);
    vars[0x39] = 0;
    *(f32 *)(vars + 0x90) = 2.5f;
    *(f32 *)(vars + 0x94) = 1.2f;
    *(f32 *)(vars + 0x98) = 1.2f;
    *(f32 *)(vars + 0x9C) = 1.2f;
    *(f32 *)(vars + 0xA0) = 3.1415927f;
    *(f32 *)(vars + 0xC0) = 0.78539819f;
    *(f32 *)(vars + 0xBC) = 0.00392f;
    *(f32 *)(vars + 0xC4) = 0.5f;
    *(u16 *)(vars + 0x2A2) = max_health;
    walker_set_params(moby, 0.0028000002f, 0.14000002f, 0.0050265486f, 0.12566371f);
    *(void **)(vars + 0x194) = arena_boss_start;
    *(void **)(vars + 0x198) = arena_boss_reset;
    *(u8 *)(vars + 0x1AD) = 0xFF;
    *(s16 *)(vars + 0x19C) = -1;
    *(s32 *)(vars + 0x2A4) = moby_get_colour_packed(moby);
    arena_boss_reset(moby);
}
/* localdecomp:end func_L07_003B7E40 */

/* localdecomp:start func_L07_003B7F80 */
typedef struct { u8 pad[0x144]; u8 *owner; s32 ticks; } CameraClaimSlot;
typedef struct { u8 pad[0xBC]; u8 status; u8 padBD[0x100-0xBD]; } ArenaBossHelperMoby;
extern u8 annihilation_camera[];
extern u8 *annihilation_moby_base;
/* Handles the boss's damage each frame: applies hits, moves to the next phase when health falls
   below 65% and then 30%, enters the death state at zero, updates the health display and
   probably the camera focus. */
void arena_boss_take_damage(u8 *moby) {
    extern u8 *damage_queue_get(void *, s32, s32);
    extern f32 moby_hit_damage(void *, void *);
    extern void item_damage_tally_add(void *, s32, f32);
    extern void moby_hit_flash_start_front(void *, void *);
    extern void moby_colour_pulse_update(void *, void *);
    extern void moby_set_colour_packed(void *, s32);
    extern void whip_set_state(s32, s32, s32);
    extern void arena_boss_set_state(void *, s32);
    extern void sound_stream_queue_add(s32, void *, s32, s32);
    extern void enemy_group_kill(void *);
    extern void hud_l01_gauge_show(s32, s32, s32, f32);
    extern void enemy_roster_add(void *, s32);
    extern s32 arena_controller_target_zone(void *);
    extern void enemy_find_target(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void arena_boss_drive_joints(u8 *);
    extern s32 moby_is_triggered(void *);
    extern s32 rand_below(s32);
    extern void moby_set_triggered(void *, s32);
    extern s32 timer_tick_short(void *);
    extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
    extern f32 vec_distance_squared(void *, void *);
    extern void moby_ground_probe(void *);
    u8 *vars;
    u8 *hit;
    s32 animation;
    f32 damage;
    vars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 1) return;
    hit = damage_queue_get(moby, -1, 0);
    damage = moby_hit_damage(moby, hit);
    moby[0xA8] = 255;
    if ((*(u16 *)(moby + 0x34) & 0x4000) && damage > 0.0f) {
        if (hit && *(u8 **)(hit + 0x20) && *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x1A1C) damage = 1.0f;
        *(f32 *)(vars + 0x30) -= damage;
        item_damage_tally_add(moby, vars[0x47], damage);
        vars[0x187] = 255;
        moby_hit_flash_start_front(moby, vars + 0x180);
        if (*(s16 *)(vars + 0x34) * 0.1f <= damage) {
            ArenaBossHelperMoby *row = (ArenaBossHelperMoby *)(annihilation_moby_base + (*(s32 *)(vars + 0x280) << 8));
            if (!row->status) row->status = 2;
        }
    }
    moby_colour_pulse_update(moby, vars + 0x180);
    if (*(s16 *)(vars + 0x180) == 0) moby_set_colour_packed(moby, *(s32 *)(vars + 0x2A4));
    if (vars[0x296] == 0) {
        if (*(f32 *)(vars + 0x30) < *(s16 *)(vars + 0x34) * 0.65f) {
            whip_set_state(*(s32 *)(vars + 0x288), 0, 8);
            arena_boss_set_state(moby, 13);
            vars[0x296] = 1;
            {
                ArenaBossHelperMoby *row = (ArenaBossHelperMoby *)((*(s32 *)(vars + 0x280) << 8) + (s32)annihilation_moby_base);
                *(f32 *)(vars + 0x30) = *(s16 *)(vars + 0x34) * 0.65f;
                row->status = 3;
            }
        }
    } else if (vars[0x296] == 1) {
        if (*(f32 *)(vars + 0x30) < *(s16 *)(vars + 0x34) * 0.3f) {
            whip_set_state(*(s32 *)(vars + 0x288), 0, 8);
            vars[0x296] = 2;
            {
                ArenaBossHelperMoby *row = (ArenaBossHelperMoby *)((*(s32 *)(vars + 0x280) << 8) + (s32)annihilation_moby_base);
                *(f32 *)(vars + 0x30) = *(s16 *)(vars + 0x34) * 0.3f;
                row->status = 4;
            }
            sound_stream_queue_add(10, moby, 0, 100);
        }
    }
    if (*(f32 *)(vars + 0x30) <= 0.0f) {
        vars[0x299] = 0;
        whip_set_state(*(s32 *)(vars + 0x288), 0, 8);
        arena_boss_set_state(moby, 17);
        return;
    }
    if (vars[0x5E]) {
        enemy_group_kill(moby);
        vars[0x5E] = 0;
        return;
    }
    if (vars[0x60]) {
        enemy_group_kill(moby);
        vars[0x60] = 0;
        return;
    }
    if (vars[0x299]) {
        if ((*(CameraClaimSlot *)annihilation_camera).owner != moby && (*(CameraClaimSlot *)annihilation_camera).owner == 0) {
            (*(CameraClaimSlot *)annihilation_camera).owner = moby;
            (*(CameraClaimSlot *)annihilation_camera).ticks = 0;
        }
    } else if ((*(CameraClaimSlot *)annihilation_camera).owner == moby) (*(CameraClaimSlot *)annihilation_camera).owner = 0;
    hud_l01_gauge_show(3, 2, (*(CameraClaimSlot *)annihilation_camera).owner != moby, *(f32 *)(vars + 0x30) / *(s16 *)(vars + 0x34));
    enemy_roster_add(moby, 3);
    animation = arena_controller_target_zone(*(void **)(vars + 0x190));
    enemy_find_target(moby, 0.0f, 0.0f, 1.0f, animation, 0, 0, 0, 0, 1, 0, 0, 0);
    arena_boss_drive_joints(moby);
    if (moby_is_triggered(moby)) {
        if (*(s16 *)(vars + 0x29E) == 0) {
            ArenaBossHelperMoby *row = (ArenaBossHelperMoby *)(annihilation_moby_base + (*(s32 *)(vars + 0x280) << 8));
            if (!row->status) row->status = 1;
            if (rand_below(2)) sound_stream_queue_add(0, moby, 0, 100);
            else sound_stream_queue_add(1, moby, 0, 100);
            *(s16 *)(vars + 0x29E) = 1000;
        }
        moby_set_triggered(moby, 0);
    }
    timer_tick_short(vars + 0x29C);
    joint_layer_scale_by_flag(moby, 4, vars + 0x230, 2.5f);
    if (vec_distance_squared(annihilation_camera, moby + 0x10) < 5625.0f) {
        moby_ground_probe(moby);
        moby[0x6F] = 70;
    }
}
/* localdecomp:end func_L07_003B7F80 */

/* localdecomp:start func_L07_003B8448 */
extern void moby_remove(s32 p);
extern void arena_enemy_deactivate(void *);
extern void arena_boss_set_state(void *, s32);
extern u8 annihilation_camera[];

/* Resets the boss: removes its attached effect moby, clears the camera's pointer to it and puts
   it back in state 1. */
void arena_boss_reset(void *moby) {
    u8 *vars;
    s32 effect_moby;
    u8 *camera;

    vars = *(u8 **)((u8 *)moby + 0x68);
    effect_moby = *(s32 *)((u8 *)vars + 0x288);
    if (effect_moby != 0) {
        moby_remove(effect_moby);
        *(s32 *)((u8 *)vars + 0x288) = 0;
    }
    *(u8 *)(vars + 0x187) = 0;
    *(u8 *)(vars + 0x188) = 0;
    *(u8 *)(vars + 0x189) = 0;
    camera = annihilation_camera;
    if (*(void **)(camera + 0x144) == moby) {
        *(void **)(camera + 0x144) = 0;
    }
    arena_enemy_deactivate(moby);
    arena_boss_set_state(moby, 1);
}
/* localdecomp:end func_L07_003B8448 */

/* localdecomp:start func_L07_003B84C0 */
extern u8 story_flags[];
extern u8 player_bolts[];
extern s32 whip_spawn(f32, u8 *, s32, void *, s32);
/* Starts the boss: scales its health by the hero's maximum health (fixed at 1000 in challenge
   mode), picks its tint, spawns the attached effect moby and enters state 2. */
void arena_boss_start(void *moby_arg) {
    u8 *moby = moby_arg;
    extern s32 challenge_mode_active(void);
    extern f32 annihilation_scale_curve(s32);
    extern f32 hero_armor_damage_factor(s32);
    extern void arena_enemy_activate(u8 *);
    u8 *cached_hero_stats = story_flags;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 ratio, health;
    u8 tint;
    vu0_v4 effect_offset;
    if (!cached_hero_stats[0x83]) {
        cached_hero_stats[0x83] = player_bolts[8];
        cached_hero_stats[0xD7] = player_bolts[0x40];
    }
    if (challenge_mode_active()) {
        *(s16 *)(vars + 0x34) = 1000;
        *(f32 *)(vars + 0x30) = 1000.0f;
        ratio = 1000.0f / (f32)*(s16 *)(vars + 0x2A0);
    } else {
        ratio = annihilation_scale_curve(cached_hero_stats[0x83]);
        *(s16 *)(vars + 0x34) = (f32)*(s16 *)(vars + 0x2A0) * ratio;
        *(f32 *)(vars + 0x30) = (f32)*(s16 *)(vars + 0x34);
    }
    health = ratio * (f32)*(s16 *)(vars + 0x2A2);
    if (health > 65535.0f) health = 65535.0f;
    *(s16 *)(moby + 0xB6) = health;
    tint = (u8)(((f32)story_flags[0x83] / hero_armor_damage_factor(story_flags[0xD7])) * 0.125f);
    vars[0x296] = 0;
    vars[0x44] = tint;
    vars[0x45] = tint;
    vars[0x46] = tint;
    *(vu0_q *)&effect_offset = 0;
    effect_offset.z = 3.0f;
    *(s32 *)(vars + 0x288) = whip_spawn(*(f32 *)(*(u8 **)(vars + 0x190) + 0x18), moby, 0, &effect_offset, vars[0x45]);
    vars[0x299] = 0;
    vars[0x29B] = 0;
    *(s16 *)(vars + 0x29C) = 0;
    *(s16 *)(vars + 0x29E) = 0;
    arena_enemy_activate(moby);
    arena_boss_set_state(moby, 2);
}
/* localdecomp:end func_L07_003B84C0 */

/* localdecomp:start func_L07_003B8690 */
/* Starts the animation that goes with the new state, if it is not already playing, and sets the
   boss's state. */
void arena_boss_set_state(void *moby_arg, s32 state) {
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    u8 *moby=moby_arg;
    switch(state) {
    case 1: break;
    case 2:
        if(moby[0x43] != 12) moby_anim_blend(moby,12,0,0);
        break;
    case 5:
        if(moby[0x43] != 9) moby_anim_blend(moby,9,0,3);
        break;
    case 6:
        if(moby[0x43] != 6) moby_anim_blend(moby,6,0,3);
        break;
    case 7:
        if(moby[0x43] != 10) moby_anim_blend(moby,10,0,3);
        break;
    case 8:
        if(moby[0x43] != 4) moby_anim_blend(moby,4,0,3);
        break;
    case 9:
        if(moby[0x43] != 5) moby_anim_blend(moby,5,0,3);
        break;
    case 10:
        if(moby[0x43] != 1) moby_anim_blend(moby,1,0,3);
        break;
    case 11:
        if(moby[0x43] != 2) moby_anim_blend(moby,2,0,3);
        break;
    case 12:
        if(moby[0x43] != 3) moby_anim_blend(moby,3,0,3);
        break;
    case 13:
        if(moby[0x43] != 15) moby_anim_blend(moby,15,0,3);
        break;
    case 14:
        if(moby[0x43] != 12) moby_anim_blend(moby,12,0,3);
        break;
    case 15:
        if(moby[0x43] != 14) moby_anim_blend(moby,14,0,3);
        break;
    case 16:
        if(moby[0x43] != 13) moby_anim_blend(moby,13,0,3);
        break;
    case 17:
        if(moby[0x43] != 16) moby_anim_blend(moby,16,0,3);
        break;
    }
    moby_set_state(moby,state,-1);
}
/* localdecomp:end func_L07_003B8690 */

/* localdecomp:start func_L07_003B8870 */
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Clamps the angle at pvars +0x218 to 80 degrees either way, then drives the joint layer that
   follows it. */
void arena_boss_drive_joints(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if (*(f32 *)(vars + 0x218) > 1.3962634f) {
        *(f32 *)(vars + 0x218) = 1.3962634f;
    } else if (*(f32 *)(vars + 0x218) < -1.3962634f) {
        *(f32 *)(vars + 0x218) = -1.3962634f;
    }
    joint_layer_drive(moby, vars + 0x1B0, 1, 0.0432f, 0.43200005f);
}
/* localdecomp:end func_L07_003B8870 */

/* localdecomp:start func_L07_003B88F0 */
extern u8 *D_L07_001DF41C_sda;
__asm__(".extern D_L07_001DF41C_sda, 4");

extern f32 fast_atan2(f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);

/* Turns the boss's yaw toward a point: the position in its controller row, the target or its
   home point, chosen by the flags at pvars +0x298 and whether it is moving. */
void arena_boss_face_target(u8 *moby) {
    u8 *vars;
    u8 *look_point;
    u8 *yaw;
    f32 goal_yaw;

    vars = *(u8 **)(moby + 0x68);
    if (vars[0x298] & 4) {
        look_point = D_L07_001DF41C_sda + (*(s32 *)(vars + 0x280) << 8) + 0x10;
    } else {
        u8 flag = vars[0x298];
        if (0.0f < *(f32 *)(vars + 0x138)) {
            if (flag & 1) {
                look_point = *(u8 **)(vars + 0x190) + 0x10;
            } else {
                look_point = vars + 0x70;
            }
        } else {
            if (flag & 2) {
                look_point = *(u8 **)(vars + 0x190) + 0x10;
            } else {
                look_point = vars + 0x70;
            }
        }
    }
    yaw = moby + 0xF8;
    goal_yaw = fast_atan2(*(f32 *)look_point - *(f32 *)(moby + 0x10),
                      *(f32 *)(look_point + 4) - *(f32 *)(moby + 0x14));
    angle_approach((char *)yaw, (char *)vars + 0x144, 0, goal_yaw, *(f32 *)(vars + 0xA4),
                  *(f32 *)(vars + 0xA8), *(f32 *)(vars + 0xAC));
}
/* localdecomp:end func_L07_003B88F0 */

/* localdecomp:start func_L07_003B89C0 */
/* Calls fn if it is set; the first argument is not used. */
void arena_boss_run_travel_callback(int unused, void (*callback)(void)) {
    if (callback)
        callback();
}
/* localdecomp:end func_L07_003B89C0 */

/* localdecomp:start func_L07_003B89E0 */
extern void sound_stream_queue_add(s32, void *, s32, s32);

extern f32 lensq_cc2e8(void *);
extern void arena_boss_set_state(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void arena_boss_update_leap_destination(u8 *);

/* Sends the boss into its next attack (state 8, or 9 after the first phase). If it is 12 or more
   units from its home point it first leaps to a spot 7 units from home toward its current
   position. */
void arena_boss_return_and_attack(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 from_home;
    s32 next_state;

    if (*(s16 *)(vars + 0x29E) == 0) {
        ((s32 (*)(s32, void *, s32, s32))sound_stream_queue_add)(8, moby, 0, 100);
        *(s16 *)(vars + 0x29E) = 0x3E8;
    }
    vec_sub_ba(&from_home, moby + 0x10, vars + 0x70);
    from_home.z = 0.0f;
    next_state = 8;
    if (vars[0x296] != 0) {
        next_state = 9;
    }
    if (lensq_cc2e8(&from_home) < 144.0f) {
        arena_boss_set_state(moby, next_state);
        return;
    }
    vec_set_length(&from_home, &from_home, 7.0f);
    vec_add_ab(vars + 0x270, vars + 0x70, &from_home);
    *(f32 *)(vars + 0x278) = *(f32 *)(*(u8 **)(vars + 0x190) + 0x18);
    vars[0x297] = next_state;
    vars[0x298] = 0;
    *(void **)(vars + 0x290) = arena_boss_update_leap_destination;
    arena_boss_set_state(moby, 10);
}
/* localdecomp:end func_L07_003B89E0 */

/* localdecomp:start func_L07_003B8AE0 */
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Travel callback: recomputes the leap destination 7 units from home toward the boss and adds
   the change in distance to the stored total. */
void arena_boss_update_leap_destination(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 from_home;
    f32 old_distance;
    f32 new_distance;

    old_distance = vec_distance_xy(moby + 0x10, vars + 0x270);
    vec_sub_ba(&from_home, moby + 0x10, vars + 0x70);
    from_home.z = 0.0f;
    vec_set_length(&from_home, &from_home, 7.0f);
    vec_add_ab(vars + 0x270, vars + 0x70, &from_home);
    *(f32 *)(vars + 0x278) = *(f32 *)(*(u8 **)(vars + 0x190) + 0x18);
    new_distance = vec_distance_xy(moby + 0x10, vars + 0x270);
    *(f32 *)(vars + 0x28C) += new_distance - old_distance;
}
/* localdecomp:end func_L07_003B8AE0 */

/* localdecomp:start func_L07_003B8BA0 */
extern f32 fast_atan2(f32, f32);
extern void vec_offset_by_angle_xy(f32 *, f32 *, f32, f32);
extern void arena_boss_set_state(void *, s32);

/* Leaps to a point 20 units from the target, on the side given by the angle from home to the
   target snapped to 45 degrees; state 6 follows. */
void arena_boss_leap_around_target(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *target = *(u8 **)(vars + 0x190);
    f32 angle;

    angle = fast_atan2(*(f32 *)(target + 0x10) - *(f32 *)(vars + 0x70),
                      *(f32 *)(target + 0x14) - *(f32 *)(vars + 0x74));
    vec_offset_by_angle_xy((f32 *)(vars + 0x270), (f32 *)(*(u8 **)(vars + 0x190) + 0x10),
                      (f32)(s32)(angle / 0.785398f) * 0.785398f, 20.0f);
    *(s32 *)(vars + 0x290) = 0;
    *(u8 *)(vars + 0x298) = 0;
    *(u8 *)(vars + 0x297) = 6;
    arena_boss_set_state(moby, 10);
}
/* localdecomp:end func_L07_003B8BA0 */

/* localdecomp:start func_L07_003B8C50 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *annihilation_cuboids;
extern void sound_stream_queue_add(s32, void *, s32, s32);
extern void arena_boss_set_state(void *, s32);

/* Leaps to the position of the cuboid whose index is at pvars +0x284; state 14 follows. After
   the first phase it also queues announcer line 15. */
void arena_boss_leap_to_cuboid(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if (vars[0x296] == 1) {
        sound_stream_queue_add(0xF, moby, 0, 0x64);
    }
    vars[0x299] = 0;
    *(u128_t *)(vars + 0x270) = *(u128_t *)(&annihilation_cuboids[(*(s32 *)(vars + 0x284) << 7) + 0x30]);
    vars[0x298] = 2;
    vars[0x297] = 0xE;
    *(s32 *)(vars + 0x290) = 0;
    arena_boss_set_state(moby, 10);
}
/* localdecomp:end func_L07_003B8C50 */

/* localdecomp:start func_L07_003B8CE0 */
extern void vec_set_length(void *, void *, f32);
extern void arena_boss_set_state(void *, s32);

/* Leaps to a point 20 units from the target on the boss's side of it, at the target's height;
   state 5 follows. */
void arena_boss_leap_near_target(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    vars[0x299] = 1;
    vec_sub_ab(vars + 0x270, moby + 0x10, *(u8 **)(vars + 0x190) + 0x10);
    *(s32 *)(vars + 0x278) = 0;
    vec_set_length(vars + 0x270, vars + 0x270, 20.0f);
    vec_add_ba(vars + 0x270, *(u8 **)(vars + 0x190) + 0x10, vars + 0x270);
    vars[0x298] = 1;
    *(s32 *)(vars + 0x290) = 0;
    vars[0x297] = 5;
    arena_boss_set_state(moby, 10);
    moby[0xBC] = 0;
}
/* localdecomp:end func_L07_003B8CE0 */

/* localdecomp:start func_L07_003B8D80 */
/* localdecomp:start func_L07_003B8D80 */
typedef int Q_003B8D80 __attribute__((mode(TI)));
extern u8 *particle_texture_lists_l07[];
/* Throws a burst of 120 flame particles in random directions from above the moby. */
void arena_boss_flame_burst(u8 *moby) {
    extern void vec_jitter(void *, f32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern s32 rand_int(s32, s32);
    extern s32 colour_lerp(s32, s32, f32);
    extern s32 rand_below(s32);
    extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    Q_003B8D80 position, velocity;
    f32 speed, angle, pitch, x, y, z;
    s32 life, color;
    s32 i;
    u8 *particle;
    i = 119;
    do {
        position=*(Q_003B8D80 *)(moby+0x10);
        vec_jitter(&position, 2.0f);
        speed=rand_range(0.10000000894069672f,0.20000001788139343f);
        angle=rand_angle();
        pitch=rand_range(0.0f,0.785398006439209f);
        dir_from_angles(&velocity,speed,angle,pitch);
        vec_jitter(&velocity,0.06000000238418579f);
        life=rand_int(40,80);
        color=colour_lerp(0x808080,0xFFFFFF,rand_range(0.0f,1.0f));
        x=rand_range(210000.0f,315000.0f);
        y=rand_range(630000.0f,1050000.0f);
        z=rand_range(0.0020000000949949026f,0.004000000189989805f);
        particle=particle_spawn_flame(&position,&velocity,life,color,rand_below(2)?3:-3,96,0,x,y,z,0);
        if (particle) {
            u8 value=particle_texture_lists_l07[0x7C][1];
            particle[3]=68;
            particle[2]=value;
        }
    } while (--i >= 0);
}
/* localdecomp:end func_L07_003B8D80 */
/* localdecomp:end func_L07_003B8D80 */

/* localdecomp:start func_L07_003B8F88 */
void arena_boss_joint_jets(void *, s32);

/* Sprays the jet particles from joints 2 and 3. */
void arena_boss_jets(void *moby) {
    arena_boss_joint_jets(moby, 2);
    arena_boss_joint_jets(moby, 3);
}
/* localdecomp:end func_L07_003B8F88 */

/* localdecomp:start func_L07_003B8FC0 */
typedef union { u128_t q; f32 f[4]; } V_003B8FC0;
__asm__(".extern D_L07_001DE4B0,4");
extern V_003B8FC0 arena_boss_jet_params __attribute__((section(".sdata")));
/* Sprays three jet particles from a joint of the moby, back along the joint's third axis tilted
   by 45 degrees. */
void arena_boss_joint_jets(void *moby,s32 joint) {
    extern void moby_joint_matrix(void *,s32,void *);
    extern void vec_rotate_axis(void *,void *,void *,f32);
    extern void vec_set_length(void *,void *,f32);
    extern void vec_jitter(void *,f32);
    extern f32 rand_range(f32,f32);
    extern void vec_scale(void *,void *,f32);
    extern void particle_spawn_jet(s32,void *,void *,void *,s32);
    V_003B8FC0 matrix[4],direction,position,velocity;
    V_003B8FC0 *config=&arena_boss_jet_params;
    s32 i;
    f32 speed;
    moby_joint_matrix(moby,joint,matrix);
    vec_neg(&direction,&matrix[2]);
    vec_rotate_axis(&direction,&direction,&matrix[1],0.7853981852531433f);
    vec_set_length(&direction,&direction,1.0f);
    for(i=0;i<3;i++) {
        position.q=matrix[3].q;
        vec_jitter(&position,0.1f);
        speed=rand_range(0.20000001788139343f,0.24000000953674316f);
        vec_scale(&velocity,&direction,speed);
        particle_spawn_jet(0,&position,&velocity,config,i<2);
        config++;
    }
}
/* localdecomp:end func_L07_003B8FC0 */
