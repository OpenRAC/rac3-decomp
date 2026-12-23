#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/hero/hero_shadow_update_mp.h"

/* localdecomp:start func_L39_0063EE68 */
/* Does nothing. */
void func_L39_0063EE68(void) {

}
/* localdecomp:end func_L39_0063EE68 */

/* localdecomp:start func_L39_0063EE70 */
/* Does nothing. */
void func_L39_0063EE70(void) {

}
/* localdecomp:end func_L39_0063EE70 */

/* localdecomp:start func_L39_0063EE78 */
extern u8 hero_value_decode_table[];
typedef struct { u8 pad[0xA4]; u8 bA4[4]; } MpPlayerCameraOptions;
extern MpPlayerCameraOptions mp_player_settings;
extern void hero_equip_items_mp(u8 *);
extern void hero_place_item_mobys_mp(u8 *, u8 *);
extern void hero_item_glow_mp(u8 *);
extern void gadget_events_update(u8 *);
extern void hand_slots_update_mp(u8 *);

/* Per-frame update of the hero's items: sets the flag at +0x1A10 for states 0x31 and 0x8F or
   state type 3, equips pending items, syncs flag 8 of +0x460 with the player's setting byte, and
   runs the item and part updates. */
void hero_items_update_mp(u8 *ratchet) {
    u32 buf[2];
    if ((({
        u8 *p = ratchet + 0x19E4;
        s32 x;
        if (*p == 0) {
            x = 0;
        } else {
            u8 *b;
            s32 i, n, m, k;
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
        x;
    }) ^ 0x31) == 0 ||
        (({
        u8 *p = ratchet + 0x19E4;
        s32 x;
        if (*p == 0) {
            x = 0;
        } else {
            u8 *b;
            s32 i, n, m, k;
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
        x;
    }) ^ 0x8F) == 0 ||
        (({
        u8 *p = ratchet + 0x19E6;
        s32 x;
        if (*p == 0) {
            x = 0;
        } else {
            u8 *b;
            s32 i, n, m, k;
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
        x;
    }) ^ 3) == 0)
        ratchet[0x1A10] = 1;
    else
        ratchet[0x1A10] = 0;
    hero_equip_items_mp(ratchet);
    if (*(s32 *)(ratchet + 0x478) != 10) {
        if (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] != 0) {
            *(s32 *)(ratchet + 0x460) |= 8;
        } else if (*(s32 *)(ratchet + 0x460) & 8) {
            *(s32 *)(ratchet + 0x460) &= ~8;
        }
    }
    hero_place_item_mobys_mp(ratchet, *(u8 **)(ratchet + 0x2524));
    if ((*(u8 **)(ratchet + 0x2524))[0x31] != 0) {
        hero_item_glow_mp(ratchet);
    }
    gadget_events_update(ratchet + 0x1A40);
    hand_slots_update_mp(ratchet);
}
/* localdecomp:end func_L39_0063EE78 */

/* localdecomp:start func_L39_0063F0C0 */
/* Does nothing. */
void func_L39_0063F0C0(void) {

}
/* localdecomp:end func_L39_0063F0C0 */

/* localdecomp:start func_L39_0063F0C8 */
#include "vu0.h"
extern u8 hero_value_decode_table[];
extern s32 *local_player_count_ptr;
__asm__(".extern D_00241120, 16");
extern f32 hero_shadow_probe_heights[2];
extern f32 hero_shadow_probe_angles[2];
extern f32 hero_shadow_height_offset_mp[];
extern f32 hero_shadow_directions_mp[];
typedef struct { u8 pad[0x20]; f32 pos[4]; } ShadowProbeHit;
extern ShadowProbeHit coll_result;
extern f32 coll_hit_point_mp[];
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void get_moby_light_direction(s32, f32 *);
extern s32 sphere_in_view_mp(void *, s32, f32);

#define DEC_0063F0C8(q) ({ \
        u8 *p_ = (q); \
        s32 x_; \
        if (*p_ == 0) { \
            x_ = 0; \
        } else { \
            u8 *b_; \
            s32 i_, n_, m_, k_; \
            n_ = *p_; \
            m_ = n_ + 1; \
            k_ = ((s32)p_ - n_) & 7; \
            b_ = (u8 *)t0.w; \
            for (i_ = 0; i_ < 40; i_ += 5) { \
                *b_++ = D_L39_004997E0[m_ + ((k_ + i_) & 7) * 255]; \
            } \
            t0.w[0] ^= (u32)p_; \
            t0.w[1] ^= t0.w[0]; \
            x_ = t0.w[1]; \
        } \
        x_; \
    })

/* the hero object the tracker drives */
#define HERO_0063F0C8 (*(u8 **)(g + 0x2524))
/* Updates the hero moby's ground shadow: eases its direction, casts lines towards the ground
   around him and sets the shadow's height and depth (+0x70, +0x74). In the listed states shadows
   are turned off. */
void hero_shadow_update_mp(u8 *g) {
    union {
        u32 w[2];
        f32 f[4];
    } __attribute__((aligned(16))) t0;
    f32 probe_start[4] __attribute__((aligned(16)));
    f32 probe_end[4] __attribute__((aligned(16)));
    f32 target_pitch;
    f32 yaw;
    f32 sy;
    f32 cy;
    f32 sa;
    f32 ca;
    f32 f20;
    f32 f21;
    f32 max_z;
    f32 ground_z;
    f32 min_z;
    f32 d;
    f32 hit_z;
    f32 depth;
    f32 e;
    s32 i;
    f32 *pa, *pb;

    if ((DEC_0063F0C8(g + 0x19E6) ^ 0x12) == 0
        || (DEC_0063F0C8(g + 0x19E4) ^ 0x31) == 0
        || (DEC_0063F0C8(g + 0x19E4) ^ 0x8F) == 0
        || (DEC_0063F0C8(g + 0x19E6) ^ 0x03) == 0
        || (DEC_0063F0C8(g + 0x19E6) ^ 0x0E) == 0
        || (DEC_0063F0C8(g + 0x19E4) ^ 0x7A) == 0
        || ((DEC_0063F0C8(g + 0x19E4) ^ 0x90) == 0 && (DEC_0063F0C8(g + 0x19E7) ^ 0x7A) == 0)
        || ((DEC_0063F0C8(g + 0x19E4) ^ 0x66) == 0 && *(s32 *)(g + 0x13D4) != 0)) {
        if ((DEC_0063F0C8(g + 0x19E6) ^ 0x12) == 0) {
            *(f32 *)(g + 0xFA0) = 1.56f;
        }
        *(u16 *)(HERO_0063F0C8 + 0x34) &= 0xFBFF;
        return;
    }
    *(u16 *)(HERO_0063F0C8 + 0x34) |= 0x400;
    if (*(f32 *)(HERO_0063F0C8 + 0xE8) < 0.99f) {
        if ((DEC_0063F0C8(g + 0x19E6) ^ 0x11) != 0) {
            HERO_0063F0C8[0xBD] = 0xFF;
            vec_scale(t0.f, *(u8 **)(g + 0x2524), 0.0009765625f);
            vec_scale(probe_start, HERO_0063F0C8 + 0xE0, -16.0f);
            vec_add_ab(probe_start, t0.f, probe_start);
            if (coll_line(t0.f, probe_start, 0x22, 0, 0) != 0) {
                vec_sub_ba(probe_end, coll_hit_point_mp, HERO_0063F0C8 + 0x10);
                d = vec3_dot(probe_end, HERO_0063F0C8 + 0xE0);
                *(f32 *)(HERO_0063F0C8 + 0x70) = d;
                *(f32 *)(HERO_0063F0C8 + 0x74) = *(f32 *)(HERO_0063F0C8 + 0xC) * 0.000244140625f;
            } else {
                *(s32 *)(HERO_0063F0C8 + 0x70) = 0;
                *(s32 *)(HERO_0063F0C8 + 0x74) = 0;
            }
            *(f32 *)(g + 0xFA0) = 1.56f;
            return;
        }
    }
    HERO_0063F0C8[0xBD] = g[0x2544] + 4;
    target_pitch = 1.16f;
    if (*(s16 *)(g + 0x2DE) != 0 || (DEC_0063F0C8(g + 0x19E6) ^ 0x04) == 0) {
        target_pitch = 1.56f;
    }
    d = angle_sub(target_pitch, *(f32 *)(g + 0xFA0));
    if (0.052f < d) {
        d = 0.052f;
    } else if (d < -0.052f) {
        d = -0.052f;
    }
    *(f32 *)(g + 0xFA0) = angle_add(*(f32 *)(g + 0xFA0), d);

    ground_z = *(f32 *)(g + 0x2A8);
    if (ground_z < 1.0f) {
        if (1.0f <= *(f32 *)(g + 0x2C0)) {
            ground_z = *(f32 *)(g + 0x2C0);
        } else if (1.0f < *(f32 *)(g + 0x2C4)) {
            ground_z = *(f32 *)(g + 0x2C4);
        } else {
            *(s32 *)(HERO_0063F0C8 + 0x70) = 0;
            *(s32 *)(HERO_0063F0C8 + 0x74) = 0;
            return;
        }
    }
    *(f32 *)(HERO_0063F0C8 + 0x70) = ground_z - *(f32 *)(HERO_0063F0C8 + 0x18);
    *(f32 *)(HERO_0063F0C8 + 0x74) = 0.18f;
    if (fabs_asm(*(f32 *)(g + 0xFA0) - 1.56f) < 0.1f) {
        return;
    }
    if (g[0x1A14] != 0 && *(s32 *)(g + 0x1310) == 2 && *local_player_count_ptr == 1) {
        return;
    }
    *(vu0_v4 *)t0.f = *(vu0_v4 *)(HERO_0063F0C8 + 0x10);
    t0.f[2] = *(f32 *)(g + 0x2A8);
    t0.f[3] = 1.5f;
    if (sphere_in_view_mp(t0.f, 0, 28.0f) < 0) {
        return;
    }
    get_moby_light_direction(*(s32 *)(g + 0x2524), t0.f);
    max_z = ground_z;
    min_z = max_z;
    yaw = fast_atan2(t0.f[0], t0.f[1]);
    sa = fast_cos(yaw);
    ca = fast_sin(yaw);
    sy = fast_cos(*(f32 *)(g + 0xFA0));
    t0.f[0] = sa * sy;
    t0.f[1] = ca * sy;
    cy = fast_sin(*(f32 *)(g + 0xFA0));
    t0.f[2] = -cy;
    ((vu0_v4 *)hero_shadow_directions_mp)[*(s32 *)(g + 0x2544)] = *(vu0_v4 *)t0.f;
    pa = hero_shadow_probe_heights;
    pb = hero_shadow_probe_angles;
    for (i = 0; i < 2; pa++, pb++, i++) {
        f21 = *(f32 *)(HERO_0063F0C8 + 0xC) * 0.0009765625f;
        vec_scale(probe_start, HERO_0063F0C8, 0.0009765625f);
        f20 = angle_add(yaw, *pb);
        probe_start[0] = probe_start[0] + fast_cos(f20) * 0.35f * f21;
        e = fast_sin(f20) * 0.35f * f21;
        probe_start[2] = probe_start[2] + *pa * f21;
        probe_start[1] = probe_start[1] + e;
        vec_set_length(probe_end, t0.f, ((probe_start[2] - ground_z) + 0.5f) * 2.0f / -t0.f[2]);
        vec_add_ab(probe_end, probe_start, probe_end);
        if (coll_line(probe_start, probe_end, 0x22, 0, 0) != 0) {
            hit_z = coll_result.pos[2];
            min_z = fmin_asm(min_z, hit_z);
            max_z = fmax_asm(max_z, hit_z);
        }
    }
    *(f32 *)(HERO_0063F0C8 + 0x70) = (min_z + max_z) * 0.5f - *(f32 *)(HERO_0063F0C8 + 0x18) + hero_shadow_height_offset_mp[0];
    *(f32 *)(HERO_0063F0C8 + 0x74) = (max_z - min_z) * 0.5f + 0.12f;
    depth = *(f32 *)(HERO_0063F0C8 + 0x74);
    if (1.0f < depth) {
        *(f32 *)(HERO_0063F0C8 + 0x74) = 1.0f;
        *(f32 *)(HERO_0063F0C8 + 0x70) = *(f32 *)(HERO_0063F0C8 + 0x70) + (depth - 1.0f) * 0.5f;
    }
}
#undef HERO_0063F0C8
#undef DEC_0063F0C8
/* localdecomp:end func_L39_0063F0C8 */

/* localdecomp:start func_L39_0063FC90 */
/* from the Dec2 pattern of `hero_attack_input_mp` (same decode, table `hero_value_decode_table`, stride 255) */
typedef union HeroFlickerValueBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} HeroFlickerValueBuf;

extern u8 hero_value_decode_table[];
extern void shield_spawn_mp(void);
extern s32 rand_int_mp(s32, s32);
extern void moby_set_colour(s32, s32, s32, s32);

/* Reads the protected 16-bit value of the handle (0 for an empty handle). */
static __inline__ s16 Dec2_0063FC90(u8 *handle) {
    HeroFlickerValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* While the protected value at +0x316 is nonzero, gives the hero's moby a random color each
   frame (flicker); otherwise restores its saved color. Also runs `shield_spawn_mp` once when
   +0x1A16 is set. */
void hero_color_flicker_mp(u8 *ratchet) {
    s32 shade;

    if (ratchet[0x1A16] != 0) {
        shield_spawn_mp();
        ratchet[0x1A16] = 0;
    }
    if (Dec2_0063FC90(ratchet + 0x316) != 0) {
        shade = rand_int_mp(0x7F, 0xFF);
        moby_set_colour(*(s32 *)(ratchet + 0x2524), shade, *(s32 *)(ratchet + 0x24E0), shade);
    } else {
        moby_set_colour(*(s32 *)(ratchet + 0x2524), *(s32 *)(ratchet + 0x24DC), *(s32 *)(ratchet + 0x24E0), *(s32 *)(ratchet + 0x24E4));
    }
}
/* localdecomp:end func_L39_0063FC90 */

/* localdecomp:start func_L39_0063FDA8 */
typedef union { u8 b[8]; u16 h[4]; u32 w[2]; } ItemSpawnValueBuf;
typedef struct {
    u8 p0[4];
    s16 primary;
    s16 secondary;
    u8 p8[3];
    u8 tag;
    u8 pc[0x12];
    s16 enabled;
    u8 p20;
    s8 alternate;
    u8 p22[6];
    f32 rate;
    u8 p2c[0x54];
} MpWeaponTableRow;
extern u32 mp_menu_frame_count;
extern s32 frame_count_mp;
extern u8 hero_value16_decode_table[];
extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_fire_frame_decode_table[];
extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern MpWeaponTableRow mp_weapon_table_0063FDA8[];
extern s32 hero_weapon_upgraded_mp(void *, s32);

/* Returns the item table row for the item, using the upgraded row when the hero's weapon is
   upgraded. */
static __inline__ MpWeaponTableRow *Item_0063FDA8f(u8 *ratchet, s32 item) {
    if (hero_weapon_upgraded_mp(ratchet, item)) {
        MpWeaponTableRow *row = &mp_weapon_table_0063FDA8[item];
        return &mp_weapon_table_0063FDA8[row->alternate];
    }
    return &mp_weapon_table_0063FDA8[item];
}

/* Reads the protected 16-bit value of the handle from the `hero_value16_decode_table` pool (0 for an empty
   handle). */
static __inline__ u32 GetA_0063FDA8(u8 *handle) {
    ItemSpawnValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;
    u32 value;

    if (*handle == 0) {
        value = 0;
    } else {
        n = *handle;
        k = ((u32)handle - n) & 7;
        m = n + 1;
        dst = buf.b;
        for (i = 0; i < 24; i += 3) {
            *dst++ = hero_value16_decode_table[((k + i) & 7) * 0xC1 + m];
        }
        a = buf.w[0] ^ (u32)handle;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        value = buf.w[1];
    }
    return value;
}

/* Returns whether the protected value of the handle equals value. */
static __inline__ s32 EqA_0063FDA8(u8 *handle, u32 value) {
    return GetA_0063FDA8(handle) == value;
}

/* Reads a protected word from the `hero_fire_frame_decode_table` pool (0 for an empty handle). */
static __inline__ u32 GetT_0063FDA8(u8 *handle) {
    u8 *h = handle;
    ItemSpawnValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*h == 0) {
        return 0;
    }
    n = *h;
    k = ((u32)h - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_fire_frame_decode_table[((k + i) & 7) * 0xC1 + m];
    }
    a = buf.w[0] ^ (u32)h;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Reads the protected 16-bit value of the handle from the `hero_weapon_bits_decode_table` pool. */
static __inline__ s16 GetC_0063FDA8(u8 *handle) {
    ItemSpawnValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_weapon_bits_decode_table[((k + i) & 7) * 0xD1 + m];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Stores a byte in the protected value of the handle (pool `hero_value_decode_table`). */
static __inline__ void SetB_0063FDA8(u8 *handle, u8 value) {
    u8 *hk = handle;
    ItemSpawnValueBuf buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *p;

    if (*handle == 0) {
        *handle = ++hero_value_decode_table[0];
    } else {
        u8 t = *handle;
        *handle = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = t;
    }
    k = ((u32 *)hero_value_decode_table)[((u32)hk * mp_menu_frame_count) % 0x1FE];
    o = ((u32)handle - *handle) & 7;
    buf.b[4] = value;
    buf.w[0] = (u32)handle ^ k;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ k;
    id = *handle + 1;
    p = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table[id + ((o + i) & 7) * 0xFF] = *p++;
    }
}

/* Spawns the hero's item mobys when a slot is empty: the hand item (the requested one, else the
   last weapon or the wrench) with its remaining fire delay and empty flag, and the second-slot
   item's two mobys. */
void hero_equip_items_mp(u8 *ratchet) {
    extern u8 *moby_spawn(s32, s32);
    extern void moby_remove(void *);
    extern void moby_anim_blend(void *, s32, s32, s32);
    u8 *item_moby;
    s32 since_fired;
    u8 *gn;

    if (*(void **)(ratchet + 0x450) == 0 && (s32)mp_menu_frame_count > *(s32 *)(ratchet + 0x464) &&
        (GetA_0063FDA8(ratchet + 0x1A19) == 0 || EqA_0063FDA8(ratchet + 0x1A19, GetA_0063FDA8(ratchet + 0x1A1F)))) {
        s32 item = GetA_0063FDA8(ratchet + 0x1A1F);
        if (item == 0) {
            item = 10;
            if (*(s32 *)(ratchet + 0x18D0) != 0) {
                item = *(s32 *)(ratchet + 0x18D0);
            }
        }
        *(s32 *)(ratchet + 0x478) = item;
        item_moby = moby_spawn(Item_0063FDA8f(ratchet, item)->primary, 128);
        if (item_moby != 0) {
            *(s16 *)(item_moby + 0x32) = 255;
            item_moby[0x31] = 1;
            *(long *)(item_moby + 0x38) = *(long *)(*(u8 **)(ratchet + 0x2524) + 0x38);
            *(void **)(item_moby + 0xB8) = *(void **)(ratchet + 0x2524);
            if (ratchet[0x1A14] == 0) {
                item_moby[0x62] = 0;
            }
            if (*(u8 **)(item_moby + 0x24) != 0 && (*(u8 **)(item_moby + 0x24))[6] != 0) {
                item_moby[0x63] = 16;
            }
            *(void **)(ratchet + 0x450) = item_moby;
            *(s32 *)(ratchet + 0x474) = 2;
            ratchet[0x468] = 0;
            since_fired = frame_count_mp - GetT_0063FDA8(&ratchet[item + 0x1A42]);
            gn = ratchet + item;
            if (since_fired >= 0) {
                if ((s32)(1.0f / Item_0063FDA8f(ratchet, item)->rate * 50.0f) < since_fired) {
                    *(f32 *)(ratchet + 0x328) = 0.0f;
                } else {
                    *(f32 *)(ratchet + 0x328) = ((s32)(1.0f / Item_0063FDA8f(ratchet, item)->rate * 50.0f) - since_fired) * 0.02f;
                }
            }
            ratchet[0x1A0D] = 0;
            ratchet[0x458] = 0;
            if (ratchet[0x1A14] != 0) {
                *(s16 *)(ratchet + 0x1DAC) = 0;
            }
            if (Item_0063FDA8f(ratchet, item)->enabled != 0 && GetC_0063FDA8(gn + 0x1A52) == 0) {
                ratchet[0x468] = 0xFF;
            }
            if (item == 10) {
                *(void **)(item_moby + 0x90) = *(void **)ratchet;
                *(s32 *)(ratchet + 0x460) = 128;
                *(s32 *)(ratchet + 0x474) = 2;
                moby_anim_blend(item_moby, 1, 0, 1);
            } else {
                *(s32 *)(ratchet + 0x460) = 32;
            }
            item = *(s32 *)(ratchet + 0x478);
            SetB_0063FDA8(ratchet + 0x1A17, Item_0063FDA8f(ratchet, item)->tag);
        }
    }
    if (*(void **)(ratchet + 0x4F0) != 0) {
        moby_remove(*(void **)(ratchet + 0x4F0));
        *(void **)(ratchet + 0x4F0) = 0;
    }
    if (*(void **)(ratchet + 0x4A0) == 0) {
        s32 item = *(s32 *)(ratchet + 0x18D4);
        u8 *item_moby;
        *(s32 *)(ratchet + 0x4C8) = item;
        if (item != 0) {
            item_moby = moby_spawn(Item_0063FDA8f(ratchet, item)->primary, 128);
            if (item_moby != 0) {
                *(s16 *)(item_moby + 0x32) = 128;
                item_moby[0x31] = 1;
                *(long *)(item_moby + 0x38) = *(long *)(*(u8 **)(ratchet + 0x2524) + 0x38);
                *(s32 *)(item_moby + 0x64) = 0;
                if (*(u8 **)(item_moby + 0x24) != 0 && (*(u8 **)(item_moby + 0x24))[6] != 0) {
                    item_moby[0x63] = 16;
                }
                *(void **)(ratchet + 0x4A0) = item_moby;
                *(s32 *)(ratchet + 0x4C4) = 2;
            }
            item = *(s32 *)(ratchet + 0x4C8);
            item_moby = moby_spawn(Item_0063FDA8f(ratchet, item)->secondary, 128);
            if (item_moby != 0) {
                *(s16 *)(item_moby + 0x32) = 128;
                item_moby[0x31] = 1;
                *(long *)(item_moby + 0x38) = *(long *)(*(u8 **)(ratchet + 0x2524) + 0x38);
                *(s32 *)(item_moby + 0x64) = 0;
                if (*(u8 **)(item_moby + 0x24) != 0 && (*(u8 **)(item_moby + 0x24))[6] != 0) {
                    item_moby[0x63] = 16;
                }
                *(void **)(ratchet + 0x4A4) = item_moby;
                *(s32 *)(ratchet + 0x4C4) = 2;
            }
        }
    }
}
/* localdecomp:end func_L39_0063FDA8 */

/* localdecomp:start func_L39_00640698 */
extern s32 hero_moby_is_wrench_mp(void *, void *);
extern void clear_moby_transform_history(void *);
extern void moby_remove(void *);

/* Removes all the hero's item mobys (six slots, two each), ending the throw trail if a thrown
   item is among them. */
void hero_remove_items_mp(u8 *ratchet)
{
    s32 i;
    for (i = 5; i >= 0; i--) {
        u8 *slot = ratchet + (5 - i) * 0x50;
        if (*(void **)(slot + 0x450) != 0) {
            if (hero_moby_is_wrench_mp(ratchet, *(void **)(slot + 0x450)) != 0) {
                slot[0x46A] = 0;
                clear_moby_transform_history(ratchet + 0x1780);
            }
            moby_remove(*(void **)(slot + 0x450));
            *(void **)(slot + 0x450) = 0;
        }
        if (*(void **)(slot + 0x454) != 0) {
            moby_remove(*(void **)(slot + 0x454));
            *(void **)(slot + 0x454) = 0;
        }
    }
}
/* localdecomp:end func_L39_00640698 */

LINKER_REMNANT("asm/levels", func_L39_00640728);

/* localdecomp:start func_L39_00640738 */
typedef union {
    u8 b[8];
    u16 h[4];
    u32 w[2];
} ItemSwitchValueBuf;

typedef struct { u8 pad0[0xC]; u8 b0C; } ItemSwitchMobyClass;
typedef struct { u8 pad0[0x24]; ItemSwitchMobyClass *p24; } ItemSwitchMoby;
typedef struct { u8 pad0[0x1A4]; u32 w1A4; } ItemSwitchPad;
typedef struct { u8 pad0[0x34]; s32 w34; } Q_00640738;

typedef struct {
    ItemSwitchMoby *p00;
    ItemSwitchMoby *p04;
    u8 pad08[0x11];
    u8 b19;
    u8 b1A;
    u8 pad1B;
    u8 b1C;
    u8 b1D;
    u8 pad1E[2];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2C[0x24];
} __attribute__((aligned(16))) Pl_00640738;

typedef struct {
    u8 pad000[0x2D8];
    s16 h2D8;
    u8 pad2DA[0x16];
    s32 w2F0;
    u8 pad2F4[0x83];
    u8 b377;
    u8 pad378[0xD8];
    Pl_00640738 pl[2];
    u8 pad4F0[0x250];
    Q_00640738 *p740;
    Q_00640738 *p744;
    s32 w748;
    u8 pad74C[8];
    s32 w754;
    u8 pad758[0x948];
    s32 w10A0;
    u8 pad10A4[0x1DC];
    u16 h1280;
    u8 pad1282[0x3E];
    f32 f12C0;
    u8 pad12C4[0x60C];
    s32 w18D0[2];
    u8 pad18D8[0x10C];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
    u8 pad19E7[0x1E];
    u8 b1A05;
    u8 pad1A06;
    u8 b1A07;
    u8 pad1A08[4];
    u8 b1A0C;
    u8 pad1A0D;
    u8 b1A0E;
    u8 pad1A0F[3];
    u8 b1A12;
    u8 b1A13;
    u8 pad1A14[3];
    u8 b1A17;
    u8 pad1A18;
    u8 h19[2];
    u8 pad1A1B[4];
    u8 h1F[2];
    u8 pad1A21[4];
    u8 h25[2];
    u8 pad1A27[4];
    u8 h2B[2];
    u8 pad1A2D[4];
    u8 b1A31;
    u8 pad1A32[0xE];
    u8 b1A40;
    u8 pad1A41[0xABE];
    u8 b24FF;
    u8 pad2500[0x1C];
    s32 w251C;
    u8 pad2520[0x14];
    ItemSwitchPad *p2534;
} MpHeroItemState;

typedef struct {
    u8 pad00[4];
    s16 h04;
    u8 pad06[5];
    s8 b0B;
    u8 pad0C[0x10];
    s16 h1C;
    u8 pad1E[3];
    s8 b21;
    u8 pad22[0x5E];
} E_00640738;

__asm__(".extern D_L39_0024B9C8, 16");
extern u32 mp_menu_frame_count;
extern u8 hero_value16_decode_table[];
extern u8 hero_value16_spare_handle[];
extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u8 hero_weapon_bits_decode_table[];
extern E_00640738 mp_weapon_table[];

extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_camera_option_active_mp(void *);
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern s32 fast_subtract_rotations_cf(void *);
extern void func_L39_00621D30(void *);
extern s32 rand_int_mp(s32, s32);
extern void hero_fire_anim_stop_mp(void *);
extern s32 func_L01_004944E8_00640738(s32);
extern void camera_fixed_update_noop(s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Returns the item table row for the item, using the upgraded row when the hero's weapon is
   upgraded. */
static __inline__ E_00640738 *FindE_00640738(MpHeroItemState *ratchet, s32 item) {
    if (hero_weapon_upgraded_mp(ratchet, item)) {
        return &mp_weapon_table[mp_weapon_table[item].b21];
    }
    return &mp_weapon_table[item];
}

/* Store v into the protected variable whose handle byte is *h. The key multiply reads hk, a second
   copy of the handle pointer: retail keeps that copy in its own register (`move $t0, $t2` ahead of the
   *h == 0 test) and uses it for nothing else; see docs/game/protected-values.md. */
static __inline__ void SetA_00640738(u8 *handle, u32 value) {
    u8 *hk = handle;
    ItemSwitchValueBuf buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *src;

    if (*handle == 0) {
        *handle = ++hero_value16_decode_table[0];
    } else {
        u8 t = *handle;
        *handle = hero_value16_spare_handle[0];
        hero_value16_spare_handle[0] = t;
    }
    k = ((u32 *)hero_value16_decode_table)[((u32)hk * mp_menu_frame_count) % 0x182];
    o = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ k;
    buf.w[1] = ((value & 0xFFFF) | (value << 16)) ^ k;
    id = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value16_decode_table[((o + i) & 7) * 0xC1 + id] = *src++;
    }
}

/* Stores a 16-bit value in the protected word of the handle (pool `hero_value16_decode_table`); like SetA
   without the second handle copy. */
static __inline__ void SetAVN_00640738(u8 *handle, u32 value) {
    ItemSwitchValueBuf buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *src;

    if (*handle == 0) {
        *handle = ++hero_value16_decode_table[0];
    } else {
        u8 t = *handle;
        *handle = hero_value16_spare_handle[0];
        hero_value16_spare_handle[0] = t;
    }
    k = ((u32 *)hero_value16_decode_table)[((u32)handle * mp_menu_frame_count) % 0x182];
    o = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ k;
    buf.w[1] = ((value & 0xFFFF) | (value << 16)) ^ k;
    id = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value16_decode_table[((o + i) & 7) * 0xC1 + id] = *src++;
    }
}

/* Store 0: retail's zero stores keep no second copy of h. */
static __inline__ void ClrA_00640738(u8 *handle) {
    u8 *h = handle;
    ItemSwitchValueBuf buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *src;

    if (*h == 0) {
        *h = ++hero_value16_decode_table[0];
    } else {
        u8 t = *h;
        *h = hero_value16_spare_handle[0];
        hero_value16_spare_handle[0] = t;
    }
    k = ((u32 *)hero_value16_decode_table)[((u32)h * mp_menu_frame_count) % 0x182];
    o = ((u32)h - *h) & 7;
    buf.w[1] = k;
    buf.w[0] = (u32)h ^ k;
    id = *h + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value16_decode_table[((o + i) & 7) * 0xC1 + id] = *src++;
    }
}

/* Store v into the protected variable whose handle byte is *h. The key multiply reads hk, a second
   copy of the handle pointer: retail keeps that copy in its own register (`move $t0, $t2` ahead of the
   *h == 0 test) and uses it for nothing else; see docs/game/protected-values.md. */
static __inline__ void SetB3_00640738(u8 *handle, u32 value) {
    u8 *hk = handle;
    ItemSwitchValueBuf buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *src;

    if (*handle == 0) {
        *handle = ++hero_value_decode_table[0];
    } else {
        u8 t = *handle;
        *handle = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = t;
    }
    k = ((u32 *)hero_value_decode_table)[((u32)hk * mp_menu_frame_count) % 0x1FE];
    o = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ k;
    buf.w[1] = ((value & 0xFFFF) | (value << 16)) ^ k;
    id = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table[id + ((o + i) & 7) * 0xFF] = *src++;
    }
}

/* Store 0: retail's zero stores keep no second copy of h. */
static __inline__ void ClrB3_00640738(u8 *handle) {
    ItemSwitchValueBuf buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *src;

    if (*handle == 0) {
        *handle = ++hero_value_decode_table[0];
    } else {
        u8 t = *handle;
        *handle = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = t;
    }
    k = ((u32 *)hero_value_decode_table)[((u32)handle * mp_menu_frame_count) % 0x1FE];
    o = ((u32)handle - *handle) & 7;
    buf.w[1] = k;
    buf.w[0] = (u32)handle ^ k;
    id = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table[id + ((o + i) & 7) * 0xFF] = *src++;
    }
}

/* Reads the protected 16-bit value of the handle from the `hero_value16_decode_table` pool (0 for an empty
   handle). */
static __inline__ u32 GetA_00640738(u8 *handle) {
    ItemSwitchValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_value16_decode_table[((k + i) & 7) * 0xC1 + m];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.w[1];
}


/* Reads the protected 16-bit value of the handle from the `hero_value_decode_table` pool. */
static __inline__ u32 GetB3_00640738(u8 *handle) {
    ItemSwitchValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 0xFF];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.w[1];
}

/* Reads the protected byte of the handle from the `hero_value_decode_table` pool. */
static __inline__ u32 GetB3b_00640738(u8 *handle) {
    ItemSwitchValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 0xFF];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.b[4];
}

/* Reads the protected word of the handle from the `hero_value_decode_table` pool. */
static __inline__ u32 GetB5_00640738(u8 *handle) {
    ItemSwitchValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Reads the protected 16-bit value of the handle from the `hero_weapon_bits_decode_table` pool. */
static __inline__ u32 GetC_00640738(u8 *handle) {
    ItemSwitchValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_weapon_bits_decode_table[((k + i) & 7) * 0xD1 + m];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Returns whether the `hero_value16_decode_table` value of the handle equals value. */
static __inline__ s32 EqA_00640738(u8 *handle, u32 value) { return GetA_00640738(handle) == value; }
/* Returns whether the 16-bit `hero_value_decode_table` value of the handle equals value. */
static __inline__ s32 EqB3_00640738(u8 *handle, u32 value) { return GetB3_00640738(handle) == value; }
/* Returns whether the `hero_value_decode_table` word of the handle equals value. */
static __inline__ s32 EqB5_00640738(u8 *handle, u32 value) { return GetB5_00640738(handle) == value; }
/* Returns whether the `hero_weapon_bits_decode_table` value of the handle equals value. */
static __inline__ s32 EqC_00640738(u8 *handle, u32 value) { return GetC_00640738(handle) == value; }

/* Copies one protected 16-bit value to another handle. */
static __inline__ void CopyA_00640738(u8 *dst_handle, u8 *src_handle) {
    u8 *q = src_handle;

    SetA_00640738(dst_handle, GetA_00640738(q));
}

/* Turns the placeholder item number 0x19 into 0 (nothing); other values pass through. */
static __inline__ u32 Map_00640738(u32 item) {
    if (item == 0x19) {
        return 0;
    }
    return item;
}

/* Returns the item in the hero's hand slot when it is in use (+0x24 is 2), else -1. */
static __inline__ s32 Mode_00640738(MpHeroItemState *ratchet) {
    if (ratchet->pl[0].w24 == 2) {
        return ratchet->pl[0].w28;
    }
    return -1;
}

/* Returns 1 for item 6 or 12. */
static __inline__ s32 IsMode_00640738(s32 item) {
    if (item == 6 || item == 12) {
        return 1;
    }
    return 0;
}

/* Item switching for one of the hero's two slots (0 hand, 1 the other, which probably holds
   boots): takes requests from the pad, the game and the pending handles (+0x1A19, +0x1A1F,
   +0x1A25), and when the item changes resets aim, animations and the slot state. */
void hero_item_switch_mp(MpHeroItemState *ratchet, s32 slot) {
    s32 changed, taken;
    u32 t, v, x1, x2, y, z;
    u32 w1, w2, w3, w4, w5, w6;
    s32 owned_bits;
    E_00640738 *e;

    if (slot == 0 && ratchet->b1A0E != 0 && ratchet->pl[0].w28 != 10) {
        ratchet->b1A12 = 1;
    }
    if (ratchet->b1A0C != 0 && slot == 0 && (ratchet->b1A12 == 0 || ratchet->pl[0].w28 == 10)) {
        ratchet->b1A12 = 0;
        return;
    }
    changed = 0;
    if (pad_pressed_within(0x80, 3, 0, (s32)ratchet->p2534) == 0 && ratchet->b1A12 == 0) {
        goto L9D0;
    }
    if (slot != 0) {
        goto F30;
    }
    w1 = ratchet->pl[0].w28;
    if (w1 == 10) {
        goto L9D0;
    }
    if (ratchet->b1A13 != 0) {
        goto L9D0;
    }
    if (ratchet->b1A12 != 0 && w1 != 0) {
        SetA_00640738(&ratchet->h25[slot], w1);
    }
    { u32 st = 10; SetA_00640738(&ratchet->h1F[slot], st); }
    changed = 1;
L9D0:
    if (slot != 0) {
        goto F34;
    }
    if (ratchet->b1A13 == 0) {
        goto LCDC;
    }
    if (ratchet->pl[0].w28 == 0xB) {
        goto LCD0;
    }
    if (EqA_00640738(&ratchet->h1F[0], 0xB)) {
        goto LCD0;
    }
    if (EqB5_00640738(&ratchet->b19E6, 0x14)) {
        goto LCD0;
    }
    w2 = ratchet->pl[0].w28;
    if (w2 != 0) {
        SetA_00640738(&ratchet->h25[0], w2);
    }
    { u32 st = 0xB; SetA_00640738(&ratchet->h1F[0], st); }
    changed = 1;
LCD0:
    if (ratchet->b1A13 != 0) {
        goto F34;
    }
LCDC:
    t = ratchet->p2534->w1A4;
    if (!(t & 0x20)) {
        if (!(t & 8)) {
            goto F34;
        }
        if (hero_camera_option_active_mp(ratchet) == 0) {
            goto F34;
        }
    }
    if (ratchet->b1A0E != 0) {
        goto F34;
    }
    if (EqB5_00640738(&ratchet->b19E4, 0x13) && ratchet->w2F0 < 8) {
        goto F34;
    }
    if (EqB5_00640738(&ratchet->b19E4, 0x14)) {
        goto F30;
    }
    w3 = ratchet->w18D0[slot];
    if (ratchet->pl[0].w28 == w3) {
        goto F34;
    }
    if (w3 == 0) {
        goto F34;
    }
    SetA_00640738(&ratchet->h1F[slot], w3);
    changed = 1;
F30:
F34:
    if (slot != 1) {
        goto L17B0;
    }
    if (ratchet->b377 == 0) {
        goto L12C0;
    }
    owned_bits = GetC_00640738(&ratchet->b1A40);
    if ((((u32)owned_bits >> 14) & 1) == 0) {
        goto L12B4;
    }
    if (ratchet->w18D0[1] == 0xE && ratchet->pl[slot].w28 != 0) {
        goto L12B8;
    }
    { u32 st = 0xE; SetA_00640738(&ratchet->h19[1], st); }
    w4 = ratchet->pl[slot].w28;
    if (w4 != 0) {
        SetA_00640738(&ratchet->h25[slot], w4);
    } else {
        u32 st = 0x19;
        SetA_00640738(&ratchet->h25[slot], st);
    }
    goto L17B0;
L12B4:
L12B8:
    if (ratchet->b377 != 0) {
        goto L162C;
    }
L12C0:
    owned_bits = GetC_00640738(&ratchet->b1A40);
    if ((s16)owned_bits >= 0) {
        goto L162C;
    }
    if (ratchet->w18D0[1] == 0xF && ratchet->pl[slot].w28 != 0) {
        goto L162C;
    }
    { u32 st = 0xF; SetA_00640738(&ratchet->h19[1], st); }
    w5 = ratchet->pl[slot].w28;
    if (w5 != 0) {
        SetA_00640738(&ratchet->h25[slot], w5);
    } else {
        u32 st = 0x19;
        SetA_00640738(&ratchet->h25[slot], st);
    }
    goto L17B0;
L162C:
    if (ratchet->h2D8 != 0) {
        goto L17B0;
    }
    if (ratchet->pl[1].w28 != 0xE) {
        goto L17B0;
    }
    if (GetA_00640738(&ratchet->h25[1]) != 0) {
        { u32 st = 1; SetA_00640738(&ratchet->h2B[1], st); }
    }
L17B0:
    if (GetA_00640738(&ratchet->h2B[slot]) == 0) {
        goto L20B8;
    }
    ClrA_00640738(&ratchet->h2B[slot]);
    if (GetA_00640738(&ratchet->h25[slot]) == 0) {
        goto L20B8;
    }
    w6 = ratchet->pl[slot].w28;
    if (GetA_00640738(&ratchet->h25[slot]) == w6) {
        goto L20B8;
    }
    if (EqA_00640738(&ratchet->h25[slot], 0x19)) {
        goto L1CEC;
    }
    if (EqA_00640738(&ratchet->h25[slot], 0xA)) {
        goto L1CEC;
    }
    y = GetA_00640738(&ratchet->h25[slot]);
    owned_bits = GetC_00640738(&ratchet->b1A40);
    if (!((((s16)owned_bits) >> y) & 1)) {
        goto L20B8;
    }
L1CEC:
    v = Map_00640738(GetA_00640738(&ratchet->h25[slot]));
    if (!EqA_00640738(&ratchet->h25[slot], 0xA)) {
        ratchet->w18D0[slot] = v;
    }
    SetAVN_00640738(&ratchet->h1F[slot], v);
    ClrA_00640738(&ratchet->h25[slot]);
    if (slot == 0) {
        z = GetA_00640738(&ratchet->h1F[0]);
        e = FindE_00640738(ratchet, z);
        e->h1C = 0x20;
    }
    changed = 1;
L20B8:
    if (slot != 0) {
        goto L2630;
    }
    if (ratchet->w251C == 0) {
        goto L2630;
    }
    if (changed == 0) {
        if (GetA_00640738(&ratchet->h19[0]) == 0) {
            goto L2630;
        }
        x1 = GetA_00640738(&ratchet->h1F[slot]);
        if (GetA_00640738(&ratchet->h19[slot]) == x1) {
            goto L2630;
        }
    }
    if (EqA_00640738(&ratchet->h1F[slot], 0xB)) {
        goto L2630;
    }
    if (EqA_00640738(&ratchet->h1F[slot], 0xA)) {
        goto L2630;
    }
    changed = 0;
    ClrA_00640738(&ratchet->h1F[slot]);
    ClrB3_00640738(&ratchet->b1A31);
    ClrA_00640738(&ratchet->h19[slot]);
L2630:
    taken = 0;
    if (GetA_00640738(&ratchet->h19[slot]) == 0) {
        goto L2E78;
    }
    x2 = GetA_00640738(&ratchet->h1F[slot]);
    if (GetA_00640738(&ratchet->h19[slot]) == x2) {
        goto L2DB0;
    }
    if (slot == 1) {
        y = GetA_00640738(&ratchet->h25[1]);
    }
    if (EqA_00640738(&ratchet->h19[slot], 0x19)) {
        ClrA_00640738(&ratchet->h1F[slot]);
        ratchet->w18D0[slot] = 0;
        goto L2DA4;
    }
    if (slot == 0 && ratchet->w18D0[0] != 0) {
        y = GetA_00640738(&ratchet->h19[0]);
    }
    CopyA_00640738(&ratchet->h1F[slot], &ratchet->h19[slot]);
    ratchet->w18D0[slot] = GetA_00640738(&ratchet->h1F[slot]);
    if (slot != 0) {
        goto L2DA4;
    }
    z = GetA_00640738(&ratchet->h1F[0]);
    e = FindE_00640738(ratchet, z);
    e->h1C = 0x20;
L2DA4:
    changed = 1;
    taken = 1;
    goto L2E74;
L2DB0:
    ClrA_00640738(&ratchet->h19[slot]);
L2E74:
L2E78:
    if (ratchet->pl[slot].b1C == 2) {
        changed = 0;
    }
    if (ratchet->pl[slot].b1C == 1) {
        if (ratchet->pl[slot].b19 == 0) {
            ratchet->pl[slot].b19 = ratchet->pl[slot].b1D;
        }
    }
    if (fast_subtract_rotations_cf(&ratchet->pl[slot].b19) == 0) {
        if (ratchet->b1A13 != 0 && ratchet->b1A07 != 0 && IsMode_00640738(Mode_00640738(ratchet))) {
            if (ratchet->w748 != 0) {
                ratchet->w754 = 1;
            }
            ratchet->b24FF = 1;
            ratchet->b1A07 = 0;
            ratchet->b1A05 = 0;
            ratchet->pl[slot].b19 = 0;
        } else {
            changed = 0;
        }
    }
L2F44:
    if (slot != 0) {
        goto L3474;
    }
    if (changed == 0) {
        goto L30BC;
    }
    SetB3_00640738(&ratchet->b1A31, GetA_00640738(&ratchet->h1F[0]));
    changed = 0;
L30BC:
    if (GetB3_00640738(&ratchet->b1A31) == 0) {
        goto L3474;
    }
    z = GetB3_00640738(&ratchet->b1A31);
    z = FindE_00640738(ratchet, z)->h04;
    if (func_L01_004944E8_00640738(z) == 0) {
        camera_fixed_update_noop(z);
        goto L3474;
    }
    SetA_00640738(&ratchet->h1F[slot], GetB3_00640738(&ratchet->b1A31));
    ClrB3_00640738(&ratchet->b1A31);
    changed = 1;
L3474:
    if (changed != 0) {
        ratchet->pl[slot].w20 = 3;
        func_L39_00621D30(ratchet);
        ratchet->w10A0 = rand_int_mp(0x2A, 0x4B);
        if (ratchet->b1A07 != 0) {
            hero_fire_anim_stop_mp(ratchet);
        }
        if (slot == 0) {
            switch (GetA_00640738(&ratchet->h1F[0])) {
            case 3:
                ratchet->f12C0 = 200.0f;
                break;
            case 4:
                ratchet->f12C0 = 120.0f;
                break;
            case 1:
                ratchet->f12C0 = 35.0f;
                break;
            case 2:
                ratchet->f12C0 = 30.0f;
                break;
            case 10:
            case 11:
                ratchet->f12C0 = 0.0f;
                break;
            default:
                ratchet->f12C0 = 20.0f;
                break;
            }
            ratchet->h1280 &= 0xFFDF;
        }
        ratchet->pl[slot].b1A = 0;
        ClrA_00640738(&ratchet->h19[slot]);
        ratchet->b1A12 = 0;
        z = GetA_00640738(&ratchet->h1F[slot]);
        if (slot == 0) {
            e = FindE_00640738(ratchet, z);
            if (e->b0B != GetB3b_00640738(&ratchet->b1A17)) {
                if (ratchet->p740 != 0) {
                    ratchet->p740->w34 = 1;
                }
                if (ratchet->p744 != 0) {
                    ratchet->p744->w34 = 1;
                }
            }
        }
        if (ratchet->pl[slot].p00 != 0 && ratchet->pl[slot].p00->p24->b0C >= 3) {
            moby_anim_blend(ratchet->pl[slot].p00, 2, 0, 2);
        }
        if (ratchet->pl[slot].p04 != 0 && slot != 3 && ratchet->pl[slot].p04->p24->b0C >= 3) {
            moby_anim_blend(ratchet->pl[slot].p04, 2, 0, 2);
        }
        ratchet->pl[slot].w24 = 3;
    } else if (taken != 0) {
        ClrA_00640738(&ratchet->h1F[slot]);
    }
}
/* localdecomp:end func_L39_00640738 */
