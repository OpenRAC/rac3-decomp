#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L39_00622990 */

extern u8 hero_value_decode_table[];
extern void camera_moby_collision_restore(s32);
extern void camera_moby_collision_disable(s32);
extern s32 hero_gravity_mode_mp(void *);
extern void hero_trail_push_mp(void *);
extern void matrix_from_angles(void *, void *);
extern void mat4_identity(void *);
extern void matrix_transpose_rotation(void *, void *);
extern void hero_collision_size_update_mp(void *);
extern void hero_ground_probe_mp(struct MpHero *);
extern void hero_update_timers_mp(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void hero_take_damage_mp(void *, s32);
extern void hero_die_mp(void *, s32);

typedef union Buf_00622990 {
    u8 b[8];
    u32 w[2];
} Buf_00622990;

typedef struct {
    u8 pad0[0x2C];
    void (*unk_2C)(void *);
    u8 pad30[4];
    void (*unk_34)(void *, s32, s32, s32, s32);
} Vt_00622990;

typedef struct {
    u8 pad0[0x1FC0];
    f32 ring[32];
    u8 pad2040[0x300];
    s32 idx;
    s32 cnt;
} HeroYawTrailView;


/* Runs one hero's per-frame update: saves the old position, calls the class update, records yaw
   and position trails, rebuilds its matrices, updates collision size and ground, and for a local
   hero checks the movement line for a collision that puts him into state 0x76. */
void hero_update_mp(struct MpHero *ratchet) {
    vu0_q old_point[1];
    Buf_00622990 raw;
    u8 *matrix;
    u8 *inverse_matrix;

    if (ratchet->is_local != 0) {
        camera_moby_collision_restore(ratchet->local_player);
    }
    ratchet->unk_100 = ratchet->position;
    ratchet->gravity_mode = hero_gravity_mode_mp(ratchet);
    ratchet->unk_200 = 0;
    ((Vt_00622990 *)ratchet->vtable)->unk_2C(ratchet);
    if (ratchet->is_local != 0) {
        old_point[0] = *(vu0_q *)&ratchet->body_center;
    }
    ((HeroYawTrailView *)ratchet)->ring[ratchet->unk_2340] = ratchet->rotation.z;
    ratchet->unk_2340 = (ratchet->unk_2340 + 1) % 32;
    ratchet->unk_2344 += 1;
    if (ratchet->unk_2344 > 32) {
        ratchet->unk_2344 = 32;
    }
    hero_trail_push_mp(ratchet);
    matrix = &ratchet->matrix_x;
    inverse_matrix = &ratchet->inverse_matrix;
    matrix_from_angles(matrix, &ratchet->rotation);
    mat4_identity(inverse_matrix);
    matrix_transpose_rotation(inverse_matrix, matrix);
    hero_collision_size_update_mp(ratchet);
    hero_ground_probe_mp(ratchet);
    hero_update_timers_mp(ratchet);
    if (ratchet->is_local != 0) {
        if (ratchet->wall_hit != 0 && (({
            u8 *q = &ratchet->state;
            u32 matrix;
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
                matrix = raw.w[0] ^ (u32)q;
                raw.w[0] = matrix;
                raw.w[1] ^= matrix;
                r = raw.w[1];
            }
            r;
        }) ^ 0x31) != 0 && (({
            u8 *q = ratchet->state_type;
            u32 matrix;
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
                matrix = raw.w[0] ^ (u32)q;
                raw.w[0] = matrix;
                raw.w[1] ^= matrix;
                r = raw.w[1];
            }
            r;
        }) ^ 0x14) != 0 &&
            coll_line(old_point, &ratchet->body_center, 2, (void *)ratchet->body_moby, 0) != 0) {
            hero_take_damage_mp(ratchet, 0xF);
            ((Vt_00622990 *)ratchet->vtable)->unk_34(ratchet, 0x76, 0, 0, 0);
            hero_die_mp(ratchet, 1);
        }
        camera_moby_collision_disable(ratchet->local_player);
    }
}
/* localdecomp:end func_L39_00622990 */

/* localdecomp:start func_L39_00622C28 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x34];
    void (*unk_34)(void *, s32, s32, s32, s32);
    u8 pad38[0x14];
    s32 (*unk_4C)(void *, s32);
} HeroUpdateHeroVtable;

extern void zero_qwords(void *, s32);
extern u8 hero_weapon_bits_decode_table[];

/* Reads a protected byte: the byte at `slot` picks a slot in the scattered table `hero_value_decode_table`,
   whose bytes are gathered and unscrambled with a key made from the byte's address. A slot of 0
   reads as 0. */
static inline u8 Dec8_00622C28(u8 *slot) {
    HeroUpdateStateHeroValueDecodeBuffer raw;
    u32 a;
    u32 b;
    s32 index;
    s32 phase;
    s32 column;
    s32 i;
    u8 *dst;

    if (*slot == 0) {
        return 0;
    }
    index = *slot;
    phase = ((u32)slot - index) & 7;
    column = index + 1;
    dst = raw.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_value_decode_table[column + ((phase + i) & 7) * 255];
    }
    a = raw.w[0] ^ (u32)slot;
    b = raw.w[1] ^ a;
    raw.w[0] = a;
    raw.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return raw.b[4];
}

/* Reads a protected 16-bit value: the byte at `slot` picks a slot in the scattered table
   `hero_value_decode_table`, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static inline s16 Dec16_00622C28(u8 *slot) {
    HeroUpdateStateHeroValueDecodeBuffer raw;
    u32 a;
    u32 b;
    s32 index;
    s32 phase;
    s32 column;
    s32 i;
    u8 *dst;

    if (*slot == 0) {
        return 0;
    }
    index = *slot;
    phase = ((u32)slot - index) & 7;
    column = index + 1;
    dst = raw.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_value_decode_table[column + ((phase + i) & 7) * 255];
    }
    a = raw.w[0] ^ (u32)slot;
    b = raw.w[1] ^ a;
    raw.w[0] = a;
    raw.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return raw.h[2];
}

/* Reads a protected unsigned 16-bit value: the byte at `slot` picks a slot in the scattered
   table `hero_weapon_bits_decode_table`, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static inline u16 Dec16b_00622C28(u8 *slot) {
    HeroUpdateStateHeroValueDecodeBuffer raw;
    u32 a;
    u32 b;
    s32 index;
    s32 phase;
    s32 column;
    s32 i;
    u8 *dst;

    if (*slot == 0) {
        return 0;
    }
    index = *slot;
    phase = ((u32)slot - index) & 7;
    column = index + 1;
    dst = raw.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_weapon_bits_decode_table[((phase + i) & 7) * 209 + column];
    }
    a = raw.w[0] ^ (u32)slot;
    b = raw.w[1] ^ a;
    raw.w[0] = a;
    raw.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return raw.h[2];
}

/* Reads a protected 32-bit value: the byte at `slot` picks a slot in the scattered table
   `hero_value_decode_table`, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static inline u32 Dec32_00622C28(u8 *slot) {
    HeroUpdateStateHeroValueDecodeBuffer raw;
    u32 a;
    s32 index;
    s32 phase;
    s32 column;
    s32 i;
    u8 *dst;

    if (*slot == 0) {
        return 0;
    }
    index = *slot;
    phase = ((u32)slot - index) & 7;
    column = index + 1;
    dst = raw.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[column + ((phase + i) & 7) * 255];
    }
    a = raw.w[0] ^ (u32)slot;
    raw.w[0] = a;
    raw.w[1] ^= a;
    return raw.w[1];
}

/*
 * Clears the surface result block (keeping the surface type and one byte), then reacts to the
 * surface type the hero is on: sets flags, and near a surface level of its own probably moves him
 * into the matching water-like states 0x7A or 0x7E.
 */
void hero_surface_update_mp(struct MpHero *ratchet) {
    s32 surface;
    u8 saved;
    u32 state;

    surface = ratchet->ground_type;
    saved = ratchet->ground_sound_class;
    zero_qwords(&ratchet->ground_type, 16);
    ratchet->ground_sound_class = saved;
    ratchet->ground_type = surface;
    ratchet->firing_held = 0;
    ratchet->magnet_mode = 0;
    if (Dec8_00622C28(ratchet->unk_1A18) != 0) {
        return;
    }
    if (ratchet->ground_frames == 0) {
        state = Dec32_00622C28(&ratchet->state);
    }
    if (surface == -1) {
        return;
    }
    if (surface == 2 || surface == 10) {
        if (Dec16_00622C28(ratchet->unk_31A) == 0) {
            if (ratchet->frames_off_ground == 0 || ratchet->ground_distance < 2.5f) {
                ratchet->on_magnet_ground = 1;
                if ((Dec16b_00622C28(ratchet->owned_items) >> 14) & 1) {
                    ratchet->magnet_mode = 1;
                }
            }
        }
    }
    if (surface == 14) {
        ratchet->unk_374 = 1;
    }
    if (surface == 0) {
        ratchet->unk_374 = 1;
    }
    if (surface == 13) {
        ratchet->unk_37A = 1;
    }
    if (ratchet->unk_37A != 0) {
        state = Dec32_00622C28(&ratchet->state);
        if ((state ^ 0x7E) != 0) {
            f32 f3 = ratchet->position.z;
            f32 f2 = ratchet->water_height;
            if (fabs_asm(f2 - (f3 + 0.25f)) < 1.0f && f2 - f3 > 0.0f) {
                if (ratchet->outside_push.z < 0.0f || ((state = Dec32_00622C28(&ratchet->state)) ^ 0x7D) == 0) {
                    if (((HeroUpdateHeroVtable *)ratchet->vtable)->unk_4C(ratchet, 0x7E) != 0) {
                        ((HeroUpdateHeroVtable *)ratchet->vtable)->unk_34(ratchet, 0x7E, 1, 0, 1);
                    } else {
                        ((HeroUpdateHeroVtable *)ratchet->vtable)->unk_34(ratchet, 0x76, 0, 0, 0);
                    }
                    return;
                }
            }
        }
    }
    if (surface == 11) {
        ratchet->unk_379 = 1;
    }
    if (surface == 8) {
        ratchet->unk_378 = 1;
    }
    if (surface == 12) {
        ratchet->unk_378 = 1;
    }
    if (ratchet->unk_379 != 0) {
        if (((state = Dec32_00622C28(&ratchet->state)) ^ 0x7A) != 0) {
            if (((state = Dec32_00622C28(&ratchet->state)) ^ 0x76) != 0) {
                f32 f3 = ratchet->position.z;
                f32 f2 = ratchet->quicksand_height;
                if (fabs_asm(f2 - (f3 + 0.25f)) < 1.0f && f2 - f3 > 0.0f) {
                    if (ratchet->outside_push.z < 0.0f || ((state = Dec32_00622C28(&ratchet->state)) ^ 0x7D) == 0) {
                        ((HeroUpdateHeroVtable *)ratchet->vtable)->unk_34(ratchet, 0x7A, 1, 0, 1);
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L39_00622C28 */
