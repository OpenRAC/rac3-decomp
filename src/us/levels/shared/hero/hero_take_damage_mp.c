#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `hero_take_damage_mp` in src/levels/shared/hero/hero_reset_body_mp.c: timer
 * 360 frames instead of 300.
 */
/* localdecomp:start func_L39_00638D98 */

extern u8 hero_value_decode_table_us[];
extern u8 hero_value_spare_handle_us[];
extern u32 mp_menu_frame_count_us;

static __inline__ void Prep_00638D98(u8 *q) {
    s32 t;
    if (*q == 0) {
        *q = ++hero_value_decode_table_us[0];
    } else {
        t = *q;
        *q = hero_value_spare_handle_us[0];
        hero_value_spare_handle_us[0] = t;
    }
}

static __inline__ f32 DecF_00638D98(u8 *q) {
    HeroHealthDecodeBuf buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0.0f;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.f[1];
}

static __inline__ void SetF_00638D98(u8 *q, f32 v) {
    u8 *hk = q;
    HeroHealthDecodeBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00638D98(q);
    key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[0] = (u32)q ^ key;
    buf.f[1] = v;
    buf.w[1] ^= key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

static __inline__ s32 LtF_00638D98(u8 *q, f32 v) {
    return DecF_00638D98(q) < v;
}


/*
 * Damages a local multiplayer hero: subtracts damage from the protected health, not below 0,
 * restarts the delay (360) and copies the health to the linked record.
 */
void hero_take_damage_mp_us(struct MpHero *g, s32 dmg) {
    if (g->is_local != 0 && dmg != 0) {
        u8 *q = g->health;
        f32 f = dmg;
        g->unk_24D4 = dmg;
        SetF_00638D98(q, DecF_00638D98(q) - f);
        if ((u8)LtF_00638D98(g->health, 0.0f)) {
            SetF_00638D98(g->health, 0.0f);
        }
        g->unk_2514 = 360;
        if (g->net_data != 0 && ((HeroHealthLink *)g->net_data)->unk_04 != 0) {
            ((HeroHealthLink *)g->net_data)->unk_04->unk_44 = DecF_00638D98(g->health);
        }
    }
}
/* localdecomp:end func_L39_00638D98 */
