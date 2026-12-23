#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_36.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef struct T_0034F950 {
    u8 pad_00[0xD4];
    s32 f_D4;
    s32 f_D8;
    s32 f_DC;
} T_0034F950;
typedef struct VidcomicL36BossMoby {
    u8 pad_00[0x68];
    T_0034F950 *f_68;
} VidcomicL36BossMoby;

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
typedef struct SpitterKnockback {
    s32 v[4];
} SpitterKnockback;
extern SpitterKnockback vidcomic_l36_boss_piece_grab_skips;
typedef struct VidcomicBodyPieceVars {
    vu0_v4 f00;
    u8 pad_10[0x5C - 0x10];
    s32 f5C;
} VidcomicBodyPieceVars;
typedef struct VidcomicL36BossBodyVars {
    f32 f00;
    s16 f04;
    u8 pad_06[0x84 - 0x06];
    s32 f84[2];
} VidcomicL36BossBodyVars;
typedef struct A_0034E8C0 {
    u8 pad_00[0xC];
    f32 f0C;
    u8 pad_10[0x10];
} A_0034E8C0;
typedef struct R_0034E8C0 {
    u8 pad_00[0x40];
    A_0034E8C0 f40[1];
} R_0034E8C0;
typedef struct VidcomicL36BossPartnerVars {
    u8 pad_00[0x60];
    vu0_v4 f60;
    u8 pad_70[0x78 - 0x70];
    s32 f78;
    s32 f7C;
} VidcomicL36BossPartnerVars;
typedef struct VidcomicL36BossVars {
    u8 pad_00[0x34];
    s16 f34;
    u8 pad_36[0xB0 - 0x36];
    vu0_v4 fB0;
    vu0_v4 fC0;
    s32 fD0;
    s32 fD4;
    s32 fD8;
    s32 fDC;
    u8 pad_E0[4];
    s32 fE4;
    u8 pad_E8[4];
    s32 fEC;
    s32 fF0;
    u8 pad_F4[4];
    s32 fF8;
    u8 pad_FC[4];
    u8 *f100;
    s32 f104;
    s32 f108;
    u8 pad_10C[4];
    u8 *f110;
    f32 f114;
    f32 f118;
    f32 f11C;
    f32 f120;
    u8 pad_124[4];
    u8 *f128;
    u8 pad_12C[4];
    u8 *f130;
    u8 *f134[4];
    s32 f144[4];
    s32 f154[4];
} VidcomicL36BossVars;
extern u8 vidcomic_level_request[];
extern u8 hero[];
extern vu0_v4 hero_position;
extern f32 hero_position_y[];
extern s32 moby_state_entered(u8 *);
extern void moby_set_triggered(void *, s32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_sounds_stop(u8 *a0, s32 a1);
extern void vidcomic_l36_boss_init(u8 *);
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
extern void vidcomic_boss_pick_attack(VidcomicL36BossMoby *);
extern void vidcomic_boss_pick_spot(u8 *, s32);
extern void vidcomic_boss_steer(u8 *);
extern void vidcomic_boss_damage_update(u8 *);
extern s32 point_in_cuboid(void *, s32, s32);

/* Update of the vid-comic boss. It waits for the hero, flies into its robot body and lets it
   fight; each time the body is destroyed, either a second moby takes a turn before the boss
   climbs back in or, after enough rounds, the boss hovers over the arena choosing its own
   attacks until it dies. */
void vidcomic_l36_boss_update(u8 *moby) {
    VidcomicL36BossVars *pvars;
    u8 *other;
    u8 *ratchet;
    f32 phase;
    f32 distance;
    s32 i;
    s32 k;
    vu0_v4 accel;

    pvars = *(VidcomicL36BossVars **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0x42:
        if (moby_state_entered(moby)) {
            moby_play_sound(3, 0, moby);
            vidcomic_level_request[0] = 1;
            for (other = moby_list_head; other != 0; other = *(u8 **)(other + 0x28)) {
                if (*(s16 *)(other + 0xAA) == 0x1644 && (*(s32 *)(*(u8 **)(other + 0x68) + 0xA0) & 2)) {
                    moby_set_state(other, 0x42, -1);
                }
            }
            explosion_spawn(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                              1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
        }
        break;
    case 0:
        vidcomic_l36_boss_init(moby);
        moby_set_state(moby, 5, -1);
        break;
    case 1:
        if (moby_state_entered(moby)) {
            pvars->fD0 = vidcomic_l36_boss_arrival_circle_frames;
            moby[0xBC] = 0;
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
            }
            moby[0x31] = 1;
            *(u16 *)(moby + 0x34) &= ~1;
        }
        if (moby[0xBC] == 0) {
            moby[0x23] = (1.0f - (f32)pvars->fD0 / (f32)vidcomic_l36_boss_arrival_circle_frames) * 128.0f;
            phase = angle_wrap_front((f32)(pvars->fD0 % vidcomic_l36_boss_hover_wave_period_frames) * 6.2831855f / (f32)vidcomic_l36_boss_hover_wave_period_frames);
            pvars->fB0.x = lerp(pvars->f114, pvars->f118,
                                               vidcomic_l36_boss_arrival_circle_center + vidcomic_l36_boss_arrival_circle_radius * fast_cos(phase));
            ratchet = hero;
            pvars->fB0.y = *(f32 *)(ratchet + 0x84);
            pvars->fB0.z = lerp(pvars->f11C, pvars->f120,
                                               vidcomic_l36_boss_arrival_circle_center + vidcomic_l36_boss_arrival_circle_radius * fast_sin(phase));
            if (timer_tick(&pvars->fD0)) {
                pvars->fB0.x = lerp(pvars->f114, pvars->f118, 0.5f);
                pvars->fB0.y = *(f32 *)(ratchet + 0x84);
                pvars->fB0.z = lerp(pvars->f11C, pvars->f120, 0.5f);
                pvars->fD0 = vidcomic_l36_boss_arrival_pause_frames;
                moby[0xBC] = 1;
            }
        } else if (moby[0xBC] == 1) {
            if (timer_tick(&pvars->fD0)) {
                if (moby[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                }
                moby_point_position(pvars->f128, 2, &pvars->fB0);
                pvars->fB0.y = hero_position_y[0];
                moby[0xBC] = 2;
            }
        } else {
            {
            vu0_v4 v;

            v.x = lerp(pvars->f114, pvars->f118, 0.5f);
            v.y = hero_position_y[0];
            v.z = lerp(pvars->f11C, pvars->f120, 0.5f);
            distance = vec_distance(moby + 0x10, &pvars->fB0);
            moby[0x23] = distance * 128.0f / vec_distance(&v, &pvars->fB0);
            }
            if (vec_distance(moby + 0x10, &pvars->fB0) < vidcomic_l36_boss_enter_body_distance) {
                f32 h;
                f32 t;

                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
                moby_sounds_stop(moby, 1);
                h = pvars->f34;
                t = (*(VidcomicL36BossBodyVars **)(pvars->f128 + 0x68))->f04;
                vidcomic_l36_boss_bar_max_health = h;
                vidcomic_l36_boss_bar_health = h;
                vidcomic_l36_boss_body_bar_max_health_1 = t;
                vidcomic_l36_boss_body_bar_health_1 = t;
                vidcomic_l36_boss_body_bar_max_health_2 = t;
                vidcomic_l36_boss_body_bar_health_2 = t;
                moby_set_state(moby, 3, -1);
            }
        }
        vec_sub_ba(&accel, &pvars->fB0, moby + 0x10);
        vec_set_length(&accel, &accel, vidcomic_l36_boss_approach_accel);
        vec_add_ab(&pvars->fC0, &pvars->fC0, &accel);
        vidcomic_move_with_gravity(moby, moby + 0x10, &pvars->fC0, 0.0f,
                          vidcomic_l36_boss_collision_radius * *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24),
                          vidcomic_l36_boss_enter_max_speed, vidcomic_l36_boss_enter_max_speed, vidcomic_l36_boss_enter_max_speed, vidcomic_l36_boss_hover_move_damping, 0.0f, 0);
        break;
    case 2:
        if (moby_state_entered(moby)) {
            *(u16 *)(moby + 0x34) &= ~0x41;
            *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            *(u16 *)(pvars->f130 + 0x34) &= ~0x41;
            *(u16 *)(pvars->f130 + 0x34) |= *(u16 *)(*(u8 **)(pvars->f130 + 0x24) + 0x44) & 0x1000;
            *(s32 *)(pvars->f130 + 0x98) = *(s32 *)(*(u8 **)(pvars->f130 + 0x24) + 0x10);
            qzero(&pvars->fC0);
            moby[0x23] = 0x80;
            pvars->fD4 = 1;
            pvars->fDC = -1;
            pvars->fD8 = 3;
        }
        if (pvars->fD8 == 2) {
            for (i = 0; i < 4; i++) {
                u8 *e = pvars->f134[i];

                if (e != 0 && (*(VidcomicBodyPieceVars **)(e + 0x68))->f5C == 1) {
                    vu0_v4 v;
                    vu0_v4 w2;

                    v = *(vu0_v4 *)(e + 0x10);
                    v.z = *(f32 *)(pvars->f110 + 0x38) + vidcomic_l36_boss_held_piece_height;
                    v.z = v.z + vidcomic_l36_boss_held_piece_bob_amplitude * fast_cos((f32)(frame_counter % vidcomic_l36_boss_held_piece_bob_period_frames) * 6.2831855f /
                                                               (f32)vidcomic_l36_boss_held_piece_bob_period_frames);
                    approach_eased(pvars->f134[i] + 0x18, &pvars->f144[i], v.z, 0.006f, 0.006f,
                                  0.10000001f);
                    if (vec_distance(&v, pvars->f134[i] + 0x10) < vidcomic_l36_boss_held_piece_throw_distance &&
                        timer_tick(&pvars->f154[i])) {
                        vidcomic_body_piece_update_points(pvars->f134[i]);
                        vec_sub_ab(&w2, &hero_position, &(*(VidcomicBodyPieceVars **)(pvars->f134[i] + 0x68))->f00);
                        vec_set_length(&w2, &w2, 0.20000002f);
                        vidcomic_body_piece_throw(pvars->f134[i], &w2);
                        pvars->f134[i] = 0;
                    }
                }
            }
        } else {
            for (k = 0; k < 4; k++) {
                if (pvars->f134[k] != 0) {
                    (*(VidcomicBodyPieceVars **)(pvars->f134[k] + 0x68))->f5C = 0;
                }
                pvars->f134[k] = 0;
                pvars->f144[k] = 0;
                pvars->f154[k] = vidcomic_l36_boss_piece_hold_frames;
            }
        }
        /* Attack: 0 idle, 1 summon enemies, 2 throw body pieces, 3 command the second moby, 4
           recoil from a hit. */
        switch (pvars->fD8) {
        case 0:
            if (pvars->fD4) {
                pvars->fD4 = 0;
                if (moby[0x43] != 1) {
                    moby_anim_blend(moby, 1, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                }
                pvars->fD0 = vidcomic_l36_boss_hover_idle_frames;
            }
            pvars->fB0 = hero_position;
            if (timer_tick(&pvars->fD0)) {
                vidcomic_boss_pick_attack((VidcomicL36BossMoby *)moby);
            }
            break;
        case 3:
            if (pvars->fD4) {
                pvars->fD4 = 0;
                pvars->fE4 = 0;
                if (moby[0x43] != 2) {
                    moby_anim_blend(moby, 2, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                }
                vidcomic_boss_pick_spot(moby, 5);
                moby_set_triggered(pvars->f130, 1);
                (*(VidcomicL36BossPartnerVars **)(pvars->f130 + 0x68))->f78 = D_L36_001DD404;
                pvars->fD0 = 5;
            }
            if (pvars->fE4) {
                if (timer_tick(&pvars->fD0)) {
                    vidcomic_boss_pick_attack((VidcomicL36BossMoby *)moby);
                }
            } else if (timer_tick(&pvars->fD0) && (pvars->f130)[0x20] == 0x42) {
                pvars->fE4 = pvars->fE4 + 1;
                pvars->fD0 = vidcomic_l36_boss_command_recover_frames;
                if (moby[0x43] != 1) {
                    moby_anim_blend(moby, 1, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                }
            }
            break;
        case 1:
            if (pvars->fD4) {
                pvars->fD4 = 0;
                pvars->fE4 = 0;
                if (moby[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                }
                vidcomic_boss_pick_spot(moby, 7);
                pvars->fD0 = vidcomic_l36_boss_hover_summon_interval_frames;
            }
            if (timer_tick(&pvars->fD0)) {
                if (pvars->fE4 < vidcomic_l36_boss_hover_summon_count) {
                    vidcomic_enemy_spawn(cuboid_table +
                                          ((*(VidcomicL36BossBodyVars **)(pvars->f128 + 0x68))->f84[pvars->fE4 % 2]
                                           << 7) +
                                          0x30,
                                      -1);
                    if (++pvars->fE4 == vidcomic_l36_boss_hover_summon_count) {
                        if (moby[0x43] != 1) {
                            moby_anim_blend(moby, 1, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                        }
                        pvars->fD0 = vidcomic_l36_boss_hover_summon_recover_frames;
                    } else {
                        pvars->fD0 = vidcomic_l36_boss_hover_summon_interval_frames;
                    }
                } else {
                    vidcomic_boss_pick_attack((VidcomicL36BossMoby *)moby);
                }
            }
            break;
        case 2:
            if (pvars->fD4) {
                pvars->fD4 = 0;
                pvars->fD0 = vidcomic_l36_boss_piece_grab_interval_frames;
                pvars->fE4 = 0;
                if (moby[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                }
                vidcomic_boss_pick_spot(moby, 7);
            }
            if (timer_tick(&pvars->fD0) && pvars->fE4 < vidcomic_l36_boss_piece_grab_count) {
                if (pvars->f134[pvars->fE4] == 0) {
                    SpitterKnockback tbl = vidcomic_l36_boss_piece_grab_skips;

                    pvars->f134[pvars->fE4] =
                        vidcomic_body_grab_piece(pvars->f128, tbl.v[pvars->fE4]);
                }
                if (++pvars->fE4 == vidcomic_l36_boss_piece_grab_count) {
                    if (moby[0x43] != 1) {
                        moby_anim_blend(moby, 1, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                    }
                    pvars->fD0 = vidcomic_l36_boss_piece_attack_recover_frames;
                } else {
                    pvars->fD0 = vidcomic_l36_boss_piece_grab_interval_frames;
                }
            }
            if (pvars->fD0 == 0 && pvars->f134[0] == 0 && pvars->f134[1] == 0 &&
                pvars->f134[2] == 0 && pvars->f134[3] == 0) {
                vidcomic_boss_pick_attack((VidcomicL36BossMoby *)moby);
            }
            break;
        case 4:
            if (pvars->fD4) {
                pvars->fD4 = 0;
                moby_play_sound(4, 0, moby);
                if (moby[0x43] != 4) {
                    moby_anim_blend(moby, 4, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                }
                if (pvars->fDC == 3) {
                    (*(VidcomicL36BossPartnerVars **)(pvars->f130 + 0x68))->f78 = 0;
                }
                vidcomic_boss_pick_spot(moby, 7);
            }
            if (moby[0x60] & 2) {
                if (pvars->fDC == 0 || pvars->fDC == 2) {
                    pvars->fD8 = pvars->fDC;
                    vidcomic_boss_pick_attack((VidcomicL36BossMoby *)moby);
                } else {
                    if (moby[0x43] != 3) {
                        moby_anim_blend(moby, 3, 0, vidcomic_l36_boss_hover_anim_blend_ticks);
                    }
                    pvars->fD8 = pvars->fDC;
                    pvars->fDC = 4;
                }
            }
            break;
        }
        if (lerp(pvars->f114, pvars->f118, 1.0f - vidcomic_l36_boss_arena_margin_x) < pvars->fB0.x) {
            pvars->fB0.x = lerp(pvars->f114, pvars->f118, 1.0f - vidcomic_l36_boss_arena_margin_x);
        } else if (pvars->fB0.x < lerp(pvars->f114, pvars->f118, vidcomic_l36_boss_arena_margin_x)) {
            pvars->fB0.x = lerp(pvars->f114, pvars->f118, vidcomic_l36_boss_arena_margin_x);
        }
        if (lerp(pvars->f11C, pvars->f120, 1.0f - vidcomic_l36_boss_arena_margin_z) < pvars->fB0.z) {
            pvars->fB0.z = lerp(pvars->f11C, pvars->f120, 1.0f - vidcomic_l36_boss_arena_margin_z);
        } else if (pvars->fB0.z < lerp(pvars->f11C, pvars->f120, vidcomic_l36_boss_arena_margin_z)) {
            pvars->fB0.z = lerp(pvars->f11C, pvars->f120, vidcomic_l36_boss_arena_margin_z);
        }
        vidcomic_boss_steer(moby);
        break;
    /* The body moby is fighting; mirrors its health into the on-screen bar. */
    case 3:
        if (moby_state_entered(moby)) {
            VidcomicL36BossBodyVars *m = *(VidcomicL36BossBodyVars **)(pvars->f128 + 0x68);

            m->f00 = m->f04;
            moby_set_triggered(pvars->f128, 1);
        } else if ((pvars->f128)[0x20] == 0x42) {
            pvars->fEC = pvars->fEC + 1;
            moby_point_position(pvars->f128, 0, pvars->f130 + 0x10);
            *(f32 *)(pvars->f130 + 0x14) = hero_position_y[0];
            moby_point_position(pvars->f128, 4, moby + 0x10);
            if (pvars->fEC >= vidcomic_l36_boss_body_rounds) {
                moby_set_state(moby, 2, -1);
            } else {
                moby_set_state(moby, 4, -1);
            }
        }
        if ((pvars->f128)[0x20] != 0x42) {
            if (pvars->fEC == 0) {
                vidcomic_l36_boss_body_bar_health_1 = (*(VidcomicL36BossBodyVars **)(pvars->f128 + 0x68))->f00 < 0.0f ? 0.0f : (*(VidcomicL36BossBodyVars **)(pvars->f128 + 0x68))->f00;
            } else {
                vidcomic_l36_boss_body_bar_health_2 = (*(VidcomicL36BossBodyVars **)(pvars->f128 + 0x68))->f00 < 0.0f ? 0.0f : (*(VidcomicL36BossBodyVars **)(pvars->f128 + 0x68))->f00;
            }
        } else if (pvars->fEC == 1) {
            vidcomic_l36_boss_body_bar_health_1 = 0.0f;
        } else {
            vidcomic_l36_boss_body_bar_health_2 = 0.0f;
        }
        if ((pvars->f128)[0x20] == 5) {
            VidcomicL36BossPartnerVars *q = *(VidcomicL36BossPartnerVars **)(pvars->f130 + 0x68);

            (pvars->f130)[0x20] = 5;
            q->f7C = 1;
            q->f60 = *(vu0_v4 *)(pvars->f128 + 0x10);
        }
        if ((pvars->f128)[0x20] == 6) {
            *(u16 *)(pvars->f130 + 0x34) |= 0x41;
            *(u16 *)(pvars->f130 + 0x34) &= ~0x1000;
            *(s32 *)(pvars->f130 + 0x98) = 0;
            moby_sounds_stop(pvars->f130, 1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            *(u16 *)(pvars->f130 + 0x34) &= ~0x41;
            *(u16 *)(pvars->f130 + 0x34) |= *(u16 *)(*(u8 **)(pvars->f130 + 0x24) + 0x44) & 0x1000;
            *(s32 *)(pvars->f130 + 0x98) = *(s32 *)(*(u8 **)(pvars->f130 + 0x24) + 0x10);
            moby_set_triggered(pvars->f130, 1);
            (*(VidcomicL36BossPartnerVars **)(pvars->f130 + 0x68))->f78 = D_L36_001DD3FC;
        } else if ((pvars->f130)[0x20] == 0x42) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            moby[0x31] = 0;
            *(u16 *)(moby + 0x34) |= 1;
        }
        if (point_in_cuboid(&hero_position, pvars->fF0, 0)) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            (*(R_0034E8C0 **)(pvars->f100 + 0x68))->f40[pvars->f108].f0C = 1.0f;
            (*(R_0034E8C0 **)(pvars->f100 + 0x68))->f40[pvars->f104].f0C = 0.0f;
            D_L36_001DEEAC = 0;
            moby_set_triggered(moby_array + pvars->fF8 * 0x100, 1);
            pvars->fD0 = D_L36_001DD408;
        }
        if (timer_tick(&pvars->fD0)) {
            moby[0x23] = 0x80;
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    vidcomic_boss_damage_update(moby);
}
/* localdecomp:end func_L36_0034E8C0 */

/* localdecomp:start func_L36_0034F950 */
/* Ps2EeAs only uses $gp for this if it knows the size before the use. */
__asm__(".extern D_L36_001DD3A8, 8");
extern f32 rand_range(f32, f32);
extern f32 vidcomic_l36_boss_attack_weights[2];

/* Picks the boss's next attack at random by the weights in `vidcomic_l36_boss_attack_weights`, never repeating the
   previous one, and marks it as new. */
void vidcomic_boss_pick_attack(VidcomicL36BossMoby *moby) {
    T_0034F950 *pvars;
    s32 i;
    s32 last_attack;
    f32 roll;
    f32 total_weight;

    i = 0;
    pvars = moby->f_68;
    pvars->f_D4 = 1;
    last_attack = pvars->f_D8;
    pvars->f_DC = last_attack;
    total_weight = 1.0f;
    if (last_attack != 4) {
        total_weight = total_weight - vidcomic_l36_boss_attack_weights[last_attack];
    }
    roll = rand_range(0.0f, total_weight);
    if (0.0f <= roll) {
        do {
            if (i != pvars->f_DC) {
                roll = roll - vidcomic_l36_boss_attack_weights[i];
            }
            i++;
        } while (0.0f <= roll);
    }
    pvars->f_D8 = i - 1;
}
/* localdecomp:end func_L36_0034F950 */

/* localdecomp:start func_L36_0034FA10 */
__asm__(".extern D_L36_001DD388, 8");
__asm__(".extern D_L36_001DD398, 8");
extern f32 rand_range(f32, f32);
extern f32 lerp(f32, f32, f32);
extern f32 vidcomic_l36_boss_hover_spot_x[2];
extern f32 vidcomic_l36_boss_hover_spot_z[2];
extern f32 hero_position_y[];
/* Picks one of three hover spots in the arena at random and makes it the boss's target. The mask
   says whether spot 1 (bit 1) and spot 2 (bit 2) are allowed; spot 0 always is. */
void vidcomic_boss_pick_spot(u8 *moby, s32 allowed_mask) {
    u8 *pvars = *(u8 **)(moby + 0x68);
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
    *(f32 *)(pvars + 0xB0) = lerp(*(f32 *)(pvars + 0x114), *(f32 *)(pvars + 0x118), vidcomic_l36_boss_hover_spot_x[spot]);
    *(f32 *)(pvars + 0xB4) = hero_position_y[0];
    *(f32 *)(pvars + 0xB8) = lerp(*(f32 *)(pvars + 0x11C), *(f32 *)(pvars + 0x120), vidcomic_l36_boss_hover_spot_z[spot]);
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
extern s32 frame_counter;
extern s32 vidcomic_l36_boss_hover_wave_period_frames;
extern f32 vidcomic_l36_boss_hover_speed_high;
extern f32 vidcomic_l36_boss_hover_speed_low;
extern s32 vidcomic_l36_boss_hover_bob_period_frames;
extern f32 vidcomic_l36_boss_hover_max_speed;
extern f32 vidcomic_l36_boss_hover_bob_amplitude;
extern f32 vidcomic_l36_boss_hover_turn_rate;
extern f32 vidcomic_l36_boss_collision_radius;
extern f32 vidcomic_l36_boss_hover_gravity;
extern f32 vidcomic_l36_boss_hover_move_damping;
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 lerp(f32, f32, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_move_with_gravity(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);

/* Steers the hovering boss toward its target, which bobs up and down: turns its velocity within
   a limit and a wavering top speed, braking as it gets close, then moves it. */
void vidcomic_boss_steer(u8 *moby) {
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

    pvars = *(u8 **)(moby + 0x68);
    speed = (f32)(frame_counter % vidcomic_l36_boss_hover_wave_period_frames) / (f32)vidcomic_l36_boss_hover_wave_period_frames;
    speed = lerp(vidcomic_l36_boss_hover_speed_low, vidcomic_l36_boss_hover_speed_high, fast_cos(angle_wrap_front(speed * 6.2831855f)) * 0.5f + 0.5f);
    spd = vidcomic_l36_boss_hover_max_speed;
    target = *(vu0_v4 *)(pvars + 0xB0);
    target.z = target.z + vidcomic_l36_boss_hover_bob_amplitude * fast_sin(angle_wrap_front((f32)(frame_counter % vidcomic_l36_boss_hover_bob_period_frames) * 6.2831855f / (f32)vidcomic_l36_boss_hover_bob_period_frames));
    vec_sub_ba(&to_target, &target, moby + 0x10);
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
    vidcomic_move_with_gravity(moby, moby + 0x10, pvars + 0xC0, vidcomic_l36_boss_hover_gravity, vidcomic_l36_boss_collision_radius * *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24), spd, spd, spd, vidcomic_l36_boss_hover_move_damping, 0.0f, 0);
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
extern f32 vidcomic_l36_boss_hover_max_speed;
extern f32 vidcomic_l36_boss_tilt_pitch_max;
extern f32 vidcomic_l36_boss_tilt_pitch_min;
extern f32 vidcomic_l36_boss_tilt_yaw_min;
extern f32 vidcomic_l36_boss_tilt_yaw_max;
extern f32 vidcomic_l36_boss_tilt_rate;
extern f32 vidcomic_l36_boss_collision_radius;
extern f32 vidcomic_l36_boss_bar_health;
extern u8 hero[];
extern vu0_v4 hero_position;
extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void moby_hit_flash_start_front(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 lerp(f32, f32, f32);
extern void vidcomic_ball_damage(u8 *, void *, s32, s32, s32, s32, f32, f32);
/* Handles hits on the boss (health, knockback, recoil), tilts it toward where it is heading or
   toward the hero, hurts the hero on contact while it hovers and updates its health bar value. */
void vidcomic_boss_damage_update(u8 *moby) {
    u8 *pvars;
    u8 *hit;
    u8 *ratchet;
    vu0_v4 push_dir;
    vu0_v4 w;
    f32 pitch;
    f32 yaw;
    f32 x;
    f32 damage;
    s16 attacker_class;

    pvars = *(u8 **)(moby + 0x68);
    timer_tick(pvars + 0xE8);
    moby_colour_pulse_update(moby, pvars + 0x70);
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby[0xA8] = 0xFF;
        damage = *(f32 *)(hit + 0x2C);
        if (0.0f < damage) {
            attacker_class = *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA);
            if (attacker_class != 0x167E && attacker_class != 0x1903 && attacker_class != 0x1644 && moby[0x20] == 2 && *(s32 *)(pvars + 0xE8) <= 0) {
                f32 push = vidcomic_l36_boss_hover_hit_push;
                *(s32 *)(pvars + 0xE8) = vidcomic_l36_boss_hover_hit_cooldown_frames;
                *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) - damage;
                push_dir = *(vu0_v4 *)(hit + 0x10);
                vec_set_length(&push_dir, &push_dir, push);
                vec_add_ab(pvars + 0xC0, pvars + 0xC0, &push_dir);
                if (*(s32 *)(pvars + 0xD8) != 4) {
                    *(s32 *)(pvars + 0xDC) = *(s32 *)(pvars + 0xD8);
                    *(s32 *)(pvars + 0xD4) = 1;
                    *(s32 *)(pvars + 0xD8) = 4;
                }
                pvars[0x77] = 0xFF;
                moby_hit_flash_start_front(moby, pvars + 0x70);
                if (*(f32 *)(pvars + 0x30) <= 0.0f) {
                    moby_set_state(moby, 0x42, -1);
                }
            }
        }
    }
    ratchet = hero;
    *(f32 *)(moby + 0x14) = *(f32 *)(ratchet + 0x84);
    if (moby[0x43] == 1) {
        x = *(f32 *)(pvars + 0xC8) * 0.5f / vidcomic_l36_boss_hover_max_speed + 0.5f;
        if (1.0f < x) {
            x = 1.0f;
        } else if (x < 0.0f) {
            x = 0.0f;
        }
        pitch = lerp(vidcomic_l36_boss_tilt_pitch_max, vidcomic_l36_boss_tilt_pitch_min, x);
        x = *(f32 *)(pvars + 0xC0) * 0.5f / vidcomic_l36_boss_hover_max_speed + 0.5f;
        if (1.0f < x) {
            x = 1.0f;
        } else if (x < 0.0f) {
            x = 0.0f;
        }
        yaw = lerp(vidcomic_l36_boss_tilt_yaw_min, vidcomic_l36_boss_tilt_yaw_max, x);
    } else {
        vec_sub_ab(&w, ratchet + 0x80, moby + 0x10);
        vec_set_length(&w, &w, 1.0f);
        pitch = lerp(vidcomic_l36_boss_tilt_pitch_max, vidcomic_l36_boss_tilt_pitch_min, w.z * 0.5f + 0.5f);
        yaw = lerp(vidcomic_l36_boss_tilt_yaw_min, vidcomic_l36_boss_tilt_yaw_max, w.x * 0.5f + 0.5f);
    }
    if (((vidcomic_l36_boss_tilt_pitch_max < *(f32 *)(moby + 0xF4) + vidcomic_l36_boss_tilt_rate) ? vidcomic_l36_boss_tilt_pitch_max : *(f32 *)(moby + 0xF4) + vidcomic_l36_boss_tilt_rate) < pitch) {
        pitch = (vidcomic_l36_boss_tilt_pitch_max < *(f32 *)(moby + 0xF4) + vidcomic_l36_boss_tilt_rate) ? vidcomic_l36_boss_tilt_pitch_max : *(f32 *)(moby + 0xF4) + vidcomic_l36_boss_tilt_rate;
    } else if (pitch < ((*(f32 *)(moby + 0xF4) - vidcomic_l36_boss_tilt_rate < vidcomic_l36_boss_tilt_pitch_min) ? vidcomic_l36_boss_tilt_pitch_min : *(f32 *)(moby + 0xF4) - vidcomic_l36_boss_tilt_rate)) {
        pitch = (*(f32 *)(moby + 0xF4) - vidcomic_l36_boss_tilt_rate < vidcomic_l36_boss_tilt_pitch_min) ? vidcomic_l36_boss_tilt_pitch_min : *(f32 *)(moby + 0xF4) - vidcomic_l36_boss_tilt_rate;
    }
    if (((vidcomic_l36_boss_tilt_yaw_max < *(f32 *)(moby + 0xF8) + vidcomic_l36_boss_tilt_rate) ? vidcomic_l36_boss_tilt_yaw_max : *(f32 *)(moby + 0xF8) + vidcomic_l36_boss_tilt_rate) < yaw) {
        yaw = (vidcomic_l36_boss_tilt_yaw_max < *(f32 *)(moby + 0xF8) + vidcomic_l36_boss_tilt_rate) ? vidcomic_l36_boss_tilt_yaw_max : *(f32 *)(moby + 0xF8) + vidcomic_l36_boss_tilt_rate;
    } else if (yaw < ((*(f32 *)(moby + 0xF8) - vidcomic_l36_boss_tilt_rate < vidcomic_l36_boss_tilt_yaw_min) ? vidcomic_l36_boss_tilt_yaw_min : *(f32 *)(moby + 0xF8) - vidcomic_l36_boss_tilt_rate)) {
        yaw = (*(f32 *)(moby + 0xF8) - vidcomic_l36_boss_tilt_rate < vidcomic_l36_boss_tilt_yaw_min) ? vidcomic_l36_boss_tilt_yaw_min : *(f32 *)(moby + 0xF8) - vidcomic_l36_boss_tilt_rate;
    }
    *(f32 *)(moby + 0xF4) = pitch;
    *(f32 *)(moby + 0xF8) = yaw;
    if (moby[0x20] == 2 && *(s32 *)(pvars + 0xD8) != 4) {
        vec_sub_ba(&push_dir, &hero_position, moby + 0x10);
        vec_set_length(&push_dir, &push_dir, 1.0f);
        vidcomic_ball_damage(moby, &push_dir, 1, -1, 0, 0, (f32)pvars[0x44],
                          vidcomic_l36_boss_collision_radius * *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24));
    }
    vidcomic_l36_boss_bar_health = *(f32 *)(pvars + 0x30);
}
/* localdecomp:end func_L36_0034FE78 */

/* localdecomp:start func_L36_00350330 */
typedef int Q_00350330 __attribute__((mode(TI)));
extern u8 *cuboid_table;
extern u8 *moby_array;
extern u8 *moby_list_head;
__asm__(".extern D_L36_001DFC00, 16");
__asm__(".extern D_L36_001DFB1C, 16");
__asm__(".extern D_L36_001DFB28, 16");
extern f32 vec3_dot(void *, void *);

typedef struct {
    char pad0[0xA0];
    Q_00350330 vA0;
    Q_00350330 vB0;
    Q_00350330 vC0;
    s32 fD0;
    s32 fD4;
    s32 fD8;
    s32 fDC;
    char padE0[8];
    s32 fE8;
    s32 fEC;
    s32 fF0;
    u8 *fF4;
    s32 fF8;
    u8 *fFC;
    u8 *f100;
    char pad104[8];
    s32 f10C;
    u8 *f110;
    f32 f114;
    f32 f118;
    f32 f11C;
    f32 f120;
    s32 f124;
    u8 *f128;
    s32 f12C;
    u8 *f130;
} S_00350330;

/* Initializes the boss: saves its position, finds its linked cuboids and mobys, and derives the
   arena's x and z limits from the arena cuboid. */
void vidcomic_l36_boss_init(u8 *moby) {
    S_00350330 *pvars;
    u8 *p;
    u8 *partner_pvars;
    f32 axis[4] __attribute__((aligned(16)));
    Q_00350330 start_pos;

    moby[0x30] = 0xFF;
    pvars = *(S_00350330 **)(moby + 0x68);
    start_pos = *(Q_00350330 *)(moby + 0x10);
    qzero((u8 *)pvars + 0xC0);
    *(Q_00350330 *)((u8 *)pvars + 0xA0) = start_pos;
    *(Q_00350330 *)((u8 *)pvars + 0xB0) = start_pos;
    pvars->fD0 = 0;
    pvars->fD4 = 0;
    pvars->fD8 = -1;
    pvars->fDC = -1;
    pvars->fE8 = 0;
    pvars->fEC = 0;
    pvars->fF4 = cuboid_table + pvars->fF0 * 0x80;
    pvars->fFC = moby_array + pvars->fF8 * 0x100;
    for (p = moby_list_head; p != 0; p = *(u8 **)(p + 0x28)) {
        if (*(s16 *)(p + 0xAA) == 0x1B55) {
            pvars->f100 = p;
        }
    }
    pvars->f110 = cuboid_table + pvars->f10C * 0x80;
    qzero(axis);
    axis[0] = 1.0f;
    pvars->f114 = *(f32 *)(pvars->f110 + 0x30) - vec3_dot(pvars->f110, axis);
    pvars->f118 = *(f32 *)(pvars->f110 + 0x30) + vec3_dot(pvars->f110, axis);
    qzero(axis);
    axis[2] = 1.0f;
    pvars->f11C = *(f32 *)(pvars->f110 + 0x38) - vec3_dot(pvars->f110 + 0x20, axis);
    pvars->f120 = *(f32 *)(pvars->f110 + 0x38) + vec3_dot(pvars->f110 + 0x20, axis);
    pvars->f128 = moby_array + pvars->f124 * 0x100;
    pvars->f130 = moby_array + pvars->f12C * 0x100;
    partner_pvars = *(u8 **)(pvars->f130 + 0x68);
    *(f32 *)(partner_pvars + 0x88) = pvars->f120;
    *(f32 *)(partner_pvars + 0x80) = pvars->f114 + 5.0f;
    *(f32 *)(partner_pvars + 0x84) = pvars->f118 - 5.0f;
}
/* localdecomp:end func_L36_00350330 */
