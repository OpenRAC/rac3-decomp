#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/hero/hero_collision_size_update_mp.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"


/* declared by functions of L39_00622990.c, which this file was cut from */
extern u8 hero_value_decode_table[];
extern void hero_collision_size_update_mp(void *);
extern void hero_ground_probe_mp(struct MpHero *);

/* localdecomp:start func_L39_00623FB8 */
extern f32 approach_float(f32 *, f32, f32);
extern f32 game_spring(f32, f32, f32, f32, void *, void *);
extern f32 vec_distance_xy(void *, void *);


/*
 * Sets the targets of the hero's three collision sizes (probably) from the table, adjusted for
 * special states, and eases the current values towards them.
 */
void hero_collision_size_update_mp(void *hero_arg) {
    struct MpHero *ratchet = hero_arg;
    HeroCollisionSizeUpdateView raw;
    struct HeroCollisionSizeSizes *sizes = ratchet->unk_2520;

    ratchet->capsule_top_target = sizes->capsule_top_target;
    ratchet->capsule_bottom_target = sizes->capsule_bottom_target;
    ratchet->radius_target = sizes->rate;
    if ((({
        u8 *q = ratchet->state_type;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 4) == 0) {
        if (ratchet->jump_push_frames < ratchet->state_timer && ratchet->past_jump_apex == 0) {
            ratchet->capsule_bottom_target = ratchet->jump_capsule_bottom;
        }
    } else if ((({
        u8 *q = &ratchet->state;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 6) == 0) {
        ratchet->capsule_bottom_target = ((vu0_v4 *) ratchet->unk_2520)[1].w;
    } else if ((({
        u8 *q = &ratchet->state;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 4) == 0 || ratchet->unk_24FD != 0) {
        ratchet->capsule_top_target = 0.8f - ((vu0_v4 *) ratchet->unk_2520)[1].x;
    } else if ((({
        u8 *q = &ratchet->state;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 0x7E) == 0) {
        ratchet->radius_target = 0.8f;
    }
    if (ratchet->wall_hit == 0 || (({
        u8 *q = ratchet->prev_state_type;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 0x12) == 0 || (({
        u8 *q = ratchet->prev_state_type2;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 0x12) == 0 ||
        ratchet->capsule_bottom < ((vu0_v4 *) ratchet->unk_2520)[1].z - 0.17f || (({
        u8 *q = ratchet->state_type;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 0x11) == 0 ||
        ratchet->unk_374 != 0 || vec_distance_xy(&ratchet->wall_contact_point, &ratchet->position) > ratchet->radius * 0.5f) {
        approach_float(&ratchet->capsule_top, ratchet->capsule_top_target, 0.024f);
        approach_float(&ratchet->capsule_bottom, ratchet->capsule_bottom_target, 0.024f);
        game_spring(ratchet->radius_target, 0.028800001f, 0.43200004f, 0.080000006f, &ratchet->radius, ratchet->unk_1F8);
    }
}
/* localdecomp:end func_L39_00623FB8 */

/* localdecomp:start func_L39_006244E0 */


extern s32 frame_count_mp;
extern struct CollResult coll_result;
extern void hero_move_mp(struct MpHero *);
extern s32 hero_probe_forward_mp(struct MpHero *, void *, f32, f32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern s32 moby_is_class_type_9_mp(void *);

/*
 * When the protected byte is 0, runs `hero_move_mp` and, every third frame (staggered per player),
 * probes the ground below the hero: records its slope and whether it is on an object.
 */
void hero_ground_probe_mp(struct MpHero *ratchet) {
    u8 *slot = ratchet->unk_1A18;
    u8 value;

    if (*slot == 0) {
        value = 0;
    } else {
        HeroStateStandHeroValueDecodeBuffer raw;
        u32 a;
        u32 b;
        s32 n;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;

        n = *slot;
        k = ((u32)slot - n) & 7;
        m = n + 1;
        d = raw.b;
        for (i = 0; i < 24; i += 3) {
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        a = raw.w[0] ^ (u32)slot;
        b = raw.w[1] ^ a;
        raw.w[0] = a;
        raw.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        value = raw.b[4];
    }
    if (value == 0) {
        hero_move_mp(ratchet);
        if ((frame_count_mp + ratchet->local_player) % 3 == 0) {
            ratchet->wall_is_crate = 0;
            ratchet->wall_is_moby = 0;
            ratchet->wall_probe_distance = 4.0f;
            if (hero_probe_forward_mp(ratchet, &ratchet->wall_probe_distance, 0.7f, 4.0f) != 0) {
                ratchet->wall_normal_pitch = fast_atan2(coll_result.normal.z, vec_length_xy(((u8 *)&coll_result.normal)));
                if ((void *)coll_result.moby != 0) {
                    ratchet->wall_is_moby = 1;
                    if (moby_is_class_type_9_mp((void *)coll_result.moby) != 0) {
                        ratchet->wall_is_crate = 1;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006244E0 */
