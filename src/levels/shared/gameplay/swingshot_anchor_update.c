#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L40_00413978 */

typedef union { u8 b[8]; u32 w[2]; } DecodeBuffer;
typedef struct {
    s32 target;
    s32 path;
    u8 p8[4];
    s32 sound;
    vu0_v4 push[8];
    vu0_v4 spot[8];
    s32 a110[8];
    s32 step[8];
    s32 camera_volume_active[8];
    s32 camera_volume[8];
    u8 *owner[8];
    f32 len[8];
} SwingshotAnchorVars;
typedef struct { u8 p0[0xD0]; u8 in_use; u8 pD1[0xB]; u8 *owner; } SwingSoundSlotView;

extern s32 game_mode_current;
extern u8 *level_cuboids_l40;
__asm__(".extern D_L40_00248500, 4");
extern u8 *moby_array;
__asm__(".extern D_L40_0024845C, 4");
extern u8 mp_sound_state[];
extern u8 *mp_player_table[] __attribute__((section(".sdata")));
extern u8 scramble_table[];
extern f32 swingshot_anchor_ring_radii[] __attribute__((section(".sdata")));
extern f32 swingshot_anchor_ring_angles[] __attribute__((section(".sdata")));

/* Unscrambles the byte-keyed value stored at q: gathers 8 bytes from a table picked by the key
   byte and the address, XORs them with the address and returns the second word; 0 when the key
   byte is 0. */
static __inline__ u32 decode_00413978(u8 *field) {
    DecodeBuffer buf;
    s32 key, phase, base, i;
    u8 *out;
    u32 a, b;

    if (*field == 0) return 0;
    key = *field;
    phase = ((u32)field - key) & 7;
    base = key + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = scramble_table[base + ((phase + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)field;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* swingshot_anchor_update: Moby update of a swing anchor that players grab (probably the Swingshot point; the name is a guess from the tutorial hint 0x13 it shows).
 * State 0 points it at its target moby or path point, state 1 plays its sound and, for each of the 8 players: when the player has this moby as its lock (+0x2CC) it fixes the grab point (`moby_link_position_get`), shows the hint and
 * (on button state 0x83 and team 0) moves the grab spot round a ring of 12 steps; for a player already attached it pulls the player towards the spot (velocity set to a push vector of length len - 0.5).
 * The static helper decodes a scrambled byte of the player struct (+0x19E4).
 * @param m the anchor moby.
 */
void swing_anchor_update_mp(u8 *moby) {
    extern void moby_remove(void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 vec_length_xy(void *);
    extern f32 vec_distance_xy(void *, void *);
    extern f32 vec3_dot(void *, void *);
    extern void set_vector_length_xy(void *, void *, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void moby_set_state(void *, s32, s32);
    extern s32 moby_play_sound_mp(s32, s32, void *);
    extern void camera_volume_remove(s32, s32);
    extern void moby_link_position_get(void *, void *);
    extern s32 mp_profile_flag_test(void *, s32);
    extern void help_show_mp(void *, s32);
    extern void moby_triangle_glare_spawn(void *);
    SwingshotAnchorVars *anchor = *(SwingshotAnchorVars **)(moby + 0x68);
    s32 i;
    s32 j;
    u8 *target_record;
    f32 half;

    if (game_mode_current == 2) {
        return;
    }
    switch (moby[0x20]) {
    case 0:
        if (anchor->target != -1) {
            target_record = (u8 *)(anchor->target * 128 + (s32)level_cuboids_l40);
            *(f32 *)(moby + 0xF8) = fast_atan2(*(f32 *)(moby + 0x10) - *(f32 *)(target_record + 0x30),
                                               *(f32 *)(moby + 0x14) - *(f32 *)(target_record + 0x34));
        } else if (anchor->path == anchor->target) {
            moby_remove(moby);
            return;
        } else {
            target_record = (u8 *)((anchor->path << 8) + (s32)moby_array);
            *(f32 *)(moby + 0xF8) = fast_atan2(*(f32 *)(moby + 0x10) - *(f32 *)(target_record + 0x10),
                                               *(f32 *)(moby + 0x14) - *(f32 *)(target_record + 0x14));
        }
        *(u16 *)(moby + 0x34) |= 0x2000;
        for (j = 0; j < 8; j++) {
            anchor->step[j] = (*(s16 *)(moby + 0xB2) + j) % 8;
            anchor->a110[j] = -1;
            anchor->camera_volume[j] = 0;
            anchor->owner[j] = 0;
        }
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0x80;
        moby[0x62] = 0x40;
        anchor->sound = -1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (anchor->sound == -1 || ((SwingSoundSlotView *)(mp_sound_state + (anchor->sound << 7)))->owner != moby
            || ((SwingSoundSlotView *)(mp_sound_state + (anchor->sound << 7)))->in_use == 0) {
            anchor->sound = moby_play_sound_mp(0, 4, moby);
        }
        half = 0.5f;
        for (i = 0; i < 8; i++) {
            u8 *player = mp_player_table[i];
            f32 pull_length, distance;

            if (player == 0) {
                continue;
            }
            if (anchor->owner[i] == player) {
                if ((decode_00413978(player + 0x19E4) ^ 0x83) == 0) {
                    vu0_v4 offset;

                    pull_length = vec_length_xy(&anchor->push[i]);
                    if (vec_distance_xy(player + 0xA0, &anchor->spot[i]) < half) {
                        pull_length = 0.0f;
                    } else {
                        distance = 0.0f;
                        if (pull_length != distance) {
                            vec_sub_ba(&offset, &anchor->spot[i], player + 0xA0);
                            offset.z = distance;
                            if (vec3_dot(&offset, &anchor->push[i]) < distance) {
                                pull_length = 0.0f;
                            }
                        }
                    }
                    set_vector_length_xy(&anchor->push[i], &anchor->push[i], pull_length - anchor->len[i]);
                    set_vector_length_xy(player + 0x120, player + 0x120, 0.0f);
                    *(vu0_v4 *)(player + 0x130) = *(vu0_v4 *)((u8 *)anchor->push + i * 16);
                    *(f32 *)(player + 0x13C) = 0.0f;
                } else {
                    if (anchor->camera_volume_active[i] != 0) {
                        *(s16 *)(anchor->camera_volume[i] + 0x1A) = 0;
                        if (player[0x1A14] != 0) {
                            camera_volume_remove(player[0x24C9], anchor->camera_volume[i]);
                        }
                        anchor->camera_volume_active[i] = 0;
                    }
                    anchor->owner[i] = 0;
                }
                continue;
            }
            if (*(u8 **)(player + 0x2CC) == moby) {
                moby_link_position_get(moby, &anchor->spot[i]);
                *(f32 *)(player + 0x2498) = (anchor->spot[i].z - *(f32 *)(player + 0xA8)) + 6.0f;
                if (mp_profile_flag_test(player, 0x13) == 0) {
                    help_show_mp(player, 0x13);
                }
            }
            if ((decode_00413978(player + 0x19E4) ^ 0x83) == 0 && *(u8 **)(player + 0x2CC) == moby && *(s32 *)(player + 0x2F0) == 0) {
                vu0_v4 offset;
                vu0_v4 to_spot;

                moby_play_sound_mp(1, 0, moby);
                if (++anchor->step[i] >= 12) {
                    anchor->step[i] = 0;
                }
                distance = swingshot_anchor_ring_radii[anchor->step[i] % 4];
                offset.x = fast_cos(swingshot_anchor_ring_angles[anchor->step[i]]) * distance;
                offset.y = fast_sin(swingshot_anchor_ring_angles[anchor->step[i]]) * distance;
                offset.z = 0.0f;
                vec_add_ba(&anchor->spot[i], &anchor->spot[i], &offset);
                distance = vec_distance_xy(player + 0xA0, &anchor->spot[i]);
                pull_length = *(f32 *)(player + 0x249C);
                pull_length = pull_length * 0.000400000019f;
                pull_length = pull_length * distance;
                pull_length = pull_length * half;
                pull_length = pull_length / *(f32 *)(player + 0x2498);
                vec_sub_ab(&to_spot, &anchor->spot[i], player + 0xA0);
                to_spot.z = 0.0f;
                set_vector_length_xy(&anchor->push[i], &to_spot, sqrt_asm((pull_length + pull_length) * distance));
                set_vector_length_xy(player + 0x120, player + 0x120, 0.0f);
                anchor->len[i] = pull_length;
                anchor->owner[i] = player;
            }
        }
        break;
    }
    if (moby[0x31] != 0) {
        moby_triangle_glare_spawn(moby);
    }
}
/* localdecomp:end func_L40_00413978 */
