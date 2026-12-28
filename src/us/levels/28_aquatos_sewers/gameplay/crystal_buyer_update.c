#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos_sewers.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/pad.h"
#include "structs/aquatos_sewers_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

extern s32 sewer_crystals_remaining_us;

/* localdecomp:start func_L28_00341340 */
#include "vu0.h"
__asm__(".extern D_L28_001DCF58, 4");
__asm__(".extern D_L28_001D6694_00341340, 16");
__asm__(".extern D_L28_001DE840_00341340, 16");
__asm__(".extern D_L28_001DEA34_00341340, 16");
__asm__(".extern D_L28_001DED80_00341340, 16");
__asm__(".extern D_001D52FC, 16");
__asm__(".extern D_001D5470, 16");
extern s32 D_L28_001D6694_00341340;
extern s32 D_L28_001DE840_00341340;
extern CrystalBuyerUpdateView D_L28_001DEA34_00341340;
extern u8 *D_L28_001DED80_00341340;
extern struct Pad *hero_pad_us;
extern struct CheatBigClank cheat_big_clank_us;
extern u8 crystal_buyer_met[];
extern u8 D_00142716[];
extern s16 sewer_crystals_carried[];
extern struct PlayerBolts player_bolts_us[];
extern u8 story_flags_us[];
extern u32 popup_seen_bits_us[];
extern u8 hero_position_us[];
extern u8 hero_pickup_point_us[];
extern u8 D_L28_001E8040_00341340[];
extern u8 D_L28_001E1540_00341340[];
extern s32 timer_tick_us(void *);
extern f32 vec_length_us(void *);
extern f32 vec_length_xy_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern s32 popup_queue_push_us(void *, s32);
extern s32 popup_queue_show_next_us(void *);
extern s32 challenge_mode_active(void);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_L10_00426D18(void *);
extern void moby_ground_probe(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 moby_state_entered(void *);
extern void skill_point_award(s32);
extern void message_show_formatted(s32, ...);
extern s32 moby_hero_interact_ready(struct Moby *, s32, f32);
extern void pause_menu_open_weapons(void *);
extern void hud_bolts_show_us(s32);
extern void checkpoint_save(u8 *, u8 *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);


/* Update of the character who buys sewer crystals: greets the hero, tells him how many are left,
   and buys all he carries for 2000 bolts each (10 times that with the flag at
   `player_bolts`+0x32) on a Triangle press. Also handles its idle animation and where its head
   looks. */
void crystal_buyer_update_us(struct Moby *self) {
    struct CrystalBuyerVars *pv;
    struct PlayerBolt *g;
    s32 mult;
    s32 k;
    struct CrystalBuyerHeroBase *hero;
    s32 c;
    s32 aim;
    s16 n;
    f32 ka;
    f32 kb;
    f32 yaw;
    f32 pitch;
    vu0_v4 tgt;
    vu0_v4 pos;
    vu0_v4 d;

    pv = self->pvar;
    if (D_L28_001D6694_00341340 == 6) {
        self->in_view = 0;
        self->mode_flags |= 1;
        self->rotation.y = -3.1415927f;
    } else {
        self->in_view = 1;
        self->mode_flags &= ~1;
        self->rotation.y = 0.0f;
    }
    if (D_L28_001DE840_00341340 == 5) {
        crystals_remaining_count();
    }
    switch (self->state) {
    case 0:
        crystals_remaining_count();
        func_L10_00426D18(self);
        if (crystal_buyer_met[0] != 0) {
            if (sewer_crystals_carried[0] <= 0) {
                moby_set_state(self, 6, -1);
            } else {
                moby_set_state(self, 7, -1);
            }
        } else {
            moby_set_state(self, 1, -1);
        }
        break;
    case 1:
        if (point_in_cuboid_us(hero_position_us, pv->cuboid_index, 0) == 0) break;
        if (moby_hero_interact_ready(self, 10, 1000.0f) == 0) break;
        pause_menu_open_weapons(self);
        if (popup_queue_push_us(D_L28_001E8040_00341340, 0xCA) == 0) break;
        crystal_buyer_met[0] = 1;
        popup_queue_show_next_us(D_L28_001E8040_00341340);
        moby_set_state(self, 2, -1);
        break;
    case 2:
        if (D_L28_001D6694_00341340 == 2) {
            self->in_view = 0;
            self->mode_flags |= 1;
        }
        D_L28_001DEA34_00341340.f38 = 1;
        if (game_mode_in_cutscene() != 0) break;
        hero_teleport(D_L28_001DED80_00341340 + pv->cuboid_index3 * 0x80 + 0x30,
                          D_L28_001DED80_00341340 + pv->cuboid_index3 * 0x80 + 0x70, 0, 1);
        D_L28_001DEA34_00341340.f38 = 0;
        self->in_view = 1;
        self->mode_flags &= ~1;
        if (sewer_crystals_carried[0] <= 0) {
            moby_set_state(self, 6, -1);
        } else {
            moby_set_state(self, 7, -1);
        }
        break;
    case 6:
        if (sewer_crystals_carried[0] > 0) {
            moby_set_state(self, 7, -1);
            break;
        }
        if (point_in_cuboid_us(hero_position_us, pv->cuboid_index2, 0) == 0) break;
        if (moby_hero_interact_ready(self, 10, 1000.0f) == 0) break;
        if (sewer_crystals_remaining_us == 0) {
            message_show_formatted(0xC56, 0, -1);
            D_00142716[0] = 1;
        } else {
            message_show_formatted(0xC56, sewer_crystals_remaining_us, -1);
        }
        pause_menu_open_weapons(self);
        break;
    case 7:
        g = player_bolts_us;
        if (g->crystals <= 0) {
            moby_set_state(self, 6, -1);
            break;
        }
        mult = 1;
        if (g->unk_32 != 0) {
            mult = 10;
        }
        if (point_in_cuboid_us(hero_position_us, pv->cuboid_index2, 0) == 0) break;
        if (moby_hero_interact_ready(self, 10, 1000.0f) == 0) break;
        if (challenge_mode_active() != 0) {
            n = g->crystals;
            if (n < 2) { k = 2000; k *= mult; message_show_formatted(0x1949, n, n * k, -1); } else { k = 2000; k *= mult; message_show_formatted(0xBF3, n, n * k, -1); }
        } else {
            n = g->crystals;
            if (n >= 2) { k = 2000; k *= mult; message_show_formatted(0xBF3, n, n * k, -1); } else { k = 2000; k *= mult; message_show_formatted(0x1949, n, n * k, -1); }
        }
        pause_menu_open_weapons(self);
        if ((hero_pad_us->pressed & 0x10) == 0) break;
        if (crystals_remaining_count() <= 0) {
            skill_point_award(0x18);
        }
        k = 2000; k *= mult;
        *(s32 *)player_bolts_us += player_bolts_us->crystals * k;
        class_sound_play(0, 0, self, rand_int_us(0xD, 0x11));
        c = *(u8 *)&player_bolts_us->crystals;
        player_bolts_us->crystals = 0;
        story_flags_us[0x7E] += c;
        hud_bolts_show_us(0xB4);
        moby_set_state(self, 8, -1);
        if ((popup_seen_bits_us[0xCC / 4] & 0x1000) == 0 && popup_queue_push_us(D_L28_001E8040_00341340, 0xCC) != 0) {
            popup_queue_show_next_us(D_L28_001E8040_00341340);
            moby_set_state(self, 2, -1);
        }
        if (sewer_crystals_remaining_us != 0) break;
        if (popup_seen_bits_us[0xC8 / 4] & 0x800) break;
        if (popup_queue_push_us(D_L28_001E8040_00341340, 0xCB) == 0) break;
        popup_queue_show_next_us(D_L28_001E8040_00341340);
        moby_set_state(self, 2, -1);
        break;
    case 8:
        if (moby_state_entered(self) != 0) {
            checkpoint_save(hero_position_us, hero_position_us + 0x10);
        }
        if (++self->state_time > 0x7FF8) {
            self->state_time = 0x7FF8;
        }
        if (self->state_time >= 0x29 && self->state_time <= 0x59 && self->state_time % 4 == 0) {
            class_sound_play(0, 0, self, rand_int_us(0xD, 0x11));
        }
        if (moby_hero_interact_ready(self, 10, 2.5f) != 0) {
            message_show_formatted(0xC56, sewer_crystals_remaining_us, -1);
        } else {
            moby_set_state(self, 6, -1);
        }
        break;
    }

    if (self->state != 0) {
        if (self->cur_seq == 0 && timer_tick_us(&pv->timer_11C) != 0) {
            pv->timer_11C = rand_range_us(1200.0f, 2400.0f);
            if (self->cur_seq != 1) {
                moby_anim_blend_us(self, 1, 0, 10);
            }
        } else if ((self->anim_flags & 2) && self->cur_seq != 0) {
            moby_anim_blend_us(self, 0, 0, 10);
        }
    }

    ka = 0.02f;
    kb = 0.3f;
    aim = 0;
    if (self->cur_seq == 0) {
        aim = 1;
        if (vec_distance_xy_us(&self->position, hero_position_us) < 8.0f
            && (hero = hero_position_us - 0x80, angle_between_us(self->rotation.z,
                             fast_atan2_us(hero->unk_E0 - self->position.x,
                                           hero->unk_E4 - self->position.y))) < DEG_TO_RAD(90.0f)) {
            if (0.01f < vec_length_us(hero_position_us + 0x90)) {
                pv->timer_114 = 120;
            } else {
                timer_tick_us(&pv->timer_114);
            }
        } else if (pv->timer_114 != 0) {
            pv->timer_114 = 0;
            *(vu0_v4 *)&pv->look_point = *(vu0_v4 *)hero_pickup_point_us;
        }
        if (timer_tick_us(&pv->timer_118) != 0) {
            f32 r = 6.0f;
            f32 dr = DEG_TO_RAD(1.0f);
            f32 h;
            f32 e;
            pv->timer_118 = rand_range_us(180.0f, 300.0f);
            h = angle_add_us(self->rotation.z, rand_range_us(-90.0f, 90.0f) * dr);
            e = rand_range_us(0.0f, 30.0f) * dr;
            dir_from_angles_us(&pv->look_point, r, h, e);
            vec_add_ab(&pv->look_point, &pv->look_point, &self->position);
        }
        if (pv->timer_114 != 0) {
            ka = 0.04f;
            kb = 0.3f;
                    tgt = *(vu0_v4 *)hero_pickup_point_us;
        } else {
            tgt = *(vu0_v4 *)&pv->look_point;
        }
    }
    if (aim) {
        pos = *(vu0_v4 *)&self->position;
        pos.z += 2.0f;
        vec_sub_ab(&d, &tgt, &pos);
        yaw = angle_sub_us(fast_atan2_us(d.x, d.y), self->rotation.z);
        pitch = -fast_atan2_us(vec_length_xy_us(&d), d.z);
        if (yaw > DEG_TO_RAD(90.0f)) {
            yaw = DEG_TO_RAD(90.0f);
        } else if (yaw < -DEG_TO_RAD(90.0f)) {
            yaw = -DEG_TO_RAD(90.0f);
        }
        if (pitch > DEG_TO_RAD(30.0f)) {
            pitch = DEG_TO_RAD(30.0f);
        } else if (pitch < -DEG_TO_RAD(30.0f)) {
            pitch = -DEG_TO_RAD(30.0f);
        }
        pv->layer_0.target.y = pitch;
        pv->layer_0.target.z = yaw * 0.6f;
        pv->layer_80.target.z = yaw * 0.4f;
    }
    if (cheat_big_clank_us.unk_01 != 0) {
        pv->layer_0.factor = 2.75f;
    }
    joint_layer_drive(self, pv, 0, ka, kb);
    joint_layer_drive(self, &pv->layer_80, 1, ka, kb);
    if (self->in_view != 0 && vec_distance_squared(D_L28_001E1540_00341340, &self->position) < 1024.0f) {
        moby_ground_probe(self);
        self->shadow_range = 30;
    }
}
/* localdecomp:end func_L28_00341340 */
