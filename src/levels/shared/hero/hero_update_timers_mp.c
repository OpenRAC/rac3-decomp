#include "common.h"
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

/* declared by functions of L39_00622990.c, which this file was cut from */
extern u8 hero_value_decode_table[];
extern void hero_collision_size_update_mp(void *);
extern void hero_ground_probe_mp(u8 *);

/* declared by functions of L39_00623FB8.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_00624658 */
#include "vu0.h"

typedef union HeroValueDecodeBuffer {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    s16 s[4];
    f32 f[2];
} HeroValueDecodeBuffer;

typedef int Q_00624658 __attribute__((mode(TI)));

extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u32 mp_menu_frame_count;

extern void hero_orientation_update_mp(u8 *);
extern s32 timer_tick_short(void *);
extern s32 timer_tick_seconds(void *);
extern s32 timer_tick(void *);
extern void hero_nametags_queue_mp(u8 *);
extern u8 *moby_get_guber(void *);
extern void vec_to_moby_space(void *, void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern s32 mp_profile_flag_test(void *, s32);
extern void help_show_mp(void *, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);
extern f32 hero_up_component_mp(u8 *, f32 *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern void hero_push_off_point_mp(u8 *);
extern void hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void hero_die_mp(void *, s32);

/* Gives a protected value's handle a new slot before a write: an unused handle (0) takes the
   next number from byte 0 of the pool, otherwise it swaps with the pool's spare slot. */
static inline void Prep_00624658(u8 *handle) {
    if (*handle == 0) {
        *handle = ++hero_value_decode_table[0];
    } else {
        s32 old_slot = *handle;
        *handle = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = old_slot;
    }
}

/* Writes a protected 16-bit value: moves the handle to a new slot, then scatters the masked
   bytes over the pool. */
static inline void Set16_00624658(u8 *handle, s16 value) {
    u8 *hash_handle = handle;
    HeroValueDecodeBuffer buf;
    u32 key = 0;
    s32 rotation = 0;
    s32 column = 0;
    s32 i;
    u8 *in = 0;

    Prep_00624658(handle);
    rotation = ((u32)handle - *handle) & 7;
    buf.h[2] = value;
    key = ((u32 *)hero_value_decode_table)[((u32)hash_handle * mp_menu_frame_count) % 510];
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table[column + ((rotation + i) & 7) * 255] = *in++;
    }
}

/* Reads a protected 16-bit value from the pool; the value is stored twice and copies that
   disagree are divided away. An unused handle reads as 0. */
static inline u16 Dec16_00624658(u8 *handle) {
    HeroValueDecodeBuffer buf;
    u32 key = 0;
    u32 word = 0;
    s32 slot = 0;
    s32 rotation = 0;
    s32 column = 0;
    s32 i;
    u8 *out = 0;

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

/* Reads a protected byte from the pool. An unused handle reads as 0. */
static inline u8 DecB_00624658(u8 *handle) {
    HeroValueDecodeBuffer buf;
    u32 key = 0;
    u32 word = 0;
    s32 slot = 0;
    s32 rotation = 0;
    s32 column = 0;
    s32 i;
    u8 *out = 0;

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
    return buf.b[4];
}

/* Reads a protected 32-bit value: gathers its bytes from the pool column the handle selects and
   unmasks them with the handle's address. An unused handle reads as 0. */
static inline u32 Dec32_00624658(u8 *handle) {
    HeroValueDecodeBuffer buf;
    u32 key = 0;
    s32 slot = 0;
    s32 rotation = 0;
    s32 column = 0;
    s32 i;
    u8 *out = 0;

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
    buf.w[0] = key;
    buf.w[1] ^= key;
    return buf.w[1];
}

/* Reads a protected 16-bit value as signed. */
static inline s32 Get16_00624658(u8 *handle) {
    return (s16)Dec16_00624658(handle);
}

/* Subtracts amount from a protected 16-bit value. */
static inline void Sub16_00624658(u8 *handle, s32 amount) {
    s32 value = Get16_00624658(handle) - amount;
    Set16_00624658(handle, value);
}


/* Per-tick upkeep of a multiplayer hero: advances his counters and timers, hurts him when a fast
   class 0x107C moby (probably a vehicle) runs into him, counts how long a falling hero has
   barely moved, and kills him below height 1. */
void hero_update_timers_mp(void *hero_arg) {
    u8 *ratchet = hero_arg;

    /* Runs the reset routine while the protected flag at +0x1A18 is clear. */
    if (DecB_00624658(ratchet + 0x1A18) == 0) {
        hero_orientation_update_mp(ratchet);
    }
    (*(s32 *)(ratchet + 0x2F0))++;
    (*(s32 *)(ratchet + 0x2F4))++;
    (*(s32 *)(ratchet + 0x2F8))++;
    (*(s32 *)(ratchet + 0x2FC))++;
    (*(u16 *)(ratchet + 0x31E))++;
    timer_tick_short(ratchet + 0x320);
    if (Get16_00624658(ratchet + 0x311) > 0) {
        Sub16_00624658(ratchet + 0x311, 1);
    } else {
        Set16_00624658(ratchet + 0x311, 0);
    }
    timer_tick_short(ratchet + 0x30A);
    if (Get16_00624658(ratchet + 0x31B) > 0) {
        Sub16_00624658(ratchet + 0x31B, 1);
    } else {
        Set16_00624658(ratchet + 0x31B, 0);
    }
    timer_tick_short(ratchet + 0x308);
    timer_tick_short(ratchet + 0x332);
    if (Get16_00624658(ratchet + 0x313) > 0) {
        Sub16_00624658(ratchet + 0x313, 1);
    } else {
        Set16_00624658(ratchet + 0x313, 0);
    }
    timer_tick_seconds(ratchet + 0x328);
    timer_tick_short(ratchet + 0x32C);
    timer_tick_short(ratchet + 0x334);
    if (Get16_00624658(ratchet + 0x316) > 0) {
        Sub16_00624658(ratchet + 0x316, 1);
    } else {
        Set16_00624658(ratchet + 0x316, 0);
    }
    timer_tick_short(ratchet + 0x336);
    if (Get16_00624658(ratchet + 0x318) > 0) {
        Sub16_00624658(ratchet + 0x318, 1);
    } else {
        Set16_00624658(ratchet + 0x318, 0);
    }
    if (Get16_00624658(ratchet + 0x314) > 0) {
        Sub16_00624658(ratchet + 0x314, 1);
    } else {
        Set16_00624658(ratchet + 0x314, 0);
    }
    timer_tick_short(ratchet + 0x32E);
    timer_tick_short(ratchet + 0x33E);
    timer_tick_short(ratchet + 0x340);
    timer_tick_short(ratchet + 0x342);
    if (Get16_00624658(ratchet + 0x31A) > 0) {
        Sub16_00624658(ratchet + 0x31A, 1);
    } else {
        Set16_00624658(ratchet + 0x31A, 0);
    }
    if (Get16_00624658(ratchet + 0x312) > 0) {
        Sub16_00624658(ratchet + 0x312, 1);
    } else {
        Set16_00624658(ratchet + 0x312, 0);
    }
    timer_tick_short(ratchet + 0x348);
    timer_tick_short(ratchet + 0x34A);
    timer_tick(ratchet + 0x35C);
    timer_tick(ratchet + 0x360);
    if ((Dec32_00624658(ratchet + 0x19E6) ^ 0x14) != 0 && (Dec32_00624658(ratchet + 0x19E4) ^ 0x7A) != 0) {
        (*(s32 *)(ratchet + 0x350))++;
    } else {
        *(s32 *)(ratchet + 0x350) = 0;
    }
    hero_nametags_queue_mp(ratchet);
    if (ratchet[0x1A07] != 0) {
        (*(s32 *)(ratchet + 0x30C))++;
    } else {
        *(s32 *)(ratchet + 0x30C) = 0;
    }
    {
        u8 *ground_moby = *(u8 **)(ratchet + 0x1FC);
        if (ground_moby != 0 && *(s16 *)(ground_moby + 0xAA) == 0x107C &&
            (*(s32 *)(ratchet + 0x360) == 0 || *(u8 **)(ratchet + 0x2578) != ground_moby)) {
            u8 *ground_guber = moby_get_guber(ground_moby);
            f32 ground_speed = fabs_asm(*(f32 *)(ground_guber + 0x310));
            if (0.100000009f < ground_speed) {
                f32 v[4] __attribute__((aligned(16)));
                void *attacker;
                f32 strength;
                vec_sub_ba(v, ratchet + 0xA0, ground_moby + 0x10);
                vec_to_moby_space(ground_moby, v, v, 0);
                *(s32 *)&v[0] = 0;
                strength = (v[1] < v[0]) ? -1.0f : 1.0f;
                v[1] = strength;
                v[2] = v[0];
                vec_rotate_by_matrix(v, v, ground_moby + 0xC0);
                vec_set_length(v, v, 0.200000018f);
                v[2] = 0.0800000057f;
                attacker = 0;
                if (*(u8 **)(ground_guber + 0x2D8) != 0) {
                    attacker = *(void **)(*(u8 **)(ground_guber + 0x2D8) + 0x2524);
                }
                if (*(s32 *)(ratchet + 0x2D0) >= 9 &&
                    (*(u8 **)(ratchet + 0x2CC) == 0 || *(s16 *)(*(u8 **)(ratchet + 0x2CC) + 0xAA) != 0x107C) &&
                    0.340000033f < *(f32 *)(ground_guber + 0x310)) {
                    Set16_00624658(ratchet + 0x313, 1000);
                    damage_queue_add(*(void **)(ratchet + 0x2524), attacker, 8, ratchet + 0x1D0, v, 20.0f);
                } else {
                    strength = ground_speed / 0.340000033f;
                    if (1.0f < strength) {
                        strength = 1.0f;
                    }
                    damage_queue_add(*(void **)(ratchet + 0x2524), attacker, 1, ratchet + 0x1D0, v, strength * 4.0f + 2.0f);
                }
            }
        }
    }
    if (ratchet[0x1A06] == 1 && mp_profile_flag_test(ratchet, 0xB) == 0) {
        help_show_mp(ratchet, 0xB);
    }
    if (ratchet[0x1A06] != 0 && Dec32_00624658(ratchet + 0x19E6) == 0 && *(s32 *)(ratchet + 0x2D0) != 0 &&
        *(f32 *)(ratchet + 0x1A0) < 0.002f && *(f32 *)(ratchet + 0x1B4) < 0.002f) {
        *(Q_00624658 *)(ratchet + 0xA0) = *(Q_00624658 *)(ratchet + 0x100);
    }
    if ((*(s16 *)(ratchet + 0x3E4) != 0 ||
         (*(s32 *)(ratchet + 0x1310) == 1 && pad_pressed_within(0x28, 2, 0, *(s32 *)(ratchet + 0x2534)) != 0 &&
          hero_held_item_mp(ratchet) != 10)) &&
        (Dec32_00624658(ratchet + 0x19E4) ^ 0x10) != 0) {
        *(s32 *)(ratchet + 0x324) = 0;
    } else {
        (*(s32 *)(ratchet + 0x324))++;
    }
    if (*(s16 *)(ratchet + 0x2DE) != 0 && hero_up_component_mp(ratchet, (f32 *)(ratchet + 0x120)) < 0.0f) {
        if (*(s32 *)(ratchet + 0x234C) == 0x20) {
            f32 total_move[4] __attribute__((aligned(16)));
            s32 i;
            s32 n = 8;
            qzero(total_move);

            for (i = 0; i < n; i++) {
                f32 d[4] __attribute__((aligned(16)));
                s32 newer = (*(s32 *)(ratchet + 0x2348) - i + 31) % 32;
                s32 older = (*(s32 *)(ratchet + 0x2348) - i + 30) % 32;
                vec_sub_ab(d, ratchet + 0x1DC0 + newer * 16, ratchet + 0x1DC0 + older * 16);
                vec_add_ab(total_move, total_move, d);
            }
            vec_scale(total_move, total_move, 1.0f / n);
            if (vec_length(total_move) < 0.0200000014f) {
                (*(u16 *)(ratchet + 0x330))++;
            } else {
                *(u16 *)(ratchet + 0x330) = 0;
            }
        }
    } else {
        *(u16 *)(ratchet + 0x330) = 0;
    }
    hero_push_off_point_mp(ratchet);
    hero_point_local_mp(ratchet, (f32 *)(ratchet + 0xE0), 1, 0.0f, 0.0f, 0.7f);
    if (*(f32 *)(ratchet + 0xA8) < 1.0f) {
        (*(void (**)(void *, s32, s32, s32, s32))(*(u8 **)(ratchet + 0x14) + 0x34))(ratchet, 0x76, 1, 0, 1);
        hero_die_mp(ratchet, 0);
    }
}
/* localdecomp:end func_L39_00624658 */
