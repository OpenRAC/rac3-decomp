#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_hero_records.h"
#include "common.h"
#include "structs/moby.h"
extern u8 hero_value_decode_table_us[];
extern void hero_equip_items_mp_us(struct HeroEquipItemsRecord *);
#include "vu0.h"
#include "structs/globals_weapons.h"
#include "structs/hero_types.h"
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
                *b_++ = hero_value_decode_table_us[m_ + ((k_ + i_) & 7) * 255]; \
            } \
            t0.w[0] ^= (u32)p_; \
            t0.w[1] ^= t0.w[0]; \
            x_ = t0.w[1]; \
        } \
        x_; \
    })
#define HERO_0063F0C8 (*(u8 **)&g->body_moby)
#undef HERO_0063F0C8
#undef DEC_0063F0C8

/* localdecomp:start func_L39_0063D538 */
extern u32 mp_menu_frame_count_us;
extern s32 frame_count_mp_us;
extern u8 hero_value16_decode_table_us[];
extern u8 hero_weapon_bits_decode_table_us[];
extern u8 hero_fire_frame_decode_table_us[];
extern u8 hero_value_spare_handle_us[];
extern struct MpWeaponTable mp_weapon_table_us[];
extern s32 hero_weapon_upgraded_mp_us(void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ long unk_38;
} HeroEquipItemsRecordUnk2524;


/* Returns the item table row for the item, using the upgraded row when the hero's weapon is
   upgraded. */
static __inline__ struct MpWeaponTable *Item_0063FDA8f(u8 *g, s32 n) {
    if (hero_weapon_upgraded_mp_us(g, n)) {
        struct MpWeaponTable *t = &mp_weapon_table_us[n];
        return &mp_weapon_table_us[t->mp_weapon_index2];
    }
    return &mp_weapon_table_us[n];
}

/* Reads the protected 16-bit value of the handle from the `hero_value16_decode_table` pool (0 for
   an empty handle). */
static __inline__ u32 GetA_0063FDA8(u8 *q) {
    ItemSpawnValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;
    u32 r;

    if (*q == 0) {
        r = 0;
    } else {
        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 24; i += 3) {
            *d++ = hero_value16_decode_table_us[((k + i) & 7) * 0xC1 + m];
        }
        a = buf.w[0] ^ (u32)q;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        r = buf.w[1];
    }
    return r;
}

/* Returns whether the protected value of the handle equals value. */
static __inline__ s32 EqA_0063FDA8(u8 *q, u32 v) {
    return GetA_0063FDA8(q) == v;
}

/* Reads a protected word from the `hero_fire_frame_decode_table` pool (0 for an empty handle). */
static __inline__ u32 GetT_0063FDA8(u8 *p) {
    u8 *q = p;
    ItemSpawnValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_fire_frame_decode_table_us[((k + i) & 7) * 0xC1 + m];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Reads the protected 16-bit value of the handle from the `hero_weapon_bits_decode_table` pool.
   */
static __inline__ s16 GetC_0063FDA8(u8 *q) {
    ItemSpawnValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_weapon_bits_decode_table_us[((k + i) & 7) * 0xD1 + m];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

static __inline__ void SetB_0063FDA8(u8 *h, u8 v) {
    u8 *hk = h;
    ItemSpawnValueBuf buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *p;

    if (*h == 0) {
        *h = ++hero_value_decode_table_us[0];
    } else {
        u8 t = *h;
        *h = hero_value_spare_handle_us[0];
        hero_value_spare_handle_us[0] = t;
    }
    k = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 0x1FE];
    o = ((u32)h - *h) & 7;
    buf.b[4] = v;
    buf.w[0] = (u32)h ^ k;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ k;
    id = *h + 1;
    p = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table_us[id + ((o + i) & 7) * 0xFF] = *p++;
    }
}

/* Spawns the hero's item mobys when a slot is empty: the hand item (the requested one, else the
   last weapon or the wrench) with its remaining fire delay and empty flag, and the second-slot
   item's two mobys. */
void hero_equip_items_mp_us(struct HeroEquipItemsRecord *g) {
    extern struct Moby *moby_spawn_us(s32, s32);
    extern void moby_remove_us(void *);
    extern void moby_anim_blend_us(void *, s32, s32, s32);
    struct HeroEquipItemsRecord2 *o;
    s32 elapsed;
    u8 *gn;

    if ((void *)g->item_moby == 0 && (s32)mp_menu_frame_count_us > g->unk_464 &&
        (GetA_0063FDA8(g->unk_1A19) == 0 || EqA_0063FDA8(g->unk_1A19, GetA_0063FDA8(g->unk_1A1F)))) {
        s32 n = GetA_0063FDA8(g->unk_1A1F);
        if (n == 0) {
            n = 10;
            if (g->unk_18D0 != 0) {
                n = g->unk_18D0;
            }
        }
        g->item_in_hand = n;
        o = moby_spawn_us(Item_0063FDA8f(g, n)->primary, 128);
        if (o != 0) {
            o->draw_dist = 255;
            o->in_view = 1;
            o->light = ((HeroEquipItemsRecordUnk2524 *)g->body_moby)->unk_38;
            o->body_moby = g->body_moby;
            if (g->is_local == 0) {
                o->lod_dist = 0;
            }
            if ((u8 *)o->pclass != 0 && ((u8 *)o->pclass)[6] != 0) {
                o->metal_dist = 16;
            }
            g->item_moby = o;
            g->unk_474 = 2;
            g->unk_468 = 0;
            elapsed = frame_count_mp_us - GetT_0063FDA8(&((u8 *)g)[n + 0x1A42]);
            gn = (u8 *)g + n;
            if (elapsed >= 0) {
                if ((s32)(1.0f / Item_0063FDA8f(g, n)->rate * 60.0f) < elapsed) {
                    g->timer_328 = 0.0f;
                } else {
                    g->timer_328 = ((s32)(1.0f / Item_0063FDA8f(g, n)->rate * 60.0f) - elapsed) * 0.0166666675f;
                }
            }
            g->unk_1A0D = 0;
            g->unk_458 = 0;
            if (g->is_local != 0) {
                g->unk_1DAC = 0;
            }
            if (Item_0063FDA8f(g, n)->enabled != 0 && GetC_0063FDA8(gn + 0x1A52) == 0) {
                g->unk_468 = 0xFF;
            }
            if (n == 10) {
                o->collector_uid = g->collector_uid;
                g->fire_button = 128;
                g->unk_474 = 2;
                moby_anim_blend_us(o, 1, 0, 1);
            } else {
                g->fire_button = 32;
            }
            n = g->item_in_hand;
            SetB_0063FDA8(g->unk_1A17, Item_0063FDA8f(g, n)->tag);
        }
    }
    if ((void *)g->unk_4F0 != 0) {
        moby_remove_us(g->unk_4F0);
        g->unk_4F0 = 0;
    }
    if ((void *)g->item_moby_4A0 == 0) {
        s32 n = g->unk_18D4;
        struct Moby *o;
        g->item_on_feet = n;
        if (n != 0) {
            o = moby_spawn_us(Item_0063FDA8f(g, n)->primary, 128);
            if (o != 0) {
                o->draw_dist = 128;
                o->in_view = 1;
                o->light = ((HeroEquipItemsRecordUnk2524 *)g->body_moby)->unk_38;
                o->update = 0;
                if ((u8 *)o->pclass != 0 && ((u8 *)o->pclass)[6] != 0) {
                    o->metal_dist = 16;
                }
                g->item_moby_4A0 = o;
                g->unk_4C4 = 2;
            }
            n = g->item_on_feet;
            o = moby_spawn_us(Item_0063FDA8f(g, n)->secondary, 128);
            if (o != 0) {
                o->draw_dist = 128;
                o->in_view = 1;
                o->light = ((HeroEquipItemsRecordUnk2524 *)g->body_moby)->unk_38;
                o->update = 0;
                if ((u8 *)o->pclass != 0 && ((u8 *)o->pclass)[6] != 0) {
                    o->metal_dist = 16;
                }
                g->item_moby_4A4 = o;
                g->unk_4C4 = 2;
            }
        }
    }
}
/* localdecomp:end func_L39_0063D538 */
