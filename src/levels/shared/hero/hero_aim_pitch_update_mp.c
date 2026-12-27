#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* declared by functions of L39_00621600.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_006217C0 */

extern s32 coll_hit_moby __attribute__((section(".data")));
extern vu0_q coll_hit_point_mp[];
extern s32 hero_sequence_forced_pitch_mp(struct MpHero *, s32, f32 *);
extern f32 angle_add(f32, f32);
extern f32 vec_distance(void *, void *);
extern s32 hero_probe_forward_mp(struct MpHero *, s32, f32, f32);
extern s32 moby_is_class_type_9_mp(s32);
extern s32 hero_held_item_mp(void *);

/*
 * Sets the pitch at which the hero holds his weapon (+0xDF4, with a sideways value) when the
 * current item aims: from the ground slope, a wall or object ahead, or the hero's own pitch,
 * clamped. One item kind copies the result on to +0xD40 to +0xD88.
 */
void hero_aim_pitch_update_mp(struct MpHero *ratchet) {
    f32 pitch;
    f32 forced_pitch;
    f32 side;
    f32 probe_length;
    f32 probe_height;
    s32 item_in_hand;
    s32 aim_type;
    s32 item;

    ratchet->wading = 0;
    {
        AimPitchScrambleBuf buf;
        u8 *p = ratchet->unk_1A17;
        if (*p == 0) {
            aim_type = 0;
        } else {
            s32 n = *p;
            s32 m = n + 1;
            s32 k = ((s32)p - n) & 7;
            u8 *d = buf.b;
            s32 i;
            u32 b;
            for (i = 0; i < 24; i += 3) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf.w[0] ^= (u32)p;
            b = buf.w[1] ^ buf.w[0];
            buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
            aim_type = buf.b[4];
        }
    }
    if (aim_type == 0) return;
    if (ratchet->timer_348 != 0) return;
    if (ratchet->no_firing != 0) return;
    pitch = 0.0f;
    forced_pitch = pitch;
    hero_sequence_forced_pitch_mp(ratchet, ((u8 *)ratchet->body_moby)[0x43], &forced_pitch);
    if (forced_pitch != pitch) return;
    probe_length = ratchet->wading ? 1.5999999f : 1.3f;
    probe_height = ratchet->firing ? 0.7f : 0.57f;
    if (ratchet->look_cam_mode == 2) {
        pitch = angle_add(ratchet->look_cam_pitch, 0.17453292f);
        if (pitch > 0.34906584f) pitch = 0.34906584f;
        if (pitch < -1.3962634f) pitch = -1.3962634f;
        if (ratchet->unk_1A05 != 0) pitch = angle_add(pitch, -0.15707964f);
    } else {
        if (hero_probe_forward_mp(ratchet, 0, probe_height, probe_length)) {
            if (!(ratchet->firing && coll_hit_moby && moby_is_class_type_9_mp(coll_hit_moby))) {
                pitch = vec_distance(&ratchet->position, coll_hit_point_mp);
                pitch = (1.3f - (pitch - ratchet->radius)) / 1.3f * 1.25f * -1.2217305f;
                if (pitch > -0.5235988f) pitch = -0.5235988f;
                if (pitch < -1.2217305f) pitch = -1.2217305f;
            }
            ratchet->wading = 1;
        }
        if (ratchet->look_cam_mode == 1) {
            f32 min_pitch = -1.3962634f;
            f32 max_pitch = 0.34906584f;
            if (ratchet->wading == 0 || ratchet->look_cam_pitch < pitch) {
                pitch = ratchet->look_cam_pitch;
                if (pitch > max_pitch) {
                    pitch = max_pitch;
                } else if (pitch < min_pitch) {
                    pitch = min_pitch;
                }
                ratchet->wading = 0;
                item = hero_held_item_mp(ratchet);
                if (ratchet->unk_1A05 != 0) {
                    pitch = angle_add(pitch, -0.1134464f);
                } else {
                    s32 state2;
                    u8 *p = ratchet->state_type;
                    if (*p == 0) {
                        state2 = 0;
                    } else {
                        AimPitchScrambleBuf buf;
                        s32 n = *p;
                        s32 m = n + 1;
                        s32 k = ((s32)p - n) & 7;
                        u8 *d = buf.b;
                        s32 i;
                        for (i = 0; i < 40; i += 5) {
                            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                        }
                        buf.w[0] ^= (u32)p;
                        buf.w[1] ^= buf.w[0];
                        state2 = buf.w[1];
                    }
                    if (state2 == 0) {
                        if ((u32)(item - 3) < 2 || item == 0x13 || item == 0x12) {
                            pitch = angle_add(pitch, 0.14835298f);
                        }
                    }
                }
            }
        }
    }
    if (pitch == 0.0f) return;
    side = 0.0f;
    item_in_hand = -1;
    if (ratchet->unk_474 == 2) item_in_hand = ratchet->item_in_hand;
    if (item_in_hand == 4) {
        side = pitch * -0.00997331f;
        if (side > 0.6981317f) side = 0.6981317f;
    }
    if (ratchet->look_cam_mode == 2) {
        ratchet->unk_E34 = 0.43200004f;
        ratchet->unk_E38 = 1.296f;
    } else {
        ratchet->unk_E34 = 0.072000004f;
        ratchet->unk_E38 = 0.43200004f;
    }
    ratchet->unk_DF4 = pitch;
    ratchet->fall_tilt = side;
    {
        s32 aim_type_again;
        AimPitchScrambleBuf buf;
        u8 *p = ratchet->unk_1A17;
        if (*p == 0) {
            aim_type_again = 0;
        } else {
            s32 n = *p;
            s32 m = n + 1;
            s32 k = ((s32)p - n) & 7;
            u8 *d = buf.b;
            s32 i;
            u32 b;
            for (i = 0; i < 24; i += 3) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf.w[0] ^= (u32)p;
            b = buf.w[1] ^ buf.w[0];
            buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
            aim_type_again = buf.b[4];
        }
        if ((aim_type_again ^ 2) == 0) {
            ratchet->unk_D84 = ratchet->unk_E34;
            ratchet->unk_D88 = ratchet->unk_E38;
            ratchet->unk_D44 = ratchet->unk_DF4;
            ratchet->unk_D40 = ratchet->fall_tilt;
        }
    }
}
/* localdecomp:end func_L39_006217C0 */
