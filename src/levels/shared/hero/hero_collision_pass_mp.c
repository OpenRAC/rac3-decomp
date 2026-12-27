#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"

extern s32 hero_collision_pass_mp(HeroCollisionPassView *, s32);

/* localdecomp:start func_L39_0062AE10 */
#include "vu0.h"

typedef union HeroMpProtectedValueBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} HeroMpProtectedValueBuf;


extern u8 hero_value_decode_table[];
extern struct CollResult coll_result;
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void hero_point_local_mp(struct MpHero *, f32 *, s32, f32, f32, f32);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern s32 hero_probe_capsule(void *, s32, f32, f32, void *);
extern s32 func_L01_003FDCA0(void *, s32, f32);

/* Reads a protected 16-bit value from the pool; the value is stored twice and copies that
   disagree are divided away. An unused handle reads as 0. */
static __inline__ s16 Dec16_0062AE10(u8 *handle) {
    HeroMpProtectedValueBuf buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 24; i += 3) {
        *out++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Reads a protected 32-bit value: gathers its bytes from the pool column the handle selects and
   unmasks them with the handle's address. An unused handle reads as 0. */
static __inline__ u32 Dec32_0062AE10(u8 *handle) {
    HeroMpProtectedValueBuf buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = word;
    return word;
}

/* Tests whether a protected 32-bit value equals v. */
static __inline__ s32 Is32_0062AE10(u8 *handle, u32 value) {
    return Dec32_0062AE10(handle) == value;
}

/* One collision pass for the hero: raises him by his probe height, pushes him out of the world
   up to 8 times, lowers him again and notes the contact point and ground. Returns -1 if that
   moved him more than 1.5 radii (on attempt 15 the move is clamped to one radius), else 1. */
s32 hero_collision_pass_mp(HeroCollisionPassView *ratchet, s32 attempt) {
    struct MpHero *hero_bytes = (struct MpHero *)ratchet;
    s32 tilted;
    s32 extra_layer;
    s32 coll_flags;
    s32 i;
    s32 collided;

    if (Dec16_0062AE10(hero_bytes->unk_313) != 0) {
        return 1;
    }
    {
    vu0_v4 start_pos;
    vu0_v4 probe_offset;

    start_pos = hero_bytes->position;
    qzero(&probe_offset);
    tilted = 0;
    if (vec3_dot(&hero_bytes->matrix_z, &hero_bytes->gravity_dir) > -0.92f) {
        tilted = 1;
    }
    if (hero_bytes->gravity_mode != 0 || hero_bytes->timer_33E != 0 || tilted) {
        if (hero_bytes->gravity_mode == 1 || hero_bytes->timer_33E != 0) {
            hero_point_local_mp(hero_bytes, &probe_offset.x, 0, 0.0f, 0.0f, 0.6f);
        } else {
            hero_point_local_mp(hero_bytes, &probe_offset.x, 0, 0.0f, 0.0f, hero_bytes->capsule_bottom);
        }
    } else {
        probe_offset.z = hero_bytes->capsule_bottom;
    }
    vec_add_ab(&hero_bytes->position, &hero_bytes->position, &probe_offset);

    extra_layer = 0;
    if (Is32_0062AE10(&hero_bytes->state, 0x7E) ||
        (Is32_0062AE10(&hero_bytes->state, 0x90) && Is32_0062AE10(hero_bytes->prev_state, 0x7E))) {
        extra_layer = 0xD;
    }
    coll_flags = (extra_layer << 8) | 0x24;

    for (i = 0; i < 8; i++) {
        if (hero_bytes->gravity_mode != 0 || tilted) {
            collided = coll_sphere_push(&hero_bytes->position, coll_flags, hero_bytes->radius, hero_bytes->body_moby);
            if (Dec16_0062AE10(hero_bytes->unk_312) == 0) {
                collided |= func_L01_003FDCA0(&hero_bytes->position, 0, hero_bytes->radius);
            }
        } else {
            f32 depth = hero_bytes->capsule_top - hero_bytes->capsule_bottom;
            if (depth < 0.05f) {
                depth = 0.05f;
            }
            collided = hero_probe_capsule(&hero_bytes->position, coll_flags, hero_bytes->radius, depth, hero_bytes->body_moby);
            if (Dec16_0062AE10(hero_bytes->unk_312) == 0) {
                collided |= func_L01_003FDCA0(&hero_bytes->position, 0, hero_bytes->radius);
            }
        }
        if (collided == 0) {
            break;
        }
        *(vu0_q *)&hero_bytes->position = *(vu0_q *)&coll_result.corrected;
        *(vu0_q *)&hero_bytes->wall_contact_normal = *(vu0_q *)&coll_result.normal;
        *(vu0_q *)&hero_bytes->wall_contact_point = *(vu0_q *)&coll_result.pos;
        hero_bytes->wall_hit = 1;
        *(s32 *)&hero_bytes->ground_moby = (s32)coll_result.moby;
    }

    vec_sub_ba(&hero_bytes->position, &hero_bytes->position, &probe_offset);
    {
    vu0_v4 moved;
    f32 moved_length;

    vec_sub_ba(&moved, &hero_bytes->position, &start_pos);
    moved_length = vec_length(&moved);
    if (hero_bytes->radius * 1.5f < moved_length) {
        if (attempt == 15) {
        if (moved.x > 512.0f) {
            moved.x = 512.0f;
        } else if (moved.x < -512.0f) {
            moved.x = -512.0f;
        }
        if (moved.y > 512.0f) {
            moved.y = 512.0f;
        } else if (moved.y < -512.0f) {
            moved.y = -512.0f;
        }
        if (moved.z > 512.0f) {
            moved.z = 512.0f;
        } else if (moved.z < -512.0f) {
            moved.z = -512.0f;
        }
        vec_set_length(&moved, &moved, hero_bytes->radius);
        vec_add_ab(&hero_bytes->position, &start_pos, &moved);
        }
        return -1;
    }
    }
    }
    return 1;
}
/* localdecomp:end func_L39_0062AE10 */
