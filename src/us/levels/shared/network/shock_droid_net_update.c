#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"

/*
 * NTSC-U version of `shock_droid_net_update` in
 * src/levels/shared/network/shock_droid_net_create.c. Constants changed from PAL to NTSC-U:
 * 0.0418879 -> 0.0349066; 0.0100531 -> 0.00698132; 0.349066 -> 0.290888; 0.0048 -> 0.00333333;
 * 0.008 -> 0.00555556.
 */
#include "vu0.h"
extern void shock_droid_net_update_us(struct Moby *m);

/* localdecomp:start func_L40_003F42F0 */
typedef struct {
    /* 0x00 */ u8 pad[0x88];
    /* 0x88 */ s32 arr[1];
} TeamCodeTable;
typedef struct {
    /* 0x00 */ u8 pad0[0xD0];
    /* 0xD0 */ u8 unk_D0;
    /* 0xD1 */ u8 padD1[0xB];
    /* 0xDC */ void *unk_DC;
} MpSoundSlot;
extern struct { u8 pad[0x20C]; TeamCodeTable *p20C; } siege_match_state_us;
extern u8 D_L40_001FE1A0[];
extern f32 shock_droid_home_arrive_distance_us;
__asm__(".extern D_L40_0024708C, 4");
extern void moby_set_colour_packed(void *, s32);
extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
extern void shock_droid_update_prelude(struct Moby *);
extern f32 func_L39_005B25C8_003F42F0(void);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 raycast_down_height_us(void *, s32, f32, s32);
extern s32 target_registry_add(s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32  angle_spring(void *, f32, f32, f32, f32, void *, s32);
extern f32 angle_between_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);
extern s32 moby_state_entered(void *);
extern f32 moby_anim_frame_number(void *);
extern void moby_point_position_us(void *, s32, void *);
extern void shock_bolt_spawn(void *, void *, s32, void *, s32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern void   spawn_explosion_effects_mp_us(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern void shock_droid_hover_step_us(void *);
extern s32 colour_lerp_us(s32, s32, f32);
extern void draw_callback_add(void *, void *);
extern void shock_droid_draw_sprite();
extern void net_msg_send_destroy_us(void *);
extern void moby_guber_destroy_us(void *);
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
void shock_droid_net_update_us(struct Moby *m) {
    struct ShockDroidNetVars *v = m->pvar;
    struct GuberRecord *net = m->guber;
    s32 uid = net->guber_uid;
    s32 t;
    s32 c;
    f32 a7, a2, a3, a4;
    f32 d;
    f32 r;
    u8 *home;
    vu0_v4 tmp;
    vu0_v4 tmp2;
    u8 *p4;

    t = siege_match_state_us.p20C->arr[v->saved_team];
    net->team_code = t;
    if (t == 0) {
        moby_set_colour_packed(m, 0xFF4F0000);
    } else if (t == 1) {
        moby_set_colour_packed(m, 0xFF00004F);
    }
    joint_layer_scale_by_flag(m, 2, v->node, 3.6f);
    if (v->unk_3E == 2) {
        net_msg_send_destroy_us((void *)uid);
        moby_guber_destroy_us(m);
        moby_set_state(m, 0x25, -1);
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(m, 1);
        return;
    }
    shock_droid_update_prelude(m);
    home = &v->home;
    tmp = *(vu0_v4 *)&v->home;
    switch (m->state) {
    case 0:
        m->mode_flags |= 0x1000;
        v->unk_230 = 0.8f;
        v->angle = func_L39_005B25C8_003F42F0();
        qzero(&v->unk_2B0);
        v->angle2 = DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME;
        v->unk_30 = v->unk_300;
        v->unk_58 = 15;
        v->unk_5A = 9;
        v->unk_238 = 0.5f;
        if (m->cur_seq != 0) {
            moby_anim_blend_us(m, 0, 0, 0);
        }
        m->state = 1;
        *(vu0_v4 *)&v->unk_1F0 = *(vu0_v4 *)&m->position;
        r = raycast_down_height_us(&m->position, 0, 0.5f, 0);
        if (m->position.z - 10.0f < r) {
            v->unk_1F0.z = raycast_down_height_us(&m->position, 0, 0.5f, 0);
            v->unk_246 = 1;
        } else {
            v->unk_1F0.z = m->position.z;
            v->unk_246 = 0;
        }
        *(vu0_v4 *)&v->unk_220 = *(vu0_v4 *)&v->unk_1F0;
        v->unk_39 = 0;
        target_registry_add(uid, siege_match_state_us.p20C->arr[v->saved_team]);
        v->sound_slot = -1;
        break;
    case 7:
        a7 = fast_atan2_us(v->unk_220.x - m->position.x, v->unk_220.y - m->position.y);
        angle_spring(&m->rotation.z, a7, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME, v->damping, 0);
        if (angle_between_us(m->rotation.z, a7) < DEG_TO_RAD(45.0f)) {
            v->unk_2B0.x += fast_cos_us(m->rotation.z) * 0.00333333341f;
            v->unk_2B0.y += fast_sin_us(m->rotation.z) * 0.00333333341f;
        }
        if (vec_distance_xy_us(&m->position, &v->unk_220) < 0.5f) {
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 3);
            }
            m->state = 1;
        }
        goto slot;
    case 2:
        a2 = fast_atan2_us(tmp.x - m->position.x, tmp.y - m->position.y);
        angle_spring(&m->rotation.z, a2, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME, v->damping, 0);
        if (angle_between_us(m->rotation.z, a2) < DEG_TO_RAD(45.0f)) {
            v->unk_2B0.x += fast_cos_us(m->rotation.z) * 0.00555555569f;
            v->unk_2B0.y += fast_sin_us(m->rotation.z) * 0.00555555569f;
        }
        if (vec_distance_xy_us(&m->position, home) < shock_droid_home_arrive_distance_us) {
            moby_set_state(m, 4, -1);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 3);
            }
        }
        goto slot;
    case 3:
        a3 = fast_atan2_us(v->unk_1F0.x - m->position.x, v->unk_1F0.y - m->position.y);
        v->unk_230 = 0.8f;
        v->unk_238 = 0.5f;
        angle_spring(&m->rotation.z, a3, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME, v->damping, 0);
        if (angle_between_us(m->rotation.z, a3) < DEG_TO_RAD(45.0f)) {
            v->unk_2B0.x += fast_cos_us(m->rotation.z) * 0.00555555569f;
            v->unk_2B0.y += fast_sin_us(m->rotation.z) * 0.00555555569f;
        }
        if (vec_distance_xy_us(&m->position, &v->unk_1F0) < 1.0f && fabs_asm(v->unk_1F0.z - m->position.z) >= 3.9f) {
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 3);
            }
            m->state = 1;
        }
    case 1:
    slot:
        if ((v->sound_slot) == -1 || ((MpSoundSlot *)(D_L40_001FE1A0 + ((v->sound_slot) << 7)))->unk_DC != m || ((MpSoundSlot *)(D_L40_001FE1A0 + ((v->sound_slot) << 7)))->unk_D0 == 0) {
            v->sound_slot = moby_play_sound_mp(0, 4, m);
        }
        break;
    case 4:
        if (moby_state_entered(m)) {
            v->unk_2C8 = 1;
        }
        p4 = &m->rotation.z;
        angle_spring(p4, fast_atan2_us(tmp.x - m->position.x, tmp.y - m->position.y), DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME, v->damping, 0);
        d = moby_anim_frame_number(m);
        if (m->prev_seq == m->cur_seq && 9.0f <= d && d <= 14.0f) {
            if (v->unk_2C8 != 0) {
                v->unk_2C8 = 0;
                if (fabs_asm(m->position.z - v->home.z) < 5.0f) {
                    moby_point_position_us(m, 3, &tmp2);
                    shock_bolt_spawn(&tmp2, m, 0, home, 1, v->damage);
                }
            }
            r = (d - 9.0f) / 5.0f;
            m->anim_speed = 0.6f;
            v->unk_20C = r / 3.0f;
            v->unk_21C = (r + r) / 3.0f;
            a4 = func_L39_005B25C8_003F42F0();
            v->unk_204 = fast_sin_us(a4) * 0.25f * r;
            v->unk_208 = fast_cos_us(a4) * 0.25f * r;
            v->unk_214 = fast_sin_us(a4) * 0.25f * r;
            v->unk_218 = fast_cos_us(a4) * 0.25f * r;
        } else {
            m->anim_speed = 1.0f;
        }
        if (anim_frame_reached_us(m, 14.0f)) {
            v->unk_230 = 0.8f;
            v->unk_238 = 0.5f;
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 3);
            }
            m->state = 3;
        }
        break;
    case 6:
        break;
    case 0x63:
        tmp2 = *(vu0_v4 *)&m->position;
        tmp2.z += 1.0f;
        moby_play_sound_mp(1, 0, m);
        spawn_explosion_effects_mp_us(m, &v->unk_2B0, &tmp2, 5, 2, 4, 2.0f, 0.0f, 2.0f, 1.0f, 9.0f, 1.0f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
        if ((v->sound_slot) != -1 && ((MpSoundSlot *)(D_L40_001FE1A0 + ((v->sound_slot) << 7)))->unk_DC == m && ((MpSoundSlot *)(D_L40_001FE1A0 + ((v->sound_slot) << 7)))->unk_D0 != 0) {
            sound_stop_mp(v->sound_slot);
        }
        v->sound_slot = -1;
        moby_set_state(m, 0x25, -1);
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(m, 1);
        return;
    }
    shock_droid_hover_step_us(m);
    if (m->state != 5 && (s8)m->state >= 0) {
        c = 0x7F20FF20;
        if (m->state == 4 || m->state == 6) {
            c = 0x7F2828A0;
        }
        m->glow_color = colour_lerp_us(m->glow_color, c, 0.1f);
        moby_point_position_us(m, 3, v->unk_250);
        draw_callback_add(shock_droid_draw_sprite, m);
    }
}
/* localdecomp:end func_L40_003F42F0 */
