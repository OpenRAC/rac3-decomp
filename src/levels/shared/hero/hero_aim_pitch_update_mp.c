#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00621600.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_006217C0 */
/* log: v1 (shared locals across the three decode blocks) 127 diff, of which ~1 nop before div.s
   (needs config/levels/divs_nops.txt row, not mine to add). v2: per-block locals. */
typedef union AimPitchScrambleBuf {
    u8 b[8];
    u32 w[2];
} AimPitchScrambleBuf;

typedef int u128_6217C0 __attribute__((mode(TI)));
extern u8 hero_value_decode_table[];
extern s32 coll_hit_moby __attribute__((section(".data")));
extern u128_6217C0 coll_hit_point_mp[];
extern s32 hero_sequence_forced_pitch_mp(u8 *, s32, f32 *);
extern f32 angle_add(f32, f32);
extern f32 vec_distance(void *, void *);
extern s32 hero_probe_forward_mp(u8 *, s32, f32, f32);
extern s32 moby_is_class_type_9_mp(s32);
extern s32 hero_held_item_mp(void *);

/* Sets the pitch at which the hero holds his weapon (+0xDF4, with a sideways value at +0xDF0)
   when the current item aims: from the ground slope, a wall or object ahead, or the hero's own
   pitch, clamped. One item kind copies the result on to +0xD40 to +0xD88. */
void hero_aim_pitch_update_mp(u8 *ratchet) {
    f32 pitch;
    f32 forced_pitch;
    f32 side;
    f32 probe_length;
    f32 probe_height;
    s32 item_in_hand;
    s32 aim_type;
    s32 item;

    ratchet[0x1A08] = 0;
    {
        AimPitchScrambleBuf buf;
        u8 *p = ratchet + 0x1A17;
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
    if (*(s16 *)(ratchet + 0x348) != 0) return;
    if (ratchet[0x1A0B] != 0) return;
    pitch = 0.0f;
    forced_pitch = pitch;
    hero_sequence_forced_pitch_mp(ratchet, (*(u8 **)(ratchet + 0x2524))[0x43], &forced_pitch);
    if (forced_pitch != pitch) return;
    probe_length = ratchet[0x1A08] ? 1.5999999f : 1.3f;
    probe_height = ratchet[0x1A07] ? 0.7f : 0.57f;
    if (*(s32 *)(ratchet + 0x1310) == 2) {
        pitch = angle_add(*(f32 *)(ratchet + 0x1200), 0.17453292f);
        if (pitch > 0.34906584f) pitch = 0.34906584f;
        if (pitch < -1.3962634f) pitch = -1.3962634f;
        if (ratchet[0x1A05] != 0) pitch = angle_add(pitch, -0.15707964f);
    } else {
        if (hero_probe_forward_mp(ratchet, 0, probe_height, probe_length)) {
            if (!(ratchet[0x1A07] && coll_hit_moby && moby_is_class_type_9_mp(coll_hit_moby))) {
                pitch = vec_distance(ratchet + 0xA0, coll_hit_point_mp);
                pitch = (1.3f - (pitch - *(f32 *)(ratchet + 0x1F4))) / 1.3f * 1.25f * -1.2217305f;
                if (pitch > -0.5235988f) pitch = -0.5235988f;
                if (pitch < -1.2217305f) pitch = -1.2217305f;
            }
            ratchet[0x1A08] = 1;
        }
        if (*(s32 *)(ratchet + 0x1310) == 1) {
            f32 min_pitch = -1.3962634f;
            f32 max_pitch = 0.34906584f;
            if (ratchet[0x1A08] == 0 || *(f32 *)(ratchet + 0x1200) < pitch) {
                pitch = *(f32 *)(ratchet + 0x1200);
                if (pitch > max_pitch) {
                    pitch = max_pitch;
                } else if (pitch < min_pitch) {
                    pitch = min_pitch;
                }
                ratchet[0x1A08] = 0;
                item = hero_held_item_mp(ratchet);
                if (ratchet[0x1A05] != 0) {
                    pitch = angle_add(pitch, -0.1134464f);
                } else {
                    s32 state2;
                    u8 *p = ratchet + 0x19E6;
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
    if (*(s32 *)(ratchet + 0x474) == 2) item_in_hand = *(s32 *)(ratchet + 0x478);
    if (item_in_hand == 4) {
        side = pitch * -0.00997331f;
        if (side > 0.6981317f) side = 0.6981317f;
    }
    if (*(s32 *)(ratchet + 0x1310) == 2) {
        *(f32 *)(ratchet + 0xE34) = 0.43200004f;
        *(f32 *)(ratchet + 0xE38) = 1.296f;
    } else {
        *(f32 *)(ratchet + 0xE34) = 0.072000004f;
        *(f32 *)(ratchet + 0xE38) = 0.43200004f;
    }
    *(f32 *)(ratchet + 0xDF4) = pitch;
    *(f32 *)(ratchet + 0xDF0) = side;
    {
        s32 aim_type_again;
        AimPitchScrambleBuf buf;
        u8 *p = ratchet + 0x1A17;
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
            *(f32 *)(ratchet + 0xD84) = *(f32 *)(ratchet + 0xE34);
            *(f32 *)(ratchet + 0xD88) = *(f32 *)(ratchet + 0xE38);
            *(f32 *)(ratchet + 0xD44) = *(f32 *)(ratchet + 0xDF4);
            *(f32 *)(ratchet + 0xD40) = *(f32 *)(ratchet + 0xDF0);
        }
    }
}
/* localdecomp:end func_L39_006217C0 */
