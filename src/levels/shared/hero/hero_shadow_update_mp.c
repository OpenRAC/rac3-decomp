#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/hero/hero_shadow_update_mp.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"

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
extern struct MpPlayerSettings mp_player_settings;
extern void hero_equip_items_mp(struct MpHero *);
extern void hero_place_item_mobys_mp(struct MpHero *, u8 *);
extern void hero_item_glow_mp(struct MpHero *);
extern void gadget_events_update(u8 *);
extern void hand_slots_update_mp(struct MpHero *);

/*
 * Per-frame update of the hero's items: sets the flag for states 0x31 and 0x8F or state type 3,
 * equips pending items, syncs flag 8 of +0x460 with the player's setting byte, and runs the item
 * and part updates.
 */
void hero_items_update_mp(struct MpHero *ratchet) {
    u32 buf[2];
    if ((({
        u8 *p = &ratchet->state;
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
        u8 *p = &ratchet->state;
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
        u8 *p = ratchet->state_type;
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
        ratchet->fall_fade_pending = 1;
    else
        ratchet->fall_fade_pending = 0;
    hero_equip_items_mp(ratchet);
    if (ratchet->item_in_hand != 10) {
        if (mp_player_settings.time[ratchet->player_index] != 0) {
            ratchet->fire_button |= 8;
        } else if (ratchet->fire_button & 8) {
            ratchet->fire_button &= ~8;
        }
    }
    hero_place_item_mobys_mp(ratchet, (u8 *)ratchet->body_moby);
    if (ratchet->body_moby->in_view != 0) {
        hero_item_glow_mp(ratchet);
    }
    gadget_events_update(ratchet->owned_items);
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
extern s32 *local_player_count_ptr;
__asm__(".extern D_00241120, 16");
extern f32 hero_shadow_probe_heights[2];
extern f32 hero_shadow_probe_angles[2];
extern f32 hero_shadow_height_offset_mp[];
extern f32 hero_shadow_directions_mp[];
extern struct CollResult coll_result;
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

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2544];
    /* 0x2544 */ s32 unk_2544;
} HeroShadowUpdateMpData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
} HeroShadowUpdateMpHERO;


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
#define HERO_0063F0C8 (*(u8 **)&((struct MpHero *)g)->body_moby)
/*
 * Updates the hero moby's ground shadow: eases its direction, casts lines towards the ground
 * around him and sets the shadow's height and depth. In the listed states shadows are turned off.
 */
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

    if ((DEC_0063F0C8(&((struct HeroShadowRecord2 *)g)->unk_13D8[1550]) ^ 0x12) == 0
        || (DEC_0063F0C8(&((struct HeroShadowRecord2 *)g)->unk_13D8[1548]) ^ 0x31) == 0
        || (DEC_0063F0C8(&((struct HeroShadowRecord2 *)g)->unk_13D8[1548]) ^ 0x8F) == 0
        || (DEC_0063F0C8(&((struct HeroShadowRecord2 *)g)->unk_13D8[1550]) ^ 0x03) == 0
        || (DEC_0063F0C8(&((struct HeroShadowRecord2 *)g)->unk_13D8[1550]) ^ 0x0E) == 0
        || (DEC_0063F0C8(&((struct HeroShadowRecord2 *)g)->unk_13D8[1548]) ^ 0x7A) == 0
        || ((DEC_0063F0C8(&((struct HeroShadowRecord2 *)g)->unk_13D8[1548]) ^ 0x90) == 0 && (DEC_0063F0C8(&((struct HeroShadowRecord2 *)g)->unk_13D8[1551]) ^ 0x7A) == 0)
        || ((DEC_0063F0C8(&((struct HeroShadowRecord2 *)g)->unk_13D8[1548]) ^ 0x66) == 0 && ((struct HeroShadowRecord2 *)g)->unk_13D4 != 0)) {
        if ((DEC_0063F0C8(&((struct HeroShadowRecord2 *)g)->unk_13D8[1550]) ^ 0x12) == 0) {
            ((struct HeroShadowRecord2 *)g)->unk_FA0 = 1.56f;
        }
        ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->unk_34 &= 0xFBFF;
        return;
    }
    ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->unk_34 |= 0x400;
    if (((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->unk_E8 < 0.99f) {
        if ((DEC_0063F0C8(&((struct HeroShadowRecord2 *)g)->unk_13D8[1550]) ^ 0x11) != 0) {
            HERO_0063F0C8[0xBD] = 0xFF;
            vec_scale(t0.f, ((struct HeroShadowRecord2 *)g)->body_moby, 0.0009765625f);
            vec_scale(probe_start, HERO_0063F0C8 + 0xE0, -16.0f);
            vec_add_ab(probe_start, t0.f, probe_start);
            if (coll_line(t0.f, probe_start, 0x22, 0, 0) != 0) {
                vec_sub_ba(probe_end, coll_hit_point_mp, HERO_0063F0C8 + 0x10);
                d = vec3_dot(probe_end, HERO_0063F0C8 + 0xE0);
                ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->unk_70 = d;
                ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->depth = ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->unk_0C * 0.000244140625f;
            } else {
                ((HeroShadowUpdateMpHERO *)HERO_0063F0C8)->unk_70 = 0;
                ((HeroShadowUpdateMpHERO *)HERO_0063F0C8)->unk_74 = 0;
            }
            ((struct HeroShadowRecord2 *)g)->unk_FA0 = 1.56f;
            return;
        }
    }
    HERO_0063F0C8[0xBD] = ((struct HeroShadowRecord2 *)g)->unk_2544 + 4;
    target_pitch = 1.16f;
    if (((struct HeroShadowRecord2 *)g)->air_frames != 0 || (DEC_0063F0C8(&((struct HeroShadowRecord2 *)g)->unk_13D8[1550]) ^ 0x04) == 0) {
        target_pitch = 1.56f;
    }
    d = angle_sub(target_pitch, ((struct HeroShadowRecord2 *)g)->unk_FA0);
    if (0.052f < d) {
        d = 0.052f;
    } else if (d < -0.052f) {
        d = -0.052f;
    }
    ((struct HeroShadowRecord2 *)g)->unk_FA0 = angle_add(((struct HeroShadowRecord2 *)g)->unk_FA0, d);

    ground_z = ((struct HeroShadowRecord2 *)g)->ground_z;
    if (ground_z < 1.0f) {
        if (1.0f <= ((struct HeroShadowRecord2 *)g)->water_height) {
            ground_z = ((struct HeroShadowRecord2 *)g)->water_height;
        } else if (1.0f < ((struct HeroShadowRecord2 *)g)->quicksand_height) {
            ground_z = ((struct HeroShadowRecord2 *)g)->quicksand_height;
        } else {
            ((HeroShadowUpdateMpHERO *)HERO_0063F0C8)->unk_70 = 0;
            ((HeroShadowUpdateMpHERO *)HERO_0063F0C8)->unk_74 = 0;
            return;
        }
    }
    ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->unk_70 = ground_z - ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->position.z;
    ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->depth = 0.18f;
    if (fabs_asm(((struct HeroShadowRecord2 *)g)->unk_FA0 - 1.56f) < 0.1f) {
        return;
    }
    if (((struct HeroShadowRecord2 *)g)->is_local != 0 && ((struct HeroShadowRecord2 *)g)->look_cam_mode == 2 && *local_player_count_ptr == 1) {
        return;
    }
    *(vu0_v4 *)t0.f = ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->position;
    t0.f[2] = ((struct HeroShadowRecord2 *)g)->ground_z;
    t0.f[3] = 1.5f;
    if (sphere_in_view_mp(t0.f, 0, 28.0f) < 0) {
        return;
    }
    get_moby_light_direction(((struct HeroShadowRecord2 *)g)->body_moby, t0.f);
    max_z = ground_z;
    min_z = max_z;
    yaw = fast_atan2(t0.f[0], t0.f[1]);
    sa = fast_cos(yaw);
    ca = fast_sin(yaw);
    sy = fast_cos(((struct HeroShadowRecord2 *)g)->unk_FA0);
    t0.f[0] = sa * sy;
    t0.f[1] = ca * sy;
    cy = fast_sin(((struct HeroShadowRecord2 *)g)->unk_FA0);
    t0.f[2] = -cy;
    ((vu0_v4 *)hero_shadow_directions_mp)[((HeroShadowUpdateMpData *)g)->unk_2544] = *(vu0_v4 *)t0.f;
    pa = hero_shadow_probe_heights;
    pb = hero_shadow_probe_angles;
    for (i = 0; i < 2; pa++, pb++, i++) {
        f21 = ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->unk_0C * 0.0009765625f;
        vec_scale(probe_start, HERO_0063F0C8, 0.0009765625f);
        f20 = angle_add(yaw, *pb);
        probe_start[0] = probe_start[0] + fast_cos(f20) * 0.35f * f21;
        e = fast_sin(f20) * 0.35f * f21;
        probe_start[2] = probe_start[2] + *pa * f21;
        probe_start[1] = probe_start[1] + e;
        vec_set_length(probe_end, t0.f, ((probe_start[2] - ground_z) + 0.5f) * 2.0f / -t0.f[2]);
        vec_add_ab(probe_end, probe_start, probe_end);
        if (coll_line(probe_start, probe_end, 0x22, 0, 0) != 0) {
            hit_z = coll_result.pos.z;
            min_z = fmin_asm(min_z, hit_z);
            max_z = fmax_asm(max_z, hit_z);
        }
    }
#ifdef VERSION_KR
    ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->unk_70 = (min_z + max_z) * 0.5f - ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->position.z;
#else
    ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->unk_70 = (min_z + max_z) * 0.5f - ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->position.z + hero_shadow_height_offset_mp[0];
#endif
    ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->depth = (max_z - min_z) * 0.5f + 0.12f;
    depth = ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->depth;
    if (1.0f < depth) {
        ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->depth = 1.0f;
        ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->unk_70 = ((struct HeroShadowHERO0063F0C8 *)HERO_0063F0C8)->unk_70 + (depth - 1.0f) * 0.5f;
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

/*
 * While the protected value is nonzero, gives the hero's moby a random color each frame (flicker);
 * otherwise restores its saved color. Also runs `shield_spawn_mp` once when +0x1A16 is set.
 */
void hero_color_flicker_mp(struct MpHero *ratchet) {
    s32 shade;

    if (ratchet->unk_1A16 != 0) {
        shield_spawn_mp();
        ratchet->unk_1A16 = 0;
    }
    if (Dec2_0063FC90(ratchet->unk_316) != 0) {
        shade = rand_int_mp(0x7F, 0xFF);
        moby_set_colour((s32)ratchet->body_moby, shade, ratchet->unk_24E0, shade);
    } else {
        moby_set_colour((s32)ratchet->body_moby, ratchet->unk_24DC, ratchet->unk_24E0, ratchet->unk_24E4);
    }
}
/* localdecomp:end func_L39_0063FC90 */

/* localdecomp:start func_L39_0063FDA8 */
extern u32 mp_menu_frame_count;
extern s32 frame_count_mp;
extern u8 hero_value16_decode_table[];
extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_fire_frame_decode_table[];
extern u8 hero_value_spare_handle[];
extern struct MpWeaponTable mp_weapon_table_0063FDA8[];
extern s32 hero_weapon_upgraded_mp(void *, s32);

/* Returns the item table row for the item, using the upgraded row when the hero's weapon is
   upgraded. */
static __inline__ struct MpWeaponTable *Item_0063FDA8f(struct MpHero *ratchet, s32 item) {
    if (hero_weapon_upgraded_mp(ratchet, item)) {
        struct MpWeaponTable *row = &mp_weapon_table_0063FDA8[item];
        return &mp_weapon_table_0063FDA8[row->mp_weapon_index2];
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
void hero_equip_items_mp(struct MpHero *ratchet) {
    extern struct Moby *moby_spawn(s32, s32);
    extern void moby_remove(void *);
    extern void moby_anim_blend(void *, s32, s32, s32);
    struct Moby *item_moby;
    s32 since_fired;
    u8 *gn;

    if ((void *)ratchet->item_moby == 0 && (s32)mp_menu_frame_count > ratchet->unk_464 &&
        (GetA_0063FDA8(ratchet->unk_1A19) == 0 || EqA_0063FDA8(ratchet->unk_1A19, GetA_0063FDA8(ratchet->unk_1A1F)))) {
        s32 item = GetA_0063FDA8(ratchet->unk_1A1F);
        if (item == 0) {
            item = 10;
            if (ratchet->unk_18D0 != 0) {
                item = ratchet->unk_18D0;
            }
        }
        ratchet->item_in_hand = item;
        item_moby = moby_spawn(Item_0063FDA8f(ratchet, item)->primary, 128);
        if (item_moby != 0) {
            item_moby->draw_dist = 255;
            item_moby->in_view = 1;
            item_moby->light = ratchet->body_moby->light;
            item_moby->parent = (void *)ratchet->body_moby;
            if (ratchet->is_local == 0) {
                item_moby->lod_dist = 0;
            }
            if ((u8 *)item_moby->pclass != 0 && item_moby->pclass->metal_count != 0) {
                item_moby->metal_dist = 16;
            }
            ratchet->item_moby = item_moby;
            ratchet->unk_474 = 2;
            ratchet->unk_468 = 0;
            since_fired = frame_count_mp - GetT_0063FDA8(&((u8 *)ratchet)[item + 0x1A42]);
            gn = (u8 *)ratchet + item;
            if (since_fired >= 0) {
                if ((s32)(1.0f / Item_0063FDA8f(ratchet, item)->rate * 50.0f) < since_fired) {
                    ratchet->timer_328 = 0.0f;
                } else {
                    ratchet->timer_328 = ((s32)(1.0f / Item_0063FDA8f(ratchet, item)->rate * 50.0f) - since_fired) * 0.02f;
                }
            }
            ratchet->unk_1A0D = 0;
            ratchet->unk_458 = 0;
            if (ratchet->is_local != 0) {
                ratchet->unk_1DAC = 0;
            }
            if (Item_0063FDA8f(ratchet, item)->enabled != 0 && GetC_0063FDA8(gn + 0x1A52) == 0) {
                ratchet->unk_468 = 0xFF;
            }
            if (item == 10) {
                item_moby->guber = (void *)ratchet->collector_uid;
                ratchet->fire_button = 128;
                ratchet->unk_474 = 2;
                moby_anim_blend(item_moby, 1, 0, 1);
            } else {
                ratchet->fire_button = 32;
            }
            item = ratchet->item_in_hand;
            SetB_0063FDA8(ratchet->unk_1A17, Item_0063FDA8f(ratchet, item)->tag);
        }
    }
    if ((void *)ratchet->unk_4F0 != 0) {
        moby_remove(ratchet->unk_4F0);
        ratchet->unk_4F0 = 0;
    }
    if ((void *)ratchet->item_moby_4A0 == 0) {
        s32 item = ratchet->unk_18D4;
        struct Moby *item_moby;
        ratchet->item_on_feet = item;
        if (item != 0) {
            item_moby = moby_spawn(Item_0063FDA8f(ratchet, item)->primary, 128);
            if (item_moby != 0) {
                item_moby->draw_dist = 128;
                item_moby->in_view = 1;
                item_moby->light = ratchet->body_moby->light;
                item_moby->update = 0;
                if ((u8 *)item_moby->pclass != 0 && item_moby->pclass->metal_count != 0) {
                    item_moby->metal_dist = 16;
                }
                *(void * *)&ratchet->item_moby_4A0 = item_moby;
                ratchet->unk_4C4 = 2;
            }
            item = ratchet->item_on_feet;
            item_moby = moby_spawn(Item_0063FDA8f(ratchet, item)->secondary, 128);
            if (item_moby != 0) {
                item_moby->draw_dist = 128;
                item_moby->in_view = 1;
                item_moby->light = ratchet->body_moby->light;
                item_moby->update = 0;
                if ((u8 *)item_moby->pclass != 0 && item_moby->pclass->metal_count != 0) {
                    item_moby->metal_dist = 16;
                }
                ratchet->item_moby_4A4 = item_moby;
                ratchet->unk_4C4 = 2;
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
void hero_remove_items_mp(struct MpHero *ratchet)
{
    s32 i;
    for (i = 5; i >= 0; i--) {
        struct HeroRemoveItemsRecord *slot = (u8 *)ratchet + (5 - i) * 0x50;
        if ((void *)slot->unk_450 != 0) {
            if (hero_moby_is_wrench_mp(ratchet, slot->unk_450) != 0) {
                slot->unk_46A = 0;
                clear_moby_transform_history(ratchet->item_trail);
            }
            moby_remove(slot->unk_450);
            slot->unk_450 = 0;
        }
        if ((void *)slot->unk_454 != 0) {
            moby_remove(slot->unk_454);
            slot->unk_454 = 0;
        }
    }
}
/* localdecomp:end func_L39_00640698 */

LINKER_REMNANT("asm/levels", func_L39_00640728);

/* localdecomp:start func_L39_00640738 */

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ s32 unk_34;
} Q_00640738;


typedef struct {
    u8 pad000[0x2D8];
    s16 magnet_mode;
    u8 pad2DA[0x16];
    s32 state_timer;
    u8 pad2F4[0x83];
    u8 item;
    u8 pad378[0xD8];
    HeroShadowUpdateView pl[2];
    u8 pad4F0[0x250];
    Q_00640738 *unk_740;
    Q_00640738 *unk_744;
    s32 fire_layers;
    u8 pad74C[8];
    s32 unk_754;
    u8 pad758[0x948];
    s32 idle_timer;
    u8 pad10A4[0x1DC];
    u16 look_cam_flags;
    u8 pad1282[0x3E];
    f32 look_cam_range;
    u8 pad12C4[0x60C];
    s32 unk_18D0[2];
    u8 pad18D8[0x10C];
    u8 state;
    u8 pad19E5;
    u8 unk_19E6;
    u8 pad19E7[0x1E];
    u8 unk_1A05;
    u8 pad1A06;
    u8 firing;
    u8 pad1A08[4];
    u8 no_firing;
    u8 pad1A0D;
    u8 item_select_blocked;
    u8 pad1A0F[3];
    u8 unk_1A12;
    u8 unk_1A13;
    u8 pad1A14[3];
    u8 unk_1A17;
    u8 pad1A18;
    u8 h19[2];
    u8 pad1A1B[4];
    u8 h1F[2];
    u8 pad1A21[4];
    u8 h25[2];
    u8 pad1A27[4];
    u8 h2B[2];
    u8 pad1A2D[4];
    u8 unk_1A31;
    u8 pad1A32[0xE];
    u8 unk_1A40;
    u8 pad1A41[0xABE];
    u8 unk_24FF;
    u8 pad2500[0x1C];
    s32 guise_timer;
    u8 pad2520[0x14];
    ItemSwitchPad *unk_2534;
} MpHeroItemState;


__asm__(".extern D_L39_0024B9C8, 16");
extern u8 hero_value16_spare_handle[];
extern struct MpWeaponTable mp_weapon_table[];

extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_camera_option_active_mp(void *);
extern s32 timer_tick_byte(void *);
extern void hero_fire_anim_pairs_clear_mp(void *);
extern void hero_fire_anim_stop_mp(void *);
extern s32 func_L01_004944E8_00640738(s32);
extern void camera_fixed_update_noop(s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Returns the item table row for the item, using the upgraded row when the hero's weapon is
   upgraded. */
static __inline__ struct MpWeaponTable *FindE_00640738(MpHeroItemState *ratchet, s32 item) {
    if (hero_weapon_upgraded_mp(ratchet, item)) {
        return &mp_weapon_table[mp_weapon_table[item].mp_weapon_index2];
    }
    return &mp_weapon_table[item];
}

/* Store v into the protected variable whose handle byte is *h. The key multiply reads hk, a second
   copy of the handle pointer: retail keeps that copy in its own register (`move $t0, $t2` ahead of the
   *h == 0 test) and uses it for nothing else; see docs/game/protected-values.md. */
static __inline__ void SetA_00640738(u8 *handle, u32 value) {
    u8 *hk = handle;
    ItemSpawnValueBuf buf;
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
    ItemSpawnValueBuf buf;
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
    ItemSpawnValueBuf buf;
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
    ItemSpawnValueBuf buf;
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
    ItemSpawnValueBuf buf;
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
    if (ratchet->pl[0].unk_24 == 2) {
        return ratchet->pl[0].unk_28;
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

/*
 * Item switching for one of the hero's two slots (0 hand, 1 the other, which probably holds
 * boots): takes requests from the pad, the game and the pending handles, and when the item changes
 * resets aim, animations and the slot state.
 */
void hero_item_switch_mp(MpHeroItemState *ratchet, s32 slot) {
    s32 changed, taken;
    u32 t, v, x1, x2, y, z;
    u32 w1, w2, w3, w4, w5, w6;
    s32 owned_bits;
    struct MpWeaponTable *e;

    if (slot == 0 && ratchet->item_select_blocked != 0 && ratchet->pl[0].unk_28 != 10) {
        ratchet->unk_1A12 = 1;
    }
    if (ratchet->no_firing != 0 && slot == 0 && (ratchet->unk_1A12 == 0 || ratchet->pl[0].unk_28 == 10)) {
        ratchet->unk_1A12 = 0;
        return;
    }
    changed = 0;
    if (pad_pressed_within(0x80, 3, 0, (s32)ratchet->unk_2534) == 0 && ratchet->unk_1A12 == 0) {
        goto L9D0;
    }
    if (slot != 0) {
        goto F30;
    }
    w1 = ratchet->pl[0].unk_28;
    if (w1 == 10) {
        goto L9D0;
    }
    if (ratchet->unk_1A13 != 0) {
        goto L9D0;
    }
    if (ratchet->unk_1A12 != 0 && w1 != 0) {
        SetA_00640738(&ratchet->h25[slot], w1);
    }
    { u32 st = 10; SetA_00640738(&ratchet->h1F[slot], st); }
    changed = 1;
L9D0:
    if (slot != 0) {
        goto F34;
    }
    if (ratchet->unk_1A13 == 0) {
        goto LCDC;
    }
    if (ratchet->pl[0].unk_28 == 0xB) {
        goto LCD0;
    }
    if (EqA_00640738(&ratchet->h1F[0], 0xB)) {
        goto LCD0;
    }
    if (EqB5_00640738(&ratchet->unk_19E6, 0x14)) {
        goto LCD0;
    }
    w2 = ratchet->pl[0].unk_28;
    if (w2 != 0) {
        SetA_00640738(&ratchet->h25[0], w2);
    }
    { u32 st = 0xB; SetA_00640738(&ratchet->h1F[0], st); }
    changed = 1;
LCD0:
    if (ratchet->unk_1A13 != 0) {
        goto F34;
    }
LCDC:
    t = ratchet->unk_2534->unk_1A4;
    if (!(t & 0x20)) {
        if (!(t & 8)) {
            goto F34;
        }
        if (hero_camera_option_active_mp(ratchet) == 0) {
            goto F34;
        }
    }
    if (ratchet->item_select_blocked != 0) {
        goto F34;
    }
    if (EqB5_00640738(&ratchet->state, 0x13) && ratchet->state_timer < 8) {
        goto F34;
    }
    if (EqB5_00640738(&ratchet->state, 0x14)) {
        goto F30;
    }
    w3 = ratchet->unk_18D0[slot];
    if (ratchet->pl[0].unk_28 == w3) {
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
    if (ratchet->item == 0) {
        goto L12C0;
    }
    owned_bits = GetC_00640738(&ratchet->unk_1A40);
    if ((((u32)owned_bits >> 14) & 1) == 0) {
        goto L12B4;
    }
    if (ratchet->unk_18D0[1] == 0xE && ratchet->pl[slot].unk_28 != 0) {
        goto L12B8;
    }
    { u32 st = 0xE; SetA_00640738(&ratchet->h19[1], st); }
    w4 = ratchet->pl[slot].unk_28;
    if (w4 != 0) {
        SetA_00640738(&ratchet->h25[slot], w4);
    } else {
        u32 st = 0x19;
        SetA_00640738(&ratchet->h25[slot], st);
    }
    goto L17B0;
L12B4:
L12B8:
    if (ratchet->item != 0) {
        goto L162C;
    }
L12C0:
    owned_bits = GetC_00640738(&ratchet->unk_1A40);
    if ((s16)owned_bits >= 0) {
        goto L162C;
    }
    if (ratchet->unk_18D0[1] == 0xF && ratchet->pl[slot].unk_28 != 0) {
        goto L162C;
    }
    { u32 st = 0xF; SetA_00640738(&ratchet->h19[1], st); }
    w5 = ratchet->pl[slot].unk_28;
    if (w5 != 0) {
        SetA_00640738(&ratchet->h25[slot], w5);
    } else {
        u32 st = 0x19;
        SetA_00640738(&ratchet->h25[slot], st);
    }
    goto L17B0;
L162C:
    if (ratchet->magnet_mode != 0) {
        goto L17B0;
    }
    if (ratchet->pl[1].unk_28 != 0xE) {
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
    w6 = ratchet->pl[slot].unk_28;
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
    owned_bits = GetC_00640738(&ratchet->unk_1A40);
    if (!((((s16)owned_bits) >> y) & 1)) {
        goto L20B8;
    }
L1CEC:
    v = Map_00640738(GetA_00640738(&ratchet->h25[slot]));
    if (!EqA_00640738(&ratchet->h25[slot], 0xA)) {
        ratchet->unk_18D0[slot] = v;
    }
    SetAVN_00640738(&ratchet->h1F[slot], v);
    ClrA_00640738(&ratchet->h25[slot]);
    if (slot == 0) {
        z = GetA_00640738(&ratchet->h1F[0]);
        e = FindE_00640738(ratchet, z);
        e->unk_1C = 0x20;
    }
    changed = 1;
L20B8:
    if (slot != 0) {
        goto L2630;
    }
    if (ratchet->guise_timer == 0) {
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
    ClrB3_00640738(&ratchet->unk_1A31);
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
        ratchet->unk_18D0[slot] = 0;
        goto L2DA4;
    }
    if (slot == 0 && ratchet->unk_18D0[0] != 0) {
        y = GetA_00640738(&ratchet->h19[0]);
    }
    CopyA_00640738(&ratchet->h1F[slot], &ratchet->h19[slot]);
    ratchet->unk_18D0[slot] = GetA_00640738(&ratchet->h1F[slot]);
    if (slot != 0) {
        goto L2DA4;
    }
    z = GetA_00640738(&ratchet->h1F[0]);
    e = FindE_00640738(ratchet, z);
    e->unk_1C = 0x20;
L2DA4:
    changed = 1;
    taken = 1;
    goto L2E74;
L2DB0:
    ClrA_00640738(&ratchet->h19[slot]);
L2E74:
L2E78:
    if (ratchet->pl[slot].unk_1C == 2) {
        changed = 0;
    }
    if (ratchet->pl[slot].unk_1C == 1) {
        if (ratchet->pl[slot].unk_19 == 0) {
            ratchet->pl[slot].unk_19 = ratchet->pl[slot].unk_1D;
        }
    }
    if (timer_tick_byte(&ratchet->pl[slot].unk_19) == 0) {
        if (ratchet->unk_1A13 != 0 && ratchet->firing != 0 && IsMode_00640738(Mode_00640738(ratchet))) {
            if (ratchet->fire_layers != 0) {
                ratchet->unk_754 = 1;
            }
            ratchet->unk_24FF = 1;
            ratchet->firing = 0;
            ratchet->unk_1A05 = 0;
            ratchet->pl[slot].unk_19 = 0;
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
    SetB3_00640738(&ratchet->unk_1A31, GetA_00640738(&ratchet->h1F[0]));
    changed = 0;
L30BC:
    if (GetB3_00640738(&ratchet->unk_1A31) == 0) {
        goto L3474;
    }
    z = GetB3_00640738(&ratchet->unk_1A31);
    z = FindE_00640738(ratchet, z)->primary;
    if (func_L01_004944E8_00640738(z) == 0) {
        camera_fixed_update_noop(z);
        goto L3474;
    }
    SetA_00640738(&ratchet->h1F[slot], GetB3_00640738(&ratchet->unk_1A31));
    ClrB3_00640738(&ratchet->unk_1A31);
    changed = 1;
L3474:
    if (changed != 0) {
        ratchet->pl[slot].unk_20 = 3;
        hero_fire_anim_pairs_clear_mp(ratchet);
        ratchet->idle_timer = rand_int_mp(0x2A, 0x4B);
        if (ratchet->firing != 0) {
            hero_fire_anim_stop_mp(ratchet);
        }
        if (slot == 0) {
            switch (GetA_00640738(&ratchet->h1F[0])) {
            case 3:
                ratchet->look_cam_range = 200.0f;
                break;
            case 4:
                ratchet->look_cam_range = 120.0f;
                break;
            case 1:
                ratchet->look_cam_range = 35.0f;
                break;
            case 2:
                ratchet->look_cam_range = 30.0f;
                break;
            case 10:
            case 11:
                ratchet->look_cam_range = 0.0f;
                break;
            default:
                ratchet->look_cam_range = 20.0f;
                break;
            }
            ratchet->look_cam_flags &= 0xFFDF;
        }
        ratchet->pl[slot].unk_1A = 0;
        ClrA_00640738(&ratchet->h19[slot]);
        ratchet->unk_1A12 = 0;
        z = GetA_00640738(&ratchet->h1F[slot]);
        if (slot == 0) {
            e = FindE_00640738(ratchet, z);
            if (e->tag != GetB3b_00640738(&ratchet->unk_1A17)) {
                if (ratchet->unk_740 != 0) {
                    ratchet->unk_740->unk_34 = 1;
                }
                if (ratchet->unk_744 != 0) {
                    ratchet->unk_744->unk_34 = 1;
                }
            }
        }
        if (ratchet->pl[slot].moby != 0 && ratchet->pl[slot].moby->unk_24->unk_0C >= 3) {
            moby_anim_blend(ratchet->pl[slot].moby, 2, 0, 2);
        }
        if (ratchet->pl[slot].moby2 != 0 && slot != 3 && ratchet->pl[slot].moby2->unk_24->unk_0C >= 3) {
            moby_anim_blend(ratchet->pl[slot].moby2, 2, 0, 2);
        }
        ratchet->pl[slot].unk_24 = 3;
    } else if (taken != 0) {
        ClrA_00640738(&ratchet->h1F[slot]);
    }
}
/* localdecomp:end func_L39_00640738 */
