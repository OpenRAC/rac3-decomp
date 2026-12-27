#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/sound.h"

/* localdecomp:start func_L40_003F4638 */
__asm__(".extern D_L40_00241120, 16");
extern s32 *mp_local_player_count;
extern s32 net_msg_from_console(struct MsgRecord3 *msg);
extern struct Moby *moby_guber_attach(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void fill_words(void *, s32, s32);
extern s32 net_class_register(s32 id, s32 a1, s32 a2, s32 a3);
extern void moby_update_bounds(struct Moby *m);
extern void unit_spawn_hit_linked_player(struct Moby *m, s32 cls);
extern void unit_hit_linked_moby(struct Moby *m, s32 cls);
extern void shock_droid_net_update(struct Moby *m);
extern void shock_droid_net_think();

/*
 * The Shock Droid class's (0x1A1B) network create callback: attaches the moby, takes its position
 * from the message, clears the pVar from +0x1F0, sets state 0 and mode 2 and registers the class
 * callbacks.
 * @return the moby, or 0.
 */
struct Moby *shock_droid_net_create(s32 unused0, s32 unused1, struct MsgRecord3 *create_msg) {
    s32 index = create_msg->unk_18;
    s32 *msg_header = (s32 *)create_msg->unk_08;
    struct Moby *moby;
    struct ShockDroidNetVars *vars;
    s32 saved_team;
    s32 *player_count;

    moby = moby_guber_attach(0x1A1B, msg_header[1], create_msg->unk_04, net_msg_from_console(create_msg), index);
    if (moby != 0) {
        {
            struct MobyClass *class_data = moby->pclass;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= class_data->mode_flags & 0x1000;
            moby->collision = class_data->collision;
        }
        *(Vec3f *)&moby->position = *(Vec3f *)&create_msg->team;
        moby->update_dist = 0x7F;
        player_count = mp_local_player_count;
        moby->mode_flags |= 0x20;
        moby->draw_dist = 0x7F;
        vars = moby->pvar;
        if (*player_count >= 2) {
            moby->lod_dist = 1;
        }
        {
            struct MobyClass *class_data = moby->pclass;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= class_data->mode_flags & 0x1000;
            moby->collision = class_data->collision;
        }
        moby->state = 0;
        vars->unk_2A4 = 0;
        saved_team = vars->saved_team;
        fill_words(&vars->unk_1F0, 0, 0x10C);
        vars->unk_2A0 = 2;
        net_class_register(0x1A1B, (s32)shock_droid_net_update, (s32)shock_droid_net_think, (s32)shock_droid_net_create);
        vars->saved_team = saved_team;
        vars->unk_3E = 1;
        unit_spawn_hit_linked_player(moby, 0x1A1B);
        unit_hit_linked_moby(moby, 0x1A1B);
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L40_003F4638 */

/* localdecomp:start func_L40_003F47B0 */
typedef struct {
    /* 0x00 */ u8 pad[0x88];
    /* 0x88 */ s32 team_codes[1];
} TeamCodeTable;
extern struct { u8 pad[0x20C]; TeamCodeTable *p20C; } siege_match_state;
extern u8 mp_sound_state[];
extern f32 shock_droid_home_arrive_distance;
__asm__(".extern D_L40_00246F0C, 4");
extern void moby_set_colour_packed(void *, s32);
extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
extern void shock_droid_update_prelude(struct Moby *);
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

/*
 * The Shock Droid's guber update (the class's update callback): tints it by team, and states: 0
 * starts it (hover height from the ground, registers it as a target), 1 hover in place, 7 walk to
 * the spot at pVar +0x220, 2 go back home, 3 return to its anchor, 4 attack (faces the target,
 * fires the bolt shot, `shock_bolt_spawn`, at animation time), 0x63 explode. Calls
 * shock_droid_update_prelude each frame, then shock_droid_hover_step, and draws a sprite
 * (shock_droid_draw_sprite) while alive.
 * @param moby the droid.
 */
void shock_droid_net_update(struct Moby *moby) {
    struct ShockDroidNetVars *vars = moby->pvar;
    struct GuberRecord *guber = moby->guber;
    s32 uid = guber->guber_uid;
    s32 team_code;
    s32 death_sound_slot;
    s32 sound_slot;
    s32 color;
    f32 hop_yaw, home_yaw, anchor_yaw, wobble_angle;
    f32 target_distance;
    f32 r;
    f32 hop_push, home_push, anchor_push, wobble_scale;
    u8 *home_pos;
    vu0_v4 home;
    vu0_v4 point;
    u8 *yaw;

    team_code = siege_match_state.p20C->team_codes[vars->saved_team];
    guber->team_code = team_code;
    if (team_code == 0) {
        moby_set_colour_packed(moby, 0xFF4F0000);
    } else if (team_code == 1) {
        moby_set_colour_packed(moby, 0xFF00004F);
    }
    joint_layer_scale_by_flag(moby, 2, vars->node, 3.6f);
    if (vars->unk_3E == 2) {
        net_msg_send_destroy((void *)uid);
        moby_guber_destroy(moby);
        moby_set_state(moby, 0x25, -1);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        return;
    }
    shock_droid_update_prelude(moby);
    home_pos = &vars->home;
    home = *(vu0_v4 *)&vars->home;
    switch (moby->state) {
    case 0:
        moby->mode_flags |= 0x1000;
        vars->unk_230 = 0.8f;
        vars->angle = rand_angle_mp();
        qzero(&vars->unk_2B0);
        vars->angle2 = 0.041887905f;
        vars->unk_30 = vars->unk_300;
        vars->unk_58 = 15;
        vars->unk_5A = 9;
        vars->unk_238 = 0.5f;
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        moby->state = 1;
        *(vu0_v4 *)&vars->unk_1F0 = *(vu0_v4 *)&moby->position;
        r = raycast_down_height_front(&moby->position, 0, 0.5f, 0);
        if (moby->position.z - 10.0f < r) {
            vars->unk_1F0.z = raycast_down_height_front(&moby->position, 0, 0.5f, 0);
            vars->unk_246 = 1;
        } else {
            vars->unk_1F0.z = moby->position.z;
            vars->unk_246 = 0;
        }
        *(vu0_v4 *)&vars->unk_220 = *(vu0_v4 *)&vars->unk_1F0;
        vars->unk_39 = 0;
        target_registry_add(uid, siege_match_state.p20C->team_codes[vars->saved_team]);
        vars->sound_slot = -1;
        break;
    case 7:
        hop_yaw = fast_atan2(vars->unk_220.x - moby->position.x, vars->unk_220.y - moby->position.y);
        angle_spring(&moby->rotation.z, hop_yaw, 0.010053097f, 0.010053097f, 0.34906587f, vars->damping, 0);
        if (angle_between(moby->rotation.z, hop_yaw) < 0.7853982f) {
            hop_push = 0.0048f;
            vars->unk_2B0.x += fast_cos(moby->rotation.z) * hop_push;
            vars->unk_2B0.y += fast_sin(moby->rotation.z) * hop_push;
        }
        if (vec_distance_xy(&moby->position, &vars->unk_220) < 0.5f) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 3);
            }
            moby->state = 1;
        }
        goto slot;
    case 2:
        home_yaw = fast_atan2(home.x - moby->position.x, home.y - moby->position.y);
        angle_spring(&moby->rotation.z, home_yaw, 0.010053097f, 0.010053097f, 0.34906587f, vars->damping, 0);
        if (angle_between(moby->rotation.z, home_yaw) < 0.7853982f) {
            home_push = 0.008f;
            vars->unk_2B0.x += fast_cos(moby->rotation.z) * home_push;
            vars->unk_2B0.y += fast_sin(moby->rotation.z) * home_push;
        }
        if (vec_distance_xy(&moby->position, home_pos) < shock_droid_home_arrive_distance) {
            moby_set_state(moby, 4, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 3);
            }
        }
        goto slot;
    case 3:
        anchor_yaw = fast_atan2(vars->unk_1F0.x - moby->position.x, vars->unk_1F0.y - moby->position.y);
        vars->unk_230 = 0.8f;
        vars->unk_238 = 0.5f;
        angle_spring(&moby->rotation.z, anchor_yaw, 0.010053097f, 0.010053097f, 0.34906587f, vars->damping, 0);
        if (angle_between(moby->rotation.z, anchor_yaw) < 0.7853982f) {
            anchor_push = 0.008f;
            vars->unk_2B0.x += fast_cos(moby->rotation.z) * anchor_push;
            vars->unk_2B0.y += fast_sin(moby->rotation.z) * anchor_push;
        }
        if (vec_distance_xy(&moby->position, &vars->unk_1F0) < 1.0f && fabs_asm(vars->unk_1F0.z - moby->position.z) >= 3.9f) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 3);
            }
            moby->state = 1;
        }
    case 1:
    slot:
        sound_slot = vars->sound_slot;
        if (sound_slot == -1 || ((struct SoundSlot *)(mp_sound_state + (sound_slot << 7)))->owner != moby || ((struct SoundSlot *)(mp_sound_state + (sound_slot << 7)))->state == 0) {
            vars->sound_slot = moby_play_sound_mp(0, 4, moby);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            vars->unk_2C8 = 1;
        }
        yaw = &moby->rotation.z;
        angle_spring(yaw, fast_atan2(home.x - moby->position.x, home.y - moby->position.y), 0.010053097f, 0.010053097f, 0.34906587f, vars->damping, 0);
        target_distance = moby_anim_frame_number(moby);
        if (moby->prev_seq == moby->cur_seq && 9.0f <= target_distance && target_distance <= 14.0f) {
            if (vars->unk_2C8 != 0) {
                vars->unk_2C8 = 0;
                if (fabs_asm(moby->position.z - vars->home.z) < 5.0f) {
                    moby_point_position(moby, 3, &point);
                    shock_bolt_spawn(&point, moby, 0, home_pos, 1, vars->damage);
                }
            }
            r = (target_distance - 9.0f) / 5.0f;
            moby->anim_speed = 0.6f;
            vars->unk_20C = r / 3.0f;
            vars->unk_21C = (r + r) / 3.0f;
            wobble_scale = 0.25f;
            wobble_angle = rand_angle_mp();
            vars->unk_204 = fast_sin(wobble_angle) * wobble_scale * r;
            vars->unk_208 = fast_cos(wobble_angle) * wobble_scale * r;
            vars->unk_214 = fast_sin(wobble_angle) * wobble_scale * r;
            vars->unk_218 = fast_cos(wobble_angle) * wobble_scale * r;
        } else {
            moby->anim_speed = 1.0f;
        }
        if (anim_frame_reached(moby, 14.0f)) {
            vars->unk_230 = 0.8f;
            vars->unk_238 = 0.5f;
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 3);
            }
            moby->state = 3;
        }
        break;
    case 6:
        break;
    case 0x63:
        point = *(vu0_v4 *)&moby->position;
        point.z += 1.0f;
        moby_play_sound_mp(1, 0, moby);
        spawn_explosion_effects_mp(moby, &vars->unk_2B0, &point, 5, 2, 4, 2.0f, 0.0f, 2.0f, 1.0f, 9.0f, 1.0f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
        death_sound_slot = vars->sound_slot;
        if (death_sound_slot != -1 && ((struct SoundSlot *)(mp_sound_state + (death_sound_slot << 7)))->owner == moby && ((struct SoundSlot *)(mp_sound_state + (death_sound_slot << 7)))->state != 0) {
            sound_stop_mp(death_sound_slot);
        }
        vars->sound_slot = -1;
        moby_set_state(moby, 0x25, -1);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        return;
    }
    shock_droid_hover_step(moby);
    if (moby->state != 5 && (s8)moby->state >= 0) {
        color = 0x7F20FF20;
        if (moby->state == 4 || moby->state == 6) {
            color = 0x7F2828A0;
        }
        moby->glow_color = colour_lerp(moby->glow_color, color, 0.1f);
        moby_point_position(moby, 3, vars->unk_250);
        draw_callback_add(shock_droid_draw_sprite, moby);
    }
}
/* localdecomp:end func_L40_003F47B0 */

/* localdecomp:start func_L40_003F51A0 */
extern u8 mp_game_cameras[];
extern void shock_droid_net_messages(u8 *, struct Moby *);
extern s32 unit_take_damage(struct Moby *, u8 *, u8 *, s32, s32);
extern f32 vec_distance_squared(u8 *, u8 *);
extern void moby_ground_probe(struct Moby *);
/*
 * The Shock Droid update's common first part: runs its network messages
 * (shock_droid_net_messages), applies damage (unit_take_damage) and, when it is on a unit and the
 * camera is within 16, probes the ground.
 * @param moby the droid.
 */
void shock_droid_update_prelude(struct Moby *moby) {
    struct ShockDroidNetVars *vars = moby->pvar;
    u8 *unit = *(u8 * *)moby->guber;
    shock_droid_net_messages(unit, moby);
    unit_take_damage(moby, &vars->pulse, unit, 0, 0);
    if (moby->in_view != 0 && vec_distance_squared(mp_game_cameras, &moby->position) < 256.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 15;
    }
}
/* localdecomp:end func_L40_003F51A0 */
