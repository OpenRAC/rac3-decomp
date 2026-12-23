#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 b0;
    u8 b1;
    u8 b2;
} S_00627EF8;

/* localdecomp:start func_L39_00622990 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 hero_value_decode_table[];
extern void camera_moby_collision_restore(s32);
extern void camera_moby_collision_disable(s32);
extern s32 hero_gravity_mode_mp(void *);
extern void hero_trail_push_mp(void *);
extern void matrix_from_angles(void *, void *);
extern void mat4_identity(void *);
extern void matrix_transpose_rotation(void *, void *);
extern void hero_collision_size_update_mp(void *);
extern void hero_ground_probe_mp(u8 *);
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
    void (*f2C)(void *);
    u8 pad30[4];
    void (*f34)(void *, s32, s32, s32, s32);
} Vt_00622990;

typedef struct {
    u8 pad0[0x1FC0];
    f32 ring[32];
    u8 pad2040[0x300];
    s32 idx;
    s32 cnt;
} HeroYawTrailView;

typedef struct {
    u8 pad0[0x14];
    Vt_00622990 *vt;
} HeroClassView;

/* Runs one hero's per-frame update: saves the old position, calls the class update, records yaw
   and position trails, rebuilds its matrices, updates collision size and ground, and for a local
   hero checks the movement line for a collision that puts him into state 0x76. */
void hero_update_mp(u8 *ratchet) {
    u128_t old_point[1];
    Buf_00622990 raw;
    u8 *matrix;
    u8 *inverse_matrix;

    if (ratchet[0x1A14] != 0) {
        camera_moby_collision_restore(ratchet[0x24C9]);
    }
    *(u128_t *)(ratchet + 0x100) = *(u128_t *)(ratchet + 0xA0);
    ratchet[0x1A06] = hero_gravity_mode_mp(ratchet);
    *(s32 *)(ratchet + 0x200) = 0;
    ((HeroClassView *)ratchet)->vt->f2C(ratchet);
    if (ratchet[0x1A14] != 0) {
        old_point[0] = *(u128_t *)(ratchet + 0xE0);
    }
    ((HeroYawTrailView *)ratchet)->ring[((HeroYawTrailView *)ratchet)->idx] = *(f32 *)(ratchet + 0xB8);
    *(s32 *)(ratchet + 0x2340) = (*(s32 *)(ratchet + 0x2340) + 1) % 32;
    *(s32 *)(ratchet + 0x2344) += 1;
    if (*(s32 *)(ratchet + 0x2344) > 32) {
        *(s32 *)(ratchet + 0x2344) = 32;
    }
    hero_trail_push_mp(ratchet);
    matrix = ratchet + 0x20;
    inverse_matrix = ratchet + 0x60;
    matrix_from_angles(matrix, ratchet + 0xB0);
    mat4_identity(inverse_matrix);
    matrix_transpose_rotation(inverse_matrix, matrix);
    hero_collision_size_update_mp(ratchet);
    hero_ground_probe_mp(ratchet);
    hero_update_timers_mp(ratchet);
    if (ratchet[0x1A14] != 0) {
        if (ratchet[0x216] != 0 && (({
            u8 *q = ratchet + 0x19E4;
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
            u8 *q = ratchet + 0x19E6;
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
            coll_line(old_point, ratchet + 0xE0, 2, *(void **)(ratchet + 0x2524), 0) != 0) {
            hero_take_damage_mp(ratchet, 0xF);
            ((HeroClassView *)ratchet)->vt->f34(ratchet, 0x76, 0, 0, 0);
            hero_die_mp(ratchet, 1);
        }
        camera_moby_collision_disable(ratchet[0x24C9]);
    }
}
/* localdecomp:end func_L39_00622990 */

/* localdecomp:start func_L39_00622C28 */
#include "vu0.h"

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} HeroValueDecodeBuffer;

typedef struct {
    u8 pad0[0x34];
    void (*f34)(void *, s32, s32, s32, s32);
    u8 pad38[0x14];
    s32 (*f4C)(void *, s32);
} HeroVtable;

extern void zero_qwords(void *, s32);
extern u8 hero_value_decode_table[];
extern u8 hero_weapon_bits_decode_table[];

/* Reads a protected byte: the byte at `slot` picks a slot in the scattered table `hero_value_decode_table`,
   whose bytes are gathered and unscrambled with a key made from the byte's address. A slot of 0
   reads as 0. */
static inline u8 Dec8_00622C28(u8 *slot) {
    HeroValueDecodeBuffer raw;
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
    HeroValueDecodeBuffer raw;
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
    HeroValueDecodeBuffer raw;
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
    HeroValueDecodeBuffer raw;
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

/* Clears the surface result block at +0x370 (keeping the surface type and one byte), then reacts
   to the surface type the hero is on: sets flags, and near a surface level of its own probably
   moves him into the matching water-like states 0x7A or 0x7E. */
void hero_surface_update_mp(u8 *ratchet) {
    s32 surface;
    u8 saved;
    u32 state;

    surface = *(s16 *)(ratchet + 0x370);
    saved = ratchet[0x37B];
    zero_qwords(ratchet + 0x370, 16);
    ratchet[0x37B] = saved;
    *(s16 *)(ratchet + 0x370) = surface;
    ratchet[0x1A09] = 0;
    *(s16 *)(ratchet + 0x2D8) = 0;
    if (Dec8_00622C28(ratchet + 0x1A18) != 0) {
        return;
    }
    if (*(s32 *)(ratchet + 0x2D0) == 0) {
        state = Dec32_00622C28(ratchet + 0x19E4);
    }
    if (surface == -1) {
        return;
    }
    if (surface == 2 || surface == 10) {
        if (Dec16_00622C28(ratchet + 0x31A) == 0) {
            if (*(s16 *)(ratchet + 0x2DC) == 0 || *(f32 *)(ratchet + 0x2AC) < 2.5f) {
                ratchet[0x377] = 1;
                if ((Dec16b_00622C28(ratchet + 0x1A40) >> 14) & 1) {
                    *(s16 *)(ratchet + 0x2D8) = 1;
                }
            }
        }
    }
    if (surface == 14) {
        ratchet[0x374] = 1;
    }
    if (surface == 0) {
        ratchet[0x374] = 1;
    }
    if (surface == 13) {
        ratchet[0x37A] = 1;
    }
    if (ratchet[0x37A] != 0) {
        state = Dec32_00622C28(ratchet + 0x19E4);
        if ((state ^ 0x7E) != 0) {
            f32 f3 = *(f32 *)(ratchet + 0xA8);
            f32 f2 = *(f32 *)(ratchet + 0x2C0);
            if (fabs_asm(f2 - (f3 + 0.25f)) < 1.0f && f2 - f3 > 0.0f) {
                if (*(f32 *)(ratchet + 0x148) < 0.0f || ((state = Dec32_00622C28(ratchet + 0x19E4)) ^ 0x7D) == 0) {
                    if ((*(HeroVtable **)(ratchet + 0x14))->f4C(ratchet, 0x7E) != 0) {
                        (*(HeroVtable **)(ratchet + 0x14))->f34(ratchet, 0x7E, 1, 0, 1);
                    } else {
                        (*(HeroVtable **)(ratchet + 0x14))->f34(ratchet, 0x76, 0, 0, 0);
                    }
                    return;
                }
            }
        }
    }
    if (surface == 11) {
        ratchet[0x379] = 1;
    }
    if (surface == 8) {
        ratchet[0x378] = 1;
    }
    if (surface == 12) {
        ratchet[0x378] = 1;
    }
    if (ratchet[0x379] != 0) {
        if (((state = Dec32_00622C28(ratchet + 0x19E4)) ^ 0x7A) != 0) {
            if (((state = Dec32_00622C28(ratchet + 0x19E4)) ^ 0x76) != 0) {
                f32 f3 = *(f32 *)(ratchet + 0xA8);
                f32 f2 = *(f32 *)(ratchet + 0x2C4);
                if (fabs_asm(f2 - (f3 + 0.25f)) < 1.0f && f2 - f3 > 0.0f) {
                    if (*(f32 *)(ratchet + 0x148) < 0.0f || ((state = Dec32_00622C28(ratchet + 0x19E4)) ^ 0x7D) == 0) {
                        (*(HeroVtable **)(ratchet + 0x14))->f34(ratchet, 0x7A, 1, 0, 1);
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L39_00622C28 */
