#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_36.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vidcomic_1_special_edition_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

typedef struct T_0034F950 {
    u8 pad_00[0xD4];
    s32 unk_D4;
    s32 last_attack;
    s32 last_attack2;
} T_0034F950;

/* localdecomp:start func_L36_0034E8C0 */
__asm__(".extern D_L36_001DD3C4, 4");
__asm__(".extern D_L36_001DD360, 4");
__asm__(".extern D_L36_001DD35C, 4");
__asm__(".extern D_L36_001DD3C0, 4");
__asm__(".extern D_L36_001DD3BC, 4");
__asm__(".extern D_L36_001DD3C8, 4");
__asm__(".extern D_L36_001DD364, 4");
__asm__(".extern D_L36_001DD358, 4");
__asm__(".extern D_L36_001DD3DC, 4");
__asm__(".extern D_L36_001DD424, 4");
__asm__(".extern D_L36_001DD41C, 4");
__asm__(".extern D_L36_001DD434, 4");
__asm__(".extern D_L36_001DD42C, 4");
__asm__(".extern D_L36_001DD438, 4");
__asm__(".extern D_L36_001DD430, 4");
__asm__(".extern D_L36_001DD428, 4");
__asm__(".extern D_L36_001DD37C, 4");
__asm__(".extern D_L36_001DD380, 4");
__asm__(".extern D_L36_001DD3E0, 4");
__asm__(".extern D_L36_001DD3E4, 4");
__asm__(".extern D_L36_001DD3E8, 4");
__asm__(".extern D_L36_001DD3EC, 4");
__asm__(".extern D_L36_001DD3F0, 4");
__asm__(".extern D_L36_001DD3F4, 4");
__asm__(".extern D_L36_001DD3F8, 4");
__asm__(".extern D_L36_001DD3FC, 4");
__asm__(".extern D_L36_001DD400, 4");
__asm__(".extern D_L36_001DD404, 4");
__asm__(".extern D_L36_001DD408, 4");
__asm__(".extern D_L36_001DD3D8, 4");
extern s32 vidcomic_l36_boss_arrival_circle_frames;
extern s32 vidcomic_l36_boss_hover_anim_blend_ticks;
extern s32 vidcomic_l36_boss_hover_wave_period_frames;
extern f32 vidcomic_l36_boss_arrival_circle_radius;
extern f32 vidcomic_l36_boss_arrival_circle_center;
extern s32 vidcomic_l36_boss_arrival_pause_frames;
extern f32 vidcomic_l36_boss_enter_body_distance;
extern f32 vidcomic_l36_boss_approach_accel;
extern f32 vidcomic_l36_boss_collision_radius;
extern f32 vidcomic_l36_boss_enter_max_speed;
extern f32 vidcomic_l36_boss_hover_move_damping;
extern s32 vidcomic_l36_boss_held_piece_bob_period_frames;
extern f32 vidcomic_l36_boss_held_piece_height;
extern f32 vidcomic_l36_boss_held_piece_bob_amplitude;
extern f32 vidcomic_l36_boss_held_piece_throw_distance;
extern s32 vidcomic_l36_boss_piece_hold_frames;
extern f32 vidcomic_l36_boss_arena_margin_x;
extern f32 vidcomic_l36_boss_arena_margin_z;
extern s32 vidcomic_l36_boss_hover_idle_frames;
extern s32 vidcomic_l36_boss_piece_attack_recover_frames;
extern s32 vidcomic_l36_boss_piece_grab_count;
extern s32 vidcomic_l36_boss_piece_grab_interval_frames;
extern s32 vidcomic_l36_boss_hover_summon_recover_frames;
extern s32 vidcomic_l36_boss_hover_summon_count;
extern s32 vidcomic_l36_boss_hover_summon_interval_frames;
extern s32 D_L36_001DD3FC;
extern s32 vidcomic_l36_boss_command_recover_frames;
extern s32 D_L36_001DD404;
extern s32 D_L36_001DD408;
extern s32 vidcomic_l36_boss_body_rounds;
extern f32 vidcomic_l36_boss_body_bar_health_1;
extern f32 vidcomic_l36_boss_body_bar_max_health_1;
extern f32 vidcomic_l36_boss_body_bar_health_2;
extern f32 vidcomic_l36_boss_body_bar_max_health_2;
extern f32 vidcomic_l36_boss_bar_health;
extern f32 vidcomic_l36_boss_bar_max_health;
extern s32 D_L36_001DEEAC;
extern u8 *moby_list_head;
extern u8 *moby_array;
extern u8 *cuboid_table;
extern s32 frame_counter;
extern struct VidcomicL36BossPieceGrabSkips vidcomic_l36_boss_piece_grab_skips;
typedef struct R_0034E8C0 {
    u8 pad_00[0x40];
    VidcomicL36BossUpdateView unk_40[1];
} R_0034E8C0;
extern u8 vidcomic_level_request[];
extern struct Hero hero;
extern vu0_v4 hero_position;
extern f32 hero_position_y[];
extern s32 moby_state_entered(u8 *);
extern void moby_set_triggered(void *, s32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_sounds_stop(u8 *a0, s32 a1);
extern void vidcomic_l36_boss_init(struct Moby *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 lerp(f32, f32, f32);
extern s32 timer_tick(void *);
extern void moby_point_position(void *, s32, void *);
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_move_with_gravity(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern void approach_eased(void *, void *, f32, f32, f32, f32);
extern void vidcomic_body_piece_update_points(u8 *);
extern void vidcomic_body_piece_throw(u8 *, void *);
extern u8 *vidcomic_body_grab_piece(u8 *, s32);
extern s32 vidcomic_enemy_spawn(void *, s32);
extern void vidcomic_boss_pick_attack(struct Moby *);
extern void vidcomic_boss_pick_spot(struct Moby *, s32);
extern void vidcomic_boss_steer(struct Moby *);
extern void vidcomic_boss_damage_update(struct Moby *);
extern s32 point_in_cuboid(void *, s32, s32);


/* Update of the vid-comic boss. It waits for the hero, flies into its robot body and lets it
   fight; each time the body is destroyed, either a second moby takes a turn before the boss
   climbs back in or, after enough rounds, the boss hovers over the arena choosing its own
   attacks until it dies. */
void vidcomic_l36_boss_update(struct Moby *moby) {
    VidcomicL36BossVars *pvars;
    struct Moby *other;
    struct Hero *ratchet;
    f32 phase;
    f32 distance;
    s32 i;
    s32 k;
    vu0_v4 accel;

    pvars = moby->pvar;
    switch (moby->state) {
    case 0x42:
        if (moby_state_entered((u8 *)moby)) {
            moby_play_sound(3, 0, moby);
            vidcomic_level_request[0] = 1;
            for (other = (struct Moby *)moby_list_head; other != 0; other = other->next) {
                if (other->oclass == 0x1644 && (((VidcomicL36BossUpdateVars *)other->pvar)->unk_A0 & 2)) {
                    moby_set_state(other, 0x42, -1);
                }
            }
            explosion_spawn(&moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                              1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop((u8 *)moby, 1);
        }
        break;
    case 0:
        vidcomic_l36_boss_init(moby);
        moby_set_state(moby, 5, -1);
        break;
    case 1:
        if (moby_state_entered((u8 *)moby)) {
            pvars->unk_D0 = vidcomic_l36_boss_arrival_circle_frames;
            moby->class_byte = 0;
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
            }
            moby->in_view = 1;
            moby->mode_flags &= ~1;
        }
        if (moby->class_byte == 0) {
            moby->opacity = (1.0f - (f32)pvars->unk_D0 / (f32)vidcomic_l36_boss_arrival_circle_frames) * 128.0f;
            phase = angle_wrap_front((f32)(pvars->unk_D0 % vidcomic_l36_boss_hover_wave_period_frames) * 6.2831855f / (f32)vidcomic_l36_boss_hover_wave_period_frames);
            pvars->unk_B0.x = lerp(pvars->unk_114, pvars->unk_118,
                                               vidcomic_l36_boss_arrival_circle_center + vidcomic_l36_boss_arrival_circle_radius * fast_cos(phase));
            ratchet = &hero;
            pvars->unk_B0.y = ratchet->pos.y;
            pvars->unk_B0.z = lerp(pvars->unk_11C, pvars->unk_120,
                                               vidcomic_l36_boss_arrival_circle_center + vidcomic_l36_boss_arrival_circle_radius * fast_sin(phase));
            if (timer_tick(&pvars->unk_D0)) {
                pvars->unk_B0.x = lerp(pvars->unk_114, pvars->unk_118, 0.5f);
                pvars->unk_B0.y = ratchet->pos.y;
                pvars->unk_B0.z = lerp(pvars->unk_11C, pvars->unk_120, 0.5f);
                pvars->unk_D0 = vidcomic_l36_boss_arrival_pause_frames;
                moby->class_byte = 1;
            }
        } else if (moby->class_byte == 1) {
            if (timer_tick(&pvars->unk_D0)) {
                if (moby->cur_seq != 3) {
                    moby_anim_blend(moby, 3, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                }
                moby_point_position(pvars->moby, 2, &pvars->unk_B0);
                pvars->unk_B0.y = hero_position_y[0];
                moby->class_byte = 2;
            }
        } else {
            {
            vu0_v4 v;

            v.x = lerp(pvars->unk_114, pvars->unk_118, 0.5f);
            v.y = hero_position_y[0];
            v.z = lerp(pvars->unk_11C, pvars->unk_120, 0.5f);
            distance = vec_distance(&moby->position, &pvars->unk_B0);
            moby->opacity = distance * 128.0f / vec_distance(&v, &pvars->unk_B0);
            }
            if (vec_distance(&moby->position, &pvars->unk_B0) < vidcomic_l36_boss_enter_body_distance) {
                f32 h;
                f32 t;

                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
                moby_sounds_stop((u8 *)moby, 1);
                h = pvars->unk_34;
                t = (((VidcomicL36BossBodyVars *)((VidcomicL36BossVarsMoby *)pvars->moby)->unk_68))->unk_04;
                vidcomic_l36_boss_bar_max_health = h;
                vidcomic_l36_boss_bar_health = h;
                vidcomic_l36_boss_body_bar_max_health_1 = t;
                vidcomic_l36_boss_body_bar_health_1 = t;
                vidcomic_l36_boss_body_bar_max_health_2 = t;
                vidcomic_l36_boss_body_bar_health_2 = t;
                moby_set_state(moby, 3, -1);
            }
        }
        vec_sub_ba(&accel, &pvars->unk_B0, &moby->position);
        vec_set_length(&accel, &accel, vidcomic_l36_boss_approach_accel);
        vec_add_ab(&pvars->velocity, &pvars->velocity, &accel);
        vidcomic_move_with_gravity(moby, &moby->position, &pvars->velocity, 0.0f,
                          vidcomic_l36_boss_collision_radius * moby->scale / ((struct VidcomicL36BossRecord3 *)moby->pclass)->unk_24,
                          vidcomic_l36_boss_enter_max_speed, vidcomic_l36_boss_enter_max_speed, vidcomic_l36_boss_enter_max_speed, vidcomic_l36_boss_hover_move_damping, 0.0f, 0);
        break;
    case 2:
        if (moby_state_entered((u8 *)moby)) {
            moby->mode_flags &= ~0x41;
            moby->mode_flags |= ((struct VidcomicL36BossRecord3 *)moby->pclass)->unk_44 & 0x1000;
            moby->collision = ((struct VidcomicL36BossRecord3 *)moby->pclass)->collision;
            ((struct VidcomicL36BossRecord6 *)pvars->moby2)->unk_34 &= ~0x41;
            ((struct VidcomicL36BossRecord6 *)pvars->moby2)->unk_34 |= ((struct VidcomicL36BossRecord3 *)((struct VidcomicL36BossRecord6 *)pvars->moby2)->unk_24)->unk_44 & 0x1000;
            ((struct VidcomicL36BossRecord6 *)pvars->moby2)->collision = ((struct VidcomicL36BossRecord3 *)((struct VidcomicL36BossRecord6 *)pvars->moby2)->unk_24)->collision;
            qzero(&pvars->velocity);
            moby->opacity = 0x80;
            pvars->unk_D4 = 1;
            pvars->state2 = -1;
            pvars->state = 3;
        }
        if (pvars->state == 2) {
            for (i = 0; i < 4; i++) {
                struct VidcomicL36BossRecord4 *e = (struct VidcomicL36BossRecord4 *)pvars->unk_134[i];

                if (e != 0 && (*(VidcomicL36BossUpdateVidcomicBodyPieceVars **)&e->unk_68)->unk_5C == 1) {
                    vu0_v4 v;
                    vu0_v4 w2;

                    v = e->unk_10;
                    v.z = ((struct VidcomicL36BossRecord2 *)pvars->unk_110)->unk_38 + vidcomic_l36_boss_held_piece_height;
                    v.z = v.z + vidcomic_l36_boss_held_piece_bob_amplitude * fast_cos((f32)(frame_counter % vidcomic_l36_boss_held_piece_bob_period_frames) * 6.2831855f /
                                                               (f32)vidcomic_l36_boss_held_piece_bob_period_frames);
                    approach_eased(pvars->unk_134[i] + 0x18, &pvars->unk_144[i], v.z, 0.006f, 0.006f,
                                  0.10000001f);
                    if (vec_distance(&v, pvars->unk_134[i] + 0x10) < vidcomic_l36_boss_held_piece_throw_distance &&
                        timer_tick(&pvars->unk_154[i])) {
                        vidcomic_body_piece_update_points(pvars->unk_134[i]);
                        vec_sub_ab(&w2, &hero_position, &(*(VidcomicL36BossUpdateVidcomicBodyPieceVars **)&((struct Moby *)pvars->unk_134[i])->pvar)->unk_00);
                        vec_set_length(&w2, &w2, 0.20000002f);
                        vidcomic_body_piece_throw(pvars->unk_134[i], &w2);
                        pvars->unk_134[i] = 0;
                    }
                }
            }
        } else {
            for (k = 0; k < 4; k++) {
                if (pvars->unk_134[k] != 0) {
                    (*(VidcomicL36BossUpdateVidcomicBodyPieceVars **)&((struct Moby *)pvars->unk_134[k])->pvar)->unk_5C = 0;
                }
                pvars->unk_134[k] = 0;
                pvars->unk_144[k] = 0;
                pvars->unk_154[k] = vidcomic_l36_boss_piece_hold_frames;
            }
        }
        /* Attack: 0 idle, 1 summon enemies, 2 throw body pieces, 3 command the second moby, 4
           recoil from a hit. */
        switch (pvars->state) {
        case 0:
            if (pvars->unk_D4) {
                pvars->unk_D4 = 0;
                if (((u8 *)moby)[0x43] != 1) {
                    moby_anim_blend(moby, 1, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                }
                pvars->unk_D0 = vidcomic_l36_boss_hover_idle_frames;
            }
            pvars->unk_B0 = hero_position;
            if (timer_tick(&pvars->unk_D0)) {
                vidcomic_boss_pick_attack(moby);
            }
            break;
        case 3:
            if (pvars->unk_D4) {
                pvars->unk_D4 = 0;
                pvars->counter = 0;
                if (((u8 *)moby)[0x43] != 2) {
                    moby_anim_blend(moby, 2, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                }
                vidcomic_boss_pick_spot(moby, 5);
                moby_set_triggered(pvars->moby2, 1);
                (((VidcomicL36BossPartnerVars *)((VidcomicL36BossVarsMoby2 *)pvars->moby2)->unk_68))->unk_78 = D_L36_001DD404;
                pvars->unk_D0 = 5;
            }
            if (pvars->counter) {
                if (timer_tick(&pvars->unk_D0)) {
                    vidcomic_boss_pick_attack(moby);
                }
            } else if (timer_tick(&pvars->unk_D0) && (pvars->moby2)[0x20] == 0x42) {
                pvars->counter = pvars->counter + 1;
                pvars->unk_D0 = vidcomic_l36_boss_command_recover_frames;
                if (((u8 *)moby)[0x43] != 1) {
                    moby_anim_blend(moby, 1, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                }
            }
            break;
        case 1:
            if (pvars->unk_D4) {
                pvars->unk_D4 = 0;
                pvars->counter = 0;
                if (((u8 *)moby)[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                }
                vidcomic_boss_pick_spot(moby, 7);
                pvars->unk_D0 = vidcomic_l36_boss_hover_summon_interval_frames;
            }
            if (timer_tick(&pvars->unk_D0)) {
                if (pvars->counter < vidcomic_l36_boss_hover_summon_count) {
                    vidcomic_enemy_spawn(cuboid_table +
                                          ((((VidcomicL36BossBodyVars *)((VidcomicL36BossVarsMoby *)pvars->moby)->unk_68))->unk_84[pvars->counter % 2]
                                           << 7) +
                                          0x30,
                                      -1);
                    if (++pvars->counter == vidcomic_l36_boss_hover_summon_count) {
                        if (((u8 *)moby)[0x43] != 1) {
                            moby_anim_blend(moby, 1, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                        }
                        pvars->unk_D0 = vidcomic_l36_boss_hover_summon_recover_frames;
                    } else {
                        pvars->unk_D0 = vidcomic_l36_boss_hover_summon_interval_frames;
                    }
                } else {
                    vidcomic_boss_pick_attack(moby);
                }
            }
            break;
        case 2:
            if (pvars->unk_D4) {
                pvars->unk_D4 = 0;
                pvars->unk_D0 = vidcomic_l36_boss_piece_grab_interval_frames;
                pvars->counter = 0;
                if (((u8 *)moby)[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                }
                vidcomic_boss_pick_spot(moby, 7);
            }
            if (timer_tick(&pvars->unk_D0) && pvars->counter < vidcomic_l36_boss_piece_grab_count) {
                if (pvars->unk_134[pvars->counter] == 0) {
                    struct VidcomicL36BossPieceGrabSkips tbl = vidcomic_l36_boss_piece_grab_skips;

                    pvars->unk_134[pvars->counter] =
                        vidcomic_body_grab_piece(pvars->moby, tbl.unk_00[pvars->counter]);
                }
                if (++pvars->counter == vidcomic_l36_boss_piece_grab_count) {
                    if (((u8 *)moby)[0x43] != 1) {
                        moby_anim_blend(moby, 1, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                    }
                    pvars->unk_D0 = vidcomic_l36_boss_piece_attack_recover_frames;
                } else {
                    pvars->unk_D0 = vidcomic_l36_boss_piece_grab_interval_frames;
                }
            }
            if (pvars->unk_D0 == 0 && pvars->unk_134[0] == 0 && pvars->unk_134[1] == 0 &&
                pvars->unk_134[2] == 0 && pvars->unk_134[3] == 0) {
                vidcomic_boss_pick_attack(moby);
            }
            break;
        case 4:
            if (pvars->unk_D4) {
                pvars->unk_D4 = 0;
                moby_play_sound(4, 0, moby);
                if (((u8 *)moby)[0x43] != 4) {
                    moby_anim_blend(moby, 4, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                }
                if (pvars->state2 == 3) {
                    (((VidcomicL36BossPartnerVars *)((VidcomicL36BossVarsMoby2 *)pvars->moby2)->unk_68))->unk_78 = 0;
                }
                vidcomic_boss_pick_spot(moby, 7);
            }
            if (((u8 *)moby)[0x60] & 2) {
                if (pvars->state2 == 0 || pvars->state2 == 2) {
                    pvars->state = pvars->state2;
                    vidcomic_boss_pick_attack(moby);
                } else {
                    if (((u8 *)moby)[0x43] != 3) {
                        moby_anim_blend(moby, 3, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                    }
                    pvars->state = pvars->state2;
                    pvars->state2 = 4;
                }
            }
            break;
        }
        if (lerp(pvars->unk_114, pvars->unk_118, 1.0f - vidcomic_l36_boss_arena_margin_x) < pvars->unk_B0.x) {
            pvars->unk_B0.x = lerp(pvars->unk_114, pvars->unk_118, 1.0f - vidcomic_l36_boss_arena_margin_x);
        } else if (pvars->unk_B0.x < lerp(pvars->unk_114, pvars->unk_118, vidcomic_l36_boss_arena_margin_x)) {
            pvars->unk_B0.x = lerp(pvars->unk_114, pvars->unk_118, vidcomic_l36_boss_arena_margin_x);
        }
        if (lerp(pvars->unk_11C, pvars->unk_120, 1.0f - vidcomic_l36_boss_arena_margin_z) < pvars->unk_B0.z) {
            pvars->unk_B0.z = lerp(pvars->unk_11C, pvars->unk_120, 1.0f - vidcomic_l36_boss_arena_margin_z);
        } else if (pvars->unk_B0.z < lerp(pvars->unk_11C, pvars->unk_120, vidcomic_l36_boss_arena_margin_z)) {
            pvars->unk_B0.z = lerp(pvars->unk_11C, pvars->unk_120, vidcomic_l36_boss_arena_margin_z);
        }
        vidcomic_boss_steer(moby);
        break;
    /* The body moby is fighting; mirrors its health into the on-screen bar. */
    case 3:
        if (moby_state_entered((u8 *)moby)) {
            VidcomicL36BossBodyVars *m = ((struct VidcomicL36BossRecord5 *)pvars->moby)->unk_68;

            m->unk_00 = m->unk_04;
            moby_set_triggered(pvars->moby, 1);
        } else if ((pvars->moby)[0x20] == 0x42) {
            pvars->unk_EC = pvars->unk_EC + 1;
            moby_point_position(pvars->moby, 0, pvars->moby2 + 0x10);
            ((struct VidcomicL36BossRecord6 *)pvars->moby2)->unk_14 = hero_position_y[0];
            moby_point_position(pvars->moby, 4, (u8 *)moby + 0x10);
            if (pvars->unk_EC >= vidcomic_l36_boss_body_rounds) {
                moby_set_state(moby, 2, -1);
            } else {
                moby_set_state(moby, 4, -1);
            }
        }
        if ((pvars->moby)[0x20] != 0x42) {
            if (pvars->unk_EC == 0) {
                vidcomic_l36_boss_body_bar_health_1 = (((VidcomicL36BossBodyVars *)((VidcomicL36BossVarsMoby *)pvars->moby)->unk_68))->unk_00 < 0.0f ? 0.0f : (((VidcomicL36BossBodyVars *)((VidcomicL36BossVarsMoby *)pvars->moby)->unk_68))->unk_00;
            } else {
                vidcomic_l36_boss_body_bar_health_2 = (((VidcomicL36BossBodyVars *)((VidcomicL36BossVarsMoby *)pvars->moby)->unk_68))->unk_00 < 0.0f ? 0.0f : (((VidcomicL36BossBodyVars *)((VidcomicL36BossVarsMoby *)pvars->moby)->unk_68))->unk_00;
            }
        } else if (pvars->unk_EC == 1) {
            vidcomic_l36_boss_body_bar_health_1 = 0.0f;
        } else {
            vidcomic_l36_boss_body_bar_health_2 = 0.0f;
        }
        if ((pvars->moby)[0x20] == 5) {
            VidcomicL36BossPartnerVars *q = ((struct VidcomicL36BossRecord6 *)pvars->moby2)->partner_pvars;

            (pvars->moby2)[0x20] = 5;
            q->unk_7C = 1;
            q->unk_60 = ((struct VidcomicL36BossRecord5 *)pvars->moby)->unk_10;
        }
        if ((pvars->moby)[0x20] == 6) {
            ((struct VidcomicL36BossRecord6 *)pvars->moby2)->unk_34 |= 0x41;
            ((struct VidcomicL36BossRecord6 *)pvars->moby2)->unk_34 &= ~0x1000;
            ((struct VidcomicL36BossRecord6 *)pvars->moby2)->collision = 0;
            moby_sounds_stop(pvars->moby2, 1);
        }
        break;
    case 4:
        if (moby_state_entered((u8 *)moby)) {
            ((struct VidcomicL36BossRecord6 *)pvars->moby2)->unk_34 &= ~0x41;
            ((struct VidcomicL36BossRecord6 *)pvars->moby2)->unk_34 |= ((struct VidcomicL36BossRecord3 *)((struct VidcomicL36BossRecord6 *)pvars->moby2)->unk_24)->unk_44 & 0x1000;
            ((struct VidcomicL36BossRecord6 *)pvars->moby2)->collision = ((struct VidcomicL36BossRecord3 *)((struct VidcomicL36BossRecord6 *)pvars->moby2)->unk_24)->collision;
            moby_set_triggered(pvars->moby2, 1);
            (((VidcomicL36BossPartnerVars *)((VidcomicL36BossVarsMoby2 *)pvars->moby2)->unk_68))->unk_78 = D_L36_001DD3FC;
        } else if ((pvars->moby2)[0x20] == 0x42) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 5:
        if (moby_state_entered((u8 *)moby)) {
            ((u8 *)moby)[0x31] = 0;
            moby->mode_flags |= 1;
        }
        if (point_in_cuboid(&hero_position, pvars->cuboid_index, 0)) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        if (moby_state_entered((u8 *)moby)) {
            (*(R_0034E8C0 **)&((struct Moby *)pvars->unk_100)->pvar)->unk_40[pvars->unk_108].unk_0C = 1.0f;
            (*(R_0034E8C0 **)&((struct Moby *)pvars->unk_100)->pvar)->unk_40[pvars->unk_104].unk_0C = 0.0f;
            D_L36_001DEEAC = 0;
            moby_set_triggered(moby_array + pvars->unk_F8 * 0x100, 1);
            pvars->unk_D0 = D_L36_001DD408;
        }
        if (timer_tick(&pvars->unk_D0)) {
            ((u8 *)moby)[0x23] = 0x80;
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    vidcomic_boss_damage_update(moby);
}
/* localdecomp:end func_L36_0034E8C0 */

/* localdecomp:start func_L36_0034F950 */
__asm__(".extern D_L36_001DD3A8, 8");
extern f32 rand_range(f32, f32);
extern f32 vidcomic_l36_boss_attack_weights[2];

/*
 * Picks the boss's next attack at random by the weights in `vidcomic_l36_boss_attack_weights`,
 * never repeating the previous one, and marks it as new. Ps2EeAs only uses $gp for this if it
 * knows the size before the use.
 */
void vidcomic_boss_pick_attack(struct Moby *moby) {
    T_0034F950 *pvars;
    s32 i;
    s32 last_attack;
    f32 roll;
    f32 total_weight;

    i = 0;
    pvars = moby->pvar;
    pvars->unk_D4 = 1;
    last_attack = pvars->last_attack;
    pvars->last_attack2 = last_attack;
    total_weight = 1.0f;
    if (last_attack != 4) {
        total_weight = total_weight - vidcomic_l36_boss_attack_weights[last_attack];
    }
    roll = rand_range(0.0f, total_weight);
    if (0.0f <= roll) {
        do {
            if (i != pvars->last_attack2) {
                roll = roll - vidcomic_l36_boss_attack_weights[i];
            }
            i++;
        } while (0.0f <= roll);
    }
    pvars->last_attack = i - 1;
}
/* localdecomp:end func_L36_0034F950 */

/* localdecomp:start func_L36_0034FA10 */
__asm__(".extern D_L36_001DD388, 8");
__asm__(".extern D_L36_001DD398, 8");
extern f32 vidcomic_l36_boss_hover_spot_x[2];
extern f32 vidcomic_l36_boss_hover_spot_z[2];
/* Picks one of three hover spots in the arena at random and makes it the boss's target. The mask
   says whether spot 1 (bit 1) and spot 2 (bit 2) are allowed; spot 0 always is. */
void vidcomic_boss_pick_spot(struct Moby *moby, s32 allowed_mask) {
    struct VidcomicBossDamageVars *pvars = moby->pvar;
    s32 spot = 0;
    f32 best_roll;
    f32 roll;
    best_roll = rand_range(0.0f, 1.0f);
    roll = rand_range(0.0f, 1.0f);
    if (best_roll < roll) {
        if (allowed_mask & 2) {
            best_roll = roll;
            spot = 1;
        }
    }
    roll = rand_range(0.0f, 1.0f);
    if (best_roll < roll) {
        if (allowed_mask & 4) {
            best_roll = roll;
            spot = 2;
        }
    }
    pvars->unk_B0 = lerp(pvars->unk_114, pvars->unk_118, vidcomic_l36_boss_hover_spot_x[spot]);
    pvars->unk_B4 = hero_position_y[0];
    pvars->unk_B8 = lerp(pvars->unk_11C, pvars->unk_120, vidcomic_l36_boss_hover_spot_z[spot]);
}
/* localdecomp:end func_L36_0034FA10 */

/* localdecomp:start func_L36_0034FB20 */
__asm__(".extern D_L36_001DD35C, 4");
__asm__(".extern D_L36_001DD350, 4");
__asm__(".extern D_L36_001DD354, 4");
__asm__(".extern D_L36_001DD378, 4");
__asm__(".extern D_L36_001DD420, 4");
__asm__(".extern D_L36_001DD374, 4");
__asm__(".extern D_L36_001DD3D0, 4");
__asm__(".extern D_L36_001DD3DC, 4");
__asm__(".extern D_L36_001DD3B8, 4");
__asm__(".extern D_L36_001DD41C, 4");
extern f32 vidcomic_l36_boss_hover_speed_high;
extern f32 vidcomic_l36_boss_hover_speed_low;
extern s32 vidcomic_l36_boss_hover_bob_period_frames;
extern f32 vidcomic_l36_boss_hover_max_speed;
extern f32 vidcomic_l36_boss_hover_bob_amplitude;
extern f32 vidcomic_l36_boss_hover_turn_rate;
extern f32 vidcomic_l36_boss_hover_gravity;
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xB0];
    /* 0xB0 */ vu0_v4 target;
} VidcomicL36BossUpdatePvars;


/* Steers the hovering boss toward its target, which bobs up and down: turns its velocity within
   a limit and a wavering top speed, braking as it gets close, then moves it. */
void vidcomic_boss_steer(struct Moby *moby) {
    u8 *pvars;
    f32 speed;
    f32 forward_step;
    f32 r;
    f32 m;
    f32 q;
    f32 turn_step;
    f32 h;
    f32 spd;
    vu0_v4 along;
    vu0_v4 across;
    vu0_v4 b;
    vu0_v4 a;
    vu0_v4 to_target;
    vu0_v4 target;

    pvars = moby->pvar;
    speed = (f32)(frame_counter % vidcomic_l36_boss_hover_wave_period_frames) / (f32)vidcomic_l36_boss_hover_wave_period_frames;
    speed = lerp(vidcomic_l36_boss_hover_speed_low, vidcomic_l36_boss_hover_speed_high, fast_cos(angle_wrap_front(speed * 6.2831855f)) * 0.5f + 0.5f);
    spd = vidcomic_l36_boss_hover_max_speed;
    target = ((VidcomicL36BossUpdatePvars *)pvars)->target;
    target.z = target.z + vidcomic_l36_boss_hover_bob_amplitude * fast_sin(angle_wrap_front((f32)(frame_counter % vidcomic_l36_boss_hover_bob_period_frames) * 6.2831855f / (f32)vidcomic_l36_boss_hover_bob_period_frames));
    vec_sub_ba(&to_target, &target, &moby->position);
    vec_scale(&along, &to_target, vec3_dot(&to_target, pvars + 0xC0) / vec3_dot(&to_target, &to_target));
    vec_sub_ab(&across, pvars + 0xC0, &along);
    if (0.0f < vec_length(&along)) {
        r = vec_length(&to_target) / vec_length(&along);
    } else {
        r = 10000.0f;
    }
    turn_step = (vidcomic_l36_boss_hover_turn_rate * speed < vec_length(&across) * 2.0f / r) ? vidcomic_l36_boss_hover_turn_rate * speed : vec_length(&across) * 2.0f / r;
    forward_step = sqrt_asm(speed * speed - turn_step * turn_step);
    h = vec_length(&along);
    q = vec_length(&along) / forward_step;
    h = h * 0.5f;
    m = q * h + h;
    vec_set_length(&a, &across, turn_step);
    vec_scale(&a, &a, -1.0f);
    vec_set_length(&b, &to_target, forward_step);
    if (vec_length(&to_target) < m && 0.0f < vec3_dot(&along, &to_target)) {
        vec_scale(&b, &b, -1.0f);
    }
    vec_add_ba(pvars + 0xC0, pvars + 0xC0, &a);
    vec_add_ab(pvars + 0xC0, pvars + 0xC0, &b);
    vidcomic_move_with_gravity(moby, &moby->position, pvars + 0xC0, vidcomic_l36_boss_hover_gravity, vidcomic_l36_boss_collision_radius * moby->scale / moby->pclass->scale, spd, spd, spd, vidcomic_l36_boss_hover_move_damping, 0.0f, 0);
}
/* localdecomp:end func_L36_0034FB20 */

/* localdecomp:start func_L36_0034FE78 */
__asm__(".extern D_L36_001DD3CC, 4");
__asm__(".extern D_L36_001DD368, 4");
__asm__(".extern D_L36_001DD420, 4");
__asm__(".extern D_L36_001DD418, 4");
__asm__(".extern D_L36_001DD40C, 4");
__asm__(".extern D_L36_001DD410, 4");
__asm__(".extern D_L36_001DD414, 4");
__asm__(".extern D_L36_001DD3D4, 4");
__asm__(".extern D_L36_001DD3DC, 4");
extern s32 vidcomic_l36_boss_hover_hit_cooldown_frames;
extern f32 vidcomic_l36_boss_hover_hit_push;
extern f32 vidcomic_l36_boss_tilt_pitch_max;
extern f32 vidcomic_l36_boss_tilt_pitch_min;
extern f32 vidcomic_l36_boss_tilt_yaw_min;
extern f32 vidcomic_l36_boss_tilt_yaw_max;
extern f32 vidcomic_l36_boss_tilt_rate;
extern void moby_colour_pulse_update(void *, void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void vidcomic_ball_damage(struct Moby *, void *, s32, s32, s32, s32, f32, f32);
/* Handles hits on the boss (health, knockback, recoil), tilts it toward where it is heading or
   toward the hero, hurts the hero on contact while it hovers and updates its health bar value. */
void vidcomic_boss_damage_update(struct Moby *moby) {
    struct VidcomicBossDamageVars *pvars;
    struct Moby *hit;
    struct Hero *ratchet;
    vu0_v4 push_dir;
    vu0_v4 w;
    f32 pitch;
    f32 yaw;
    f32 x;
    f32 damage;
    s16 attacker_class;

    pvars = moby->pvar;
    timer_tick(&pvars->unk_E8);
    moby_colour_pulse_update(moby, pvars->unk_70);
    hit = (struct Moby *)damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby->hit = 0xFF;
        damage = hit->scale;
        if (0.0f < damage) {
            attacker_class = ((struct Moby *)*(u8 **)&hit->state)->oclass;
            if (attacker_class != 0x167E && attacker_class != 0x1903 && attacker_class != 0x1644 && moby->state == 2 && pvars->unk_E8 <= 0) {
                f32 push = vidcomic_l36_boss_hover_hit_push;
                pvars->unk_E8 = vidcomic_l36_boss_hover_hit_cooldown_frames;
                pvars->vidcomic_boss_bar_health = pvars->vidcomic_boss_bar_health - damage;
                push_dir = hit->position;
                vec_set_length(&push_dir, &push_dir, push);
                vec_add_ab(&pvars->unk_C0, &pvars->unk_C0, &push_dir);
                if (pvars->unk_D8 != 4) {
                    pvars->unk_DC = pvars->unk_D8;
                    pvars->unk_D4 = 1;
                    pvars->unk_D8 = 4;
                }
                pvars->unk_34[67] = 0xFF;
                moby_hit_flash_start_front(moby, pvars->unk_70);
                if (pvars->vidcomic_boss_bar_health <= 0.0f) {
                    moby_set_state(moby, 0x42, -1);
                }
            }
        }
    }
    ratchet = &hero;
    moby->position.y = ratchet->pos.y;
    if (moby->cur_seq == 1) {
        x = pvars->unk_C8 * 0.5f / vidcomic_l36_boss_hover_max_speed + 0.5f;
        if (1.0f < x) {
            x = 1.0f;
        } else if (x < 0.0f) {
            x = 0.0f;
        }
        pitch = lerp(vidcomic_l36_boss_tilt_pitch_max, vidcomic_l36_boss_tilt_pitch_min, x);
        x = pvars->unk_C0 * 0.5f / vidcomic_l36_boss_hover_max_speed + 0.5f;
        if (1.0f < x) {
            x = 1.0f;
        } else if (x < 0.0f) {
            x = 0.0f;
        }
        yaw = lerp(vidcomic_l36_boss_tilt_yaw_min, vidcomic_l36_boss_tilt_yaw_max, x);
    } else {
        vec_sub_ab(&w, &ratchet->pos, &moby->position);
        vec_set_length(&w, &w, 1.0f);
        pitch = lerp(vidcomic_l36_boss_tilt_pitch_max, vidcomic_l36_boss_tilt_pitch_min, w.z * 0.5f + 0.5f);
        yaw = lerp(vidcomic_l36_boss_tilt_yaw_min, vidcomic_l36_boss_tilt_yaw_max, w.x * 0.5f + 0.5f);
    }
    if (((vidcomic_l36_boss_tilt_pitch_max < moby->rotation.y + vidcomic_l36_boss_tilt_rate) ? vidcomic_l36_boss_tilt_pitch_max : moby->rotation.y + vidcomic_l36_boss_tilt_rate) < pitch) {
        pitch = (vidcomic_l36_boss_tilt_pitch_max < moby->rotation.y + vidcomic_l36_boss_tilt_rate) ? vidcomic_l36_boss_tilt_pitch_max : moby->rotation.y + vidcomic_l36_boss_tilt_rate;
    } else if (pitch < ((moby->rotation.y - vidcomic_l36_boss_tilt_rate < vidcomic_l36_boss_tilt_pitch_min) ? vidcomic_l36_boss_tilt_pitch_min : moby->rotation.y - vidcomic_l36_boss_tilt_rate)) {
        pitch = (moby->rotation.y - vidcomic_l36_boss_tilt_rate < vidcomic_l36_boss_tilt_pitch_min) ? vidcomic_l36_boss_tilt_pitch_min : moby->rotation.y - vidcomic_l36_boss_tilt_rate;
    }
    if (((vidcomic_l36_boss_tilt_yaw_max < moby->rotation.z + vidcomic_l36_boss_tilt_rate) ? vidcomic_l36_boss_tilt_yaw_max : moby->rotation.z + vidcomic_l36_boss_tilt_rate) < yaw) {
        yaw = (vidcomic_l36_boss_tilt_yaw_max < moby->rotation.z + vidcomic_l36_boss_tilt_rate) ? vidcomic_l36_boss_tilt_yaw_max : moby->rotation.z + vidcomic_l36_boss_tilt_rate;
    } else if (yaw < ((moby->rotation.z - vidcomic_l36_boss_tilt_rate < vidcomic_l36_boss_tilt_yaw_min) ? vidcomic_l36_boss_tilt_yaw_min : moby->rotation.z - vidcomic_l36_boss_tilt_rate)) {
        yaw = (moby->rotation.z - vidcomic_l36_boss_tilt_rate < vidcomic_l36_boss_tilt_yaw_min) ? vidcomic_l36_boss_tilt_yaw_min : moby->rotation.z - vidcomic_l36_boss_tilt_rate;
    }
    moby->rotation.y = pitch;
    moby->rotation.z = yaw;
    if (moby->state == 2 && pvars->unk_D8 != 4) {
        vec_sub_ba(&push_dir, &hero_position, &moby->position);
        vec_set_length(&push_dir, &push_dir, 1.0f);
        vidcomic_ball_damage(moby, &push_dir, 1, -1, 0, 0, (f32)pvars->unk_34[16],
                          vidcomic_l36_boss_collision_radius * moby->scale / moby->pclass->scale);
    }
    vidcomic_l36_boss_bar_health = pvars->vidcomic_boss_bar_health;
}
/* localdecomp:end func_L36_0034FE78 */

/* localdecomp:start func_L36_00350330 */
__asm__(".extern D_L36_001DFC00, 16");
__asm__(".extern D_L36_001DFB1C, 16");
__asm__(".extern D_L36_001DFB28, 16");

typedef struct {
    char pad0[0xA0];
    vu0_q unk_A0;
    vu0_q unk_B0;
    vu0_q unk_C0;
    s32 unk_D0;
    s32 unk_D4;
    s32 unk_D8;
    s32 unk_DC;
    char padE0[8];
    s32 unk_E8;
    s32 unk_EC;
    s32 unk_F0;
    u8 *unk_F4;
    s32 unk_F8;
    u8 *unk_FC;
    u8 *unk_100;
    char pad104[8];
    s32 unk_10C;
    u8 *unk_110;
    f32 unk_114;
    f32 unk_118;
    f32 unk_11C;
    f32 unk_120;
    s32 unk_124;
    u8 *unk_128;
    s32 unk_12C;
    u8 *unk_130;
} S_00350330;

/* Initializes the boss: saves its position, finds its linked cuboids and mobys, and derives the
   arena's x and z limits from the arena cuboid. */
void vidcomic_l36_boss_init(struct Moby *moby) {
    S_00350330 *pvars;
    struct Moby *p;
    struct VidcomicL36BossPartnerPvars *partner_pvars;
    f32 axis[4] __attribute__((aligned(16)));
    vu0_q start_pos;

    moby->update_dist = 0xFF;
    pvars = moby->pvar;
    start_pos = *(vu0_q *)&moby->position;
    qzero((u8 *)pvars + 0xC0);
    *(vu0_q *)&pvars->unk_A0 = start_pos;
    *(vu0_q *)&pvars->unk_B0 = start_pos;
    pvars->unk_D0 = 0;
    pvars->unk_D4 = 0;
    pvars->unk_D8 = -1;
    pvars->unk_DC = -1;
    pvars->unk_E8 = 0;
    pvars->unk_EC = 0;
    pvars->unk_F4 = cuboid_table + pvars->unk_F0 * 0x80;
    pvars->unk_FC = moby_array + pvars->unk_F8 * 0x100;
    for (p = (struct Moby *)moby_list_head; p != 0; p = p->next) {
        if (p->oclass == 0x1B55) {
            pvars->unk_100 = (u8 *)p;
        }
    }
    pvars->unk_110 = cuboid_table + pvars->unk_10C * 0x80;
    qzero(axis);
    axis[0] = 1.0f;
    pvars->unk_114 = ((struct VidcomicL36BossRecord2 *)pvars->unk_110)->unk_30 - vec3_dot(pvars->unk_110, axis);
    pvars->unk_118 = ((struct VidcomicL36BossRecord2 *)pvars->unk_110)->unk_30 + vec3_dot(pvars->unk_110, axis);
    qzero(axis);
    axis[2] = 1.0f;
    pvars->unk_11C = ((struct VidcomicL36BossRecord2 *)pvars->unk_110)->unk_38 - vec3_dot(pvars->unk_110 + 0x20, axis);
    pvars->unk_120 = ((struct VidcomicL36BossRecord2 *)pvars->unk_110)->unk_38 + vec3_dot(pvars->unk_110 + 0x20, axis);
    pvars->unk_128 = moby_array + pvars->unk_124 * 0x100;
    pvars->unk_130 = moby_array + pvars->unk_12C * 0x100;
    partner_pvars = ((struct VidcomicL36BossRecord6 *)pvars->unk_130)->partner_pvars;
    partner_pvars->unk_88 = pvars->unk_120;
    partner_pvars->unk_80 = pvars->unk_114 + 5.0f;
    partner_pvars->unk_84 = pvars->unk_118 - 5.0f;
}
/* localdecomp:end func_L36_00350330 */
