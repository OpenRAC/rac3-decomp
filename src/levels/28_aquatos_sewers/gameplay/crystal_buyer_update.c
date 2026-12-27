#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_28.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"
#include "pvars/aquatos_sewers.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/pad.h"
#include "structs/aquatos_sewers_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* declared by functions of L28_003420C0.c, which this file was cut from */
extern s32 sewer_crystals_remaining;

/* localdecomp:start func_L28_003421E0 */
#include "vu0.h"
__asm__(".extern D_L28_001DCF18, 4");
__asm__(".extern D_L28_001D6694, 16");
__asm__(".extern D_L28_001DE840, 16");
__asm__(".extern D_L28_001DEA34, 16");
__asm__(".extern D_L28_001DED80, 16");
__asm__(".extern D_001D52FC, 16");
__asm__(".extern D_001D5470, 16");
extern s32 game_mode_current;
extern s32 level_frame_count;
extern CrystalBuyerUpdateView D_L28_001DEA34;
extern u8 *cuboids;
extern struct Pad *hero_pad;
extern struct CheatBigClank cheat_big_clank;
extern u8 crystal_buyer_met[];
extern u8 D_00142716[];
extern s16 sewer_crystals_carried[];
extern struct PlayerBolts player_bolts[];
extern u8 story_flags[];
extern u32 popup_seen_bits[];
extern u8 hero_position[];
extern u8 hero_pickup_point[];
extern u8 popup_queue[];
extern u8 camera_position[];
extern s32 timer_tick(void *);
extern f32 vec_length(void *);
extern f32 vec_length_xy(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
extern s32 challenge_mode_active(void);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_L10_0042A4D0(void *);
extern void moby_ground_probe(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 moby_state_entered(void *);
extern void skill_point_award(s32);
extern void message_show_formatted(s32, ...);
extern s32 moby_hero_interact_ready(struct Moby *, s32, f32);
extern void pause_menu_open_weapons(void *);
extern void hud_bolts_show(s32);
extern void checkpoint_save(u8 *, u8 *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);


/* Update of the character who buys sewer crystals: greets the hero, tells him how many are left,
   and buys all he carries for 2000 bolts each (10 times that with the flag at `player_bolts`+0x32)
   on a Triangle press. Also handles its idle animation and where its head looks. */
void crystal_buyer_update(struct Moby *moby) {
    struct CrystalBuyerVars *pvars;
    struct PlayerBolt *bolt_data;
    s32 price_scale;
    s32 price;
    struct CrystalBuyerHeroBase *hero_base;
    s32 sold;
    s32 track_look;
    s16 crystals;
    f32 spring_gain;
    f32 spring_damping;
    f32 yaw;
    f32 pitch;
    f32 spring_scale;
    vu0_v4 look_point;
    vu0_v4 head_pos;
    vu0_v4 to_look;

    pvars = moby->pvar;
    if (game_mode_current == 6) {
        moby->in_view = 0;
        moby->mode_flags |= 1;
        moby->rotation.y = -3.1415927f;
    } else {
        moby->in_view = 1;
        moby->mode_flags &= ~1;
        moby->rotation.y = 0.0f;
    }
    if (level_frame_count == 5) {
        crystals_remaining_count();
    }
    /* States: 0 set up, 1 wait for the first visit, 2 popup and hero placement, 6 nothing to
       sell, 7 offer to buy, 8 sale made. */
    switch (moby->state) {
    case 0:
        crystals_remaining_count();
        func_L10_0042A4D0(moby);
        if (crystal_buyer_met[0] != 0) {
            if (sewer_crystals_carried[0] <= 0) {
                moby_set_state(moby, 6, -1);
            } else {
                moby_set_state(moby, 7, -1);
            }
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) == 0) break;
        if (moby_hero_interact_ready(moby, 10, 1000.0f) == 0) break;
        pause_menu_open_weapons(moby);
        if (popup_queue_push(popup_queue, 0xCA) == 0) break;
        crystal_buyer_met[0] = 1;
        popup_queue_show_next(popup_queue);
        moby_set_state(moby, 2, -1);
        break;
    case 2:
        if (game_mode_current == 2) {
            moby->in_view = 0;
            moby->mode_flags |= 1;
        }
        D_L28_001DEA34.f38 = 1;
        if (game_mode_in_cutscene() != 0) break;
        hero_teleport(cuboids + pvars->cuboid_index3 * 0x80 + 0x30,
                          cuboids + pvars->cuboid_index3 * 0x80 + 0x70, 0, 1);
        D_L28_001DEA34.f38 = 0;
        moby->in_view = 1;
        moby->mode_flags &= ~1;
        if (sewer_crystals_carried[0] <= 0) {
            moby_set_state(moby, 6, -1);
        } else {
            moby_set_state(moby, 7, -1);
        }
        break;
    case 6:
        if (sewer_crystals_carried[0] > 0) {
            moby_set_state(moby, 7, -1);
            break;
        }
        if (point_in_cuboid(hero_position, pvars->cuboid_index2, 0) == 0) break;
        if (moby_hero_interact_ready(moby, 10, 1000.0f) == 0) break;
        if (sewer_crystals_remaining == 0) {
            message_show_formatted(0xC56, 0, -1);
            D_00142716[0] = 1;
        } else {
            message_show_formatted(0xC56, sewer_crystals_remaining, -1);
        }
        pause_menu_open_weapons(moby);
        break;
    case 7:
        bolt_data = player_bolts;
        if (bolt_data->crystals <= 0) {
            moby_set_state(moby, 6, -1);
            break;
        }
        price_scale = 1;
        if (bolt_data->unk_32 != 0) {
            price_scale = 10;
        }
        if (point_in_cuboid(hero_position, pvars->cuboid_index2, 0) == 0) break;
        if (moby_hero_interact_ready(moby, 10, 1000.0f) == 0) break;
        if (challenge_mode_active() != 0) {
            crystals = bolt_data->crystals;
            if (crystals < 2) { price = 2000; price *= price_scale; message_show_formatted(0x1949, crystals, crystals * price, -1); } else { price = 2000; price *= price_scale; message_show_formatted(0xBF3, crystals, crystals * price, -1); }
        } else {
            crystals = bolt_data->crystals;
            if (crystals >= 2) { price = 2000; price *= price_scale; message_show_formatted(0xBF3, crystals, crystals * price, -1); } else { price = 2000; price *= price_scale; message_show_formatted(0x1949, crystals, crystals * price, -1); }
        }
        pause_menu_open_weapons(moby);
        if ((hero_pad->pressed & 0x10) == 0) break;
        if (crystals_remaining_count() <= 0) {
            skill_point_award(0x18);
        }
        price = 2000; price *= price_scale;
        *(s32 *)player_bolts += player_bolts->crystals * price;
        class_sound_play(0, 0, moby, rand_int(0xD, 0x11));
        sold = *(u8 *)&player_bolts->crystals;
        player_bolts->crystals = 0;
        story_flags[0x7E] += sold;
        hud_bolts_show(0x96);
        moby_set_state(moby, 8, -1);
        if ((popup_seen_bits[0xCC / 4] & 0x1000) == 0 && popup_queue_push(popup_queue, 0xCC) != 0) {
            popup_queue_show_next(popup_queue);
            moby_set_state(moby, 2, -1);
        }
        if (sewer_crystals_remaining != 0) break;
        if (popup_seen_bits[0xC8 / 4] & 0x800) break;
        if (popup_queue_push(popup_queue, 0xCB) == 0) break;
        popup_queue_show_next(popup_queue);
        moby_set_state(moby, 2, -1);
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            checkpoint_save(hero_position, hero_position + 0x10);
        }
        if (++moby->state_time > 0x7FF8) {
            moby->state_time = 0x7FF8;
        }
        if (moby->state_time >= 0x22 && moby->state_time <= 0x4A && moby->state_time % 3 == 0) {
            class_sound_play(0, 0, moby, rand_int(0xD, 0x11));
        }
        if (moby_hero_interact_ready(moby, 10, 2.5f) != 0) {
            message_show_formatted(0xC56, sewer_crystals_remaining, -1);
        } else {
            moby_set_state(moby, 6, -1);
        }
        break;
    }

    if (moby->state != 0) {
        if (moby->cur_seq == 0 && timer_tick(&pvars->timer_11C) != 0) {
            pvars->timer_11C = (rand_range(1200.0f, 2400.0f) * 5.0f + 2.0f) / 6.0f;
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
        } else if ((moby->anim_flags & 2) && moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 8);
        }
    }

    /* Head tracking: watch the hero while he is close and in front, otherwise glance at random
       points. */
    spring_gain = 0.02f;
    spring_damping = 0.3f;
    track_look = 0;
    if (moby->cur_seq == 0) {
        track_look = 1;
        if (vec_distance_xy(&moby->position, hero_position) < 8.0f
            && (hero_base = hero_position - 0x80, angle_between(moby->rotation.z,
                             fast_atan2(hero_base->unk_E0 - moby->position.x,
                                           hero_base->unk_E4 - moby->position.y))) < 1.5707964f) {
            if (0.01f < vec_length(hero_position + 0x90)) {
                pvars->timer_114 = 100;
            } else {
                timer_tick(&pvars->timer_114);
            }
        } else if (pvars->timer_114 != 0) {
            pvars->timer_114 = 0;
            *(vu0_v4 *)&pvars->look_point = *(vu0_v4 *)hero_pickup_point;
        }
        if (timer_tick(&pvars->timer_118) != 0) {
            f32 r = 6.0f;
            f32 deg_to_rad = 0.017453292f;
            f32 glance_yaw;
            f32 glance_pitch;
            pvars->timer_118 = (rand_range(180.0f, 300.0f) * 5.0f + 2.0f) / r;
            glance_yaw = angle_add(moby->rotation.z, rand_range(-90.0f, 90.0f) * deg_to_rad);
            glance_pitch = rand_range(0.0f, 30.0f) * deg_to_rad;
            dir_from_angles(&pvars->look_point, r, glance_yaw, glance_pitch);
            vec_add_ab(&pvars->look_point, &pvars->look_point, &moby->position);
        }
        if (pvars->timer_114 != 0) {
            spring_gain = 0.04f;
            spring_damping = 0.3f;
            look_point = *(vu0_v4 *)hero_pickup_point;
        } else {
            look_point = *(vu0_v4 *)&pvars->look_point;
        }
    }
    if (track_look) {
        head_pos = *(vu0_v4 *)&moby->position;
        head_pos.z += 2.0f;
        vec_sub_ab(&to_look, &look_point, &head_pos);
        yaw = angle_sub(fast_atan2(to_look.x, to_look.y), moby->rotation.z);
        pitch = -fast_atan2(vec_length_xy(&to_look), to_look.z);
        if (yaw > 1.5707964f) {
            yaw = 1.5707964f;
        } else if (yaw < -1.5707964f) {
            yaw = -1.5707964f;
        }
        if (pitch > 0.5235988f) {
            pitch = 0.5235988f;
        } else if (pitch < -0.5235988f) {
            pitch = -0.5235988f;
        }
        pvars->layer_0.target.y = pitch;
        pvars->layer_0.target.z = yaw * 0.6f;
        pvars->layer_80.target.z = yaw * 0.4f;
    }
    if (cheat_big_clank.unk_01 != 0) {
        pvars->layer_0.factor = 2.75f;
    }
    spring_scale = 1.44f;
    joint_layer_drive(moby, pvars, 0, spring_gain * spring_scale, spring_damping * spring_scale);
    joint_layer_drive(moby, &pvars->layer_80, 1, spring_gain * spring_scale, spring_damping * spring_scale);
    if (moby->in_view != 0 && vec_distance_squared(camera_position, &moby->position) < 1024.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 30;
    }
}
/* localdecomp:end func_L28_003421E0 */
