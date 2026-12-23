#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L40_003F4638 */
typedef struct { f32 x, y, z; } V3_003F4638;
__asm__(".extern D_L40_00241120, 16");
extern s32 *mp_local_player_count;
extern s32 net_msg_from_console(u8 *msg);
extern u8 *moby_guber_attach(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void fill_words(void *, s32, s32);
extern s32 net_class_register(s32 id, s32 a1, s32 a2, s32 a3);
extern void moby_update_bounds(u8 *m);
extern void unit_spawn_hit_linked_player(u8 *m, s32 cls);
extern void unit_hit_linked_moby(u8 *m, s32 cls);
extern void shock_droid_net_update(u8 *m);
extern void shock_droid_net_think();

/* shock_droid_net_create: the Shock Droid class's (0x1A1B) network create callback: attaches the moby, takes its position from the message (+0x1C), clears the pVar from +0x1F0, sets state 0 and mode 2 and registers the class callbacks.
 * @return the moby, or 0 */
u8 *shock_droid_net_create(s32 unused0, s32 unused1, u8 *create_msg) {
    s32 index = *(s32 *)(create_msg + 0x18);
    s32 *msg_header = (s32 *)(create_msg + 8);
    u8 *moby;
    u8 *vars;
    s32 saved_team;
    s32 *player_count;

    moby = moby_guber_attach(0x1A1B, msg_header[1], *(s32 *)(create_msg + 4), net_msg_from_console(create_msg), index);
    if (moby != 0) {
        {
            u8 *class_data = *(u8 **)(moby + 0x24);
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            *(u16 *)(moby + 0x34) |= *(u16 *)(class_data + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(class_data + 0x10);
        }
        *(V3_003F4638 *)(moby + 0x10) = *(V3_003F4638 *)(create_msg + 0x1C);
        *(u8 *)(moby + 0x30) = 0x7F;
        player_count = mp_local_player_count;
        *(u16 *)(moby + 0x34) |= 0x20;
        *(u16 *)(moby + 0x32) = 0x7F;
        vars = *(u8 **)(moby + 0x68);
        if (*player_count >= 2) {
            *(u8 *)(moby + 0x62) = 1;
        }
        {
            u8 *class_data = *(u8 **)(moby + 0x24);
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            *(u16 *)(moby + 0x34) |= *(u16 *)(class_data + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(class_data + 0x10);
        }
        *(u8 *)(moby + 0x20) = 0;
        *(s32 *)(vars + 0x2A4) = 0;
        saved_team = *(s32 *)(vars + 0x2AC);
        fill_words(vars + 0x1F0, 0, 0x10C);
        *(s32 *)(vars + 0x2A0) = 2;
        net_class_register(0x1A1B, (s32)shock_droid_net_update, (s32)shock_droid_net_think, (s32)shock_droid_net_create);
        *(s32 *)(vars + 0x2AC) = saved_team;
        *(u8 *)(vars + 0x3E) = 1;
        unit_spawn_hit_linked_player(moby, 0x1A1B);
        unit_hit_linked_moby(moby, 0x1A1B);
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L40_003F4638 */

/* localdecomp:start func_L40_003F47B0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003F47B0;
typedef struct { u8 pad[0x88]; s32 team_codes[1]; } TeamCodeTable;
typedef struct { u8 pad0[0xD0]; u8 in_use; u8 padD1[0xB]; void *owner; } MpSoundSlot;
extern struct { u8 pad[0x20C]; TeamCodeTable *p20C; } siege_match_state;
extern u8 mp_sound_state[];
extern f32 shock_droid_home_arrive_distance;
__asm__(".extern D_L40_00246F0C, 4");
extern void moby_set_colour_packed(void *, s32);
extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
extern void shock_droid_update_prelude(u8 *);
extern f32 rand_angle_mp(void);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, f32, s32);
extern s32 target_registry_add(s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32  angle_spring(void *, f32, f32, f32, f32, void *, s32);
extern f32 angle_between(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);
extern s32 moby_state_entered(void *);
extern f32 moby_anim_frame_number(void *);
extern void moby_point_position(void *, s32, void *);
extern void shock_bolt_spawn(void *, void *, s32, void *, s32, f32);
extern s32 anim_frame_reached(void *, f32);
extern void   spawn_explosion_effects_mp(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern void shock_droid_hover_step(void *);
extern s32 colour_lerp(s32, s32, f32);
extern void draw_callback_add(void *, void *);
extern void shock_droid_draw_sprite();
extern void net_msg_send_destroy(void *);
extern void moby_guber_destroy(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);

/* shock_droid_net_update: the Shock Droid's guber update (the class's update callback): tints it by team, and states: 0 starts it (hover height from the ground, registers it as a target), 1 hover in place,
 * 7 walk to the spot at pVar +0x220, 2 go back home (+0x2D0), 3 return to its anchor (+0x1F0), 4 attack (faces the target, fires the bolt shot, `shock_bolt_spawn`, at animation time), 0x63 explode.
 * Calls shock_droid_update_prelude each frame, then shock_droid_hover_step, and draws a sprite (shock_droid_draw_sprite) while alive.
 * @param moby the droid */
void shock_droid_net_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 *guber = *(s32 **)(moby + 0x90);
    s32 uid = *guber;
    s32 team_code;
    s32 death_sound_slot;
    s32 sound_slot;
    s32 color;
    f32 hop_yaw, home_yaw, anchor_yaw, wobble_angle;
    f32 target_distance;
    f32 r;
    f32 hop_push, home_push, anchor_push, wobble_scale;
    u8 *home_pos;
    V_003F47B0 home;
    V_003F47B0 point;
    u8 *yaw;

    team_code = siege_match_state.p20C->team_codes[*(s32 *)(vars + 0x2AC)];
    guber[6] = team_code;
    if (team_code == 0) {
        moby_set_colour_packed(moby, 0xFF4F0000);
    } else if (team_code == 1) {
        moby_set_colour_packed(moby, 0xFF00004F);
    }
    joint_layer_scale_by_flag(moby, 2, vars + 0x260, 3.6f);
    if (vars[0x3E] == 2) {
        net_msg_send_destroy((void *)uid);
        moby_guber_destroy(moby);
        moby_set_state(moby, 0x25, -1);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        return;
    }
    shock_droid_update_prelude(moby);
    home_pos = vars + 0x2D0;
    home = *(V_003F47B0 *)(vars + 0x2D0);
    switch (moby[0x20]) {
    case 0:
        *(u16 *)(moby + 0x34) |= 0x1000;
        *(f32 *)(vars + 0x230) = 0.8f;
        *(f32 *)(vars + 0x234) = rand_angle_mp();
        qzero(vars + 0x2B0);
        *(f32 *)(vars + 0x23C) = 0.041887905f;
        *(f32 *)(vars + 0x30) = *(f32 *)(vars + 0x300);
        vars[0x58] = 15;
        vars[0x5A] = 9;
        *(f32 *)(vars + 0x238) = 0.5f;
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        moby[0x20] = 1;
        *(V_003F47B0 *)(vars + 0x1F0) = *(V_003F47B0 *)(moby + 0x10);
        r = raycast_down_height_front(moby + 0x10, 0, 0.5f, 0);
        if (*(f32 *)(moby + 0x18) - 10.0f < r) {
            *(f32 *)(vars + 0x1F8) = raycast_down_height_front(moby + 0x10, 0, 0.5f, 0);
            *(s16 *)(vars + 0x246) = 1;
        } else {
            *(f32 *)(vars + 0x1F8) = *(f32 *)(moby + 0x18);
            *(s16 *)(vars + 0x246) = 0;
        }
        *(V_003F47B0 *)(vars + 0x220) = *(V_003F47B0 *)(vars + 0x1F0);
        vars[0x39] = 0;
        target_registry_add(uid, siege_match_state.p20C->team_codes[*(s32 *)(vars + 0x2AC)]);
        *(s32 *)(vars + 0x2CC) = -1;
        break;
    case 7:
        hop_yaw = fast_atan2(*(f32 *)(vars + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(vars + 0x224) - *(f32 *)(moby + 0x14));
        angle_spring(moby + 0xF8, hop_yaw, 0.010053097f, 0.010053097f, 0.34906587f, vars + 0x240, 0);
        if (angle_between(*(f32 *)(moby + 0xF8), hop_yaw) < 0.7853982f) {
            hop_push = 0.0048f;
            *(f32 *)(vars + 0x2B0) += fast_cos(*(f32 *)(moby + 0xF8)) * hop_push;
            *(f32 *)(vars + 0x2B4) += fast_sin(*(f32 *)(moby + 0xF8)) * hop_push;
        }
        if (vec_distance_xy(moby + 0x10, vars + 0x220) < 0.5f) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 3);
            }
            moby[0x20] = 1;
        }
        goto slot;
    case 2:
        home_yaw = fast_atan2(home.x - *(f32 *)(moby + 0x10), home.y - *(f32 *)(moby + 0x14));
        angle_spring(moby + 0xF8, home_yaw, 0.010053097f, 0.010053097f, 0.34906587f, vars + 0x240, 0);
        if (angle_between(*(f32 *)(moby + 0xF8), home_yaw) < 0.7853982f) {
            home_push = 0.008f;
            *(f32 *)(vars + 0x2B0) += fast_cos(*(f32 *)(moby + 0xF8)) * home_push;
            *(f32 *)(vars + 0x2B4) += fast_sin(*(f32 *)(moby + 0xF8)) * home_push;
        }
        if (vec_distance_xy(moby + 0x10, home_pos) < shock_droid_home_arrive_distance) {
            moby_set_state(moby, 4, -1);
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 3);
            }
        }
        goto slot;
    case 3:
        anchor_yaw = fast_atan2(*(f32 *)(vars + 0x1F0) - *(f32 *)(moby + 0x10), *(f32 *)(vars + 0x1F4) - *(f32 *)(moby + 0x14));
        *(f32 *)(vars + 0x230) = 0.8f;
        *(f32 *)(vars + 0x238) = 0.5f;
        angle_spring(moby + 0xF8, anchor_yaw, 0.010053097f, 0.010053097f, 0.34906587f, vars + 0x240, 0);
        if (angle_between(*(f32 *)(moby + 0xF8), anchor_yaw) < 0.7853982f) {
            anchor_push = 0.008f;
            *(f32 *)(vars + 0x2B0) += fast_cos(*(f32 *)(moby + 0xF8)) * anchor_push;
            *(f32 *)(vars + 0x2B4) += fast_sin(*(f32 *)(moby + 0xF8)) * anchor_push;
        }
        if (vec_distance_xy(moby + 0x10, vars + 0x1F0) < 1.0f && fabs_asm(*(f32 *)(vars + 0x1F8) - *(f32 *)(moby + 0x18)) >= 3.9f) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 3);
            }
            moby[0x20] = 1;
        }
    case 1:
    slot:
        sound_slot = *(s32 *)(vars + 0x2CC);
        if (sound_slot == -1 || ((MpSoundSlot *)(mp_sound_state + (sound_slot << 7)))->owner != moby || ((MpSoundSlot *)(mp_sound_state + (sound_slot << 7)))->in_use == 0) {
            *(s32 *)(vars + 0x2CC) = moby_play_sound_mp(0, 4, moby);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            *(s32 *)(vars + 0x2C8) = 1;
        }
        yaw = moby + 0xF8;
        angle_spring(yaw, fast_atan2(home.x - *(f32 *)(moby + 0x10), home.y - *(f32 *)(moby + 0x14)), 0.010053097f, 0.010053097f, 0.34906587f, vars + 0x240, 0);
        target_distance = moby_anim_frame_number(moby);
        if (moby[0x42] == moby[0x43] && 9.0f <= target_distance && target_distance <= 14.0f) {
            if (*(s32 *)(vars + 0x2C8) != 0) {
                *(s32 *)(vars + 0x2C8) = 0;
                if (fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(vars + 0x2D8)) < 5.0f) {
                    moby_point_position(moby, 3, &point);
                    shock_bolt_spawn(&point, moby, 0, home_pos, 1, *(f32 *)(vars + 0x304));
                }
            }
            r = (target_distance - 9.0f) / 5.0f;
            *(f32 *)(moby + 0x48) = 0.6f;
            *(f32 *)(vars + 0x20C) = r / 3.0f;
            *(f32 *)(vars + 0x21C) = (r + r) / 3.0f;
            wobble_scale = 0.25f;
            wobble_angle = rand_angle_mp();
            *(f32 *)(vars + 0x204) = fast_sin(wobble_angle) * wobble_scale * r;
            *(f32 *)(vars + 0x208) = fast_cos(wobble_angle) * wobble_scale * r;
            *(f32 *)(vars + 0x214) = fast_sin(wobble_angle) * wobble_scale * r;
            *(f32 *)(vars + 0x218) = fast_cos(wobble_angle) * wobble_scale * r;
        } else {
            *(f32 *)(moby + 0x48) = 1.0f;
        }
        if (anim_frame_reached(moby, 14.0f)) {
            *(f32 *)(vars + 0x230) = 0.8f;
            *(f32 *)(vars + 0x238) = 0.5f;
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, 3);
            }
            moby[0x20] = 3;
        }
        break;
    case 6:
        break;
    case 0x63:
        point = *(V_003F47B0 *)(moby + 0x10);
        point.z += 1.0f;
        moby_play_sound_mp(1, 0, moby);
        spawn_explosion_effects_mp(moby, vars + 0x2B0, &point, 5, 2, 4, 2.0f, 0.0f, 2.0f, 1.0f, 9.0f, 1.0f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
        death_sound_slot = *(s32 *)(vars + 0x2CC);
        if (death_sound_slot != -1 && ((MpSoundSlot *)(mp_sound_state + (death_sound_slot << 7)))->owner == moby && ((MpSoundSlot *)(mp_sound_state + (death_sound_slot << 7)))->in_use != 0) {
            sound_stop_mp(death_sound_slot);
        }
        *(s32 *)(vars + 0x2CC) = -1;
        moby_set_state(moby, 0x25, -1);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        return;
    }
    shock_droid_hover_step(moby);
    if (moby[0x20] != 5 && (s8)moby[0x20] >= 0) {
        color = 0x7F20FF20;
        if (moby[0x20] == 4 || moby[0x20] == 6) {
            color = 0x7F2828A0;
        }
        *(s32 *)(moby + 0x78) = colour_lerp(*(s32 *)(moby + 0x78), color, 0.1f);
        moby_point_position(moby, 3, vars + 0x250);
        draw_callback_add(shock_droid_draw_sprite, moby);
    }
}
/* localdecomp:end func_L40_003F47B0 */

/* localdecomp:start func_L40_003F51A0 */
extern u8 mp_game_cameras[];
extern void shock_droid_net_messages(u8 *, u8 *);
extern s32 unit_take_damage(u8 *, u8 *, u8 *, s32, s32);
extern f32 vec_distance_squared(u8 *, u8 *);
extern void moby_ground_probe(u8 *);
/* shock_droid_update_prelude: the Shock Droid update's common first part: runs its network messages (shock_droid_net_messages), applies damage (unit_take_damage) and, when it is on a unit and the camera is within 16, probes the ground.
 * @param moby the droid */
void shock_droid_update_prelude(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 *unit = **(u8 ***)(moby + 144);
    shock_droid_net_messages(unit, moby);
    unit_take_damage(moby, vars + 304, unit, 0, 0);
    if (moby[49] != 0 && vec_distance_squared(mp_game_cameras, moby + 16) < 256.0f) {
        moby_ground_probe(moby);
        moby[111] = 15;
    }
}
/* localdecomp:end func_L40_003F51A0 */
