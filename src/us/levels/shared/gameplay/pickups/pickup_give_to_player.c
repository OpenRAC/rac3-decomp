#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* NTSC-U version of `pickup_give_to_player`. Constants changed from PAL to NTSC-U: 300 -> 360. */
/* localdecomp:start func_L40_004235C0 */


typedef struct PickupWeaponRow {
    s16 text;
    u8 pad2[0x1E - 0x2];
    s16 full_ammo;
    u8 pad20;
    s8 unk_21;
    u8 pad22[0x80 - 0x22];
} PickupWeaponRow;


extern PickupGiveToPlayerView mp_network_state_us;
extern u8 scramble_table_us[];
extern u8 scramble_spare_key_us[];
extern u8 hero_weapon_bits_decode_table_l40_us[];
extern u8 hero_weapon_bits_spare_handle_l40_us[];
__asm__(".extern D_L40_00248048, 16");
extern u32 scramble_key_multiplier_us;
extern PickupWeaponRow D_L40_003C3010[];

extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern void sound_set_offset_mp(s32, void *);
extern s32 moby_has_attachment(struct Moby *a0);
extern s32 moby_is_class_1f1e(struct Moby *a0);
extern s32 moby_is_class_1af2(struct Moby *);
extern s32 moby_is_class_1b0b(struct Moby *a0);
extern void mp_weapon_give(void *, s32, s32);
extern s32 hero_weapon_upgraded_mp_us(struct MpHero *, s32);
extern void message_show(s32, s32, s32);
extern void orb_trail_init_us(s32, struct MpHero *);
extern s32 mp_profile_flag_test_us(void *, s32);
extern void help_show_mp_us(void *, s32);

/* Handles an item pickup by the player r: reads obfuscated stored values, shows a message with
 * message_show when the player is active, or sets a 360 timer and the unlock for item 15. */
s32 pickup_give_to_player_us(struct Moby *a0, struct MpHero *r) {
    struct PickupVars *s = a0->pvar;
    f32 f;
    f32 g;
    u32 x;
    s16 ok;

    if (r != 0) {
    f32 zero = 0.0f;
    {
        u8 *q = r->health;
        PickupScrambleBuf buf;
        s32 n, k, m, i;
        u8 *d;
        if (*q == 0) {
            f = zero;
        } else {
            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = scramble_table_us[m + ((k + i) & 7) * 255];
            }
            buf.w[0] ^= (u32)q;
            buf.w[1] ^= buf.w[0];
            f = buf.f[1];
        }
    }
    ok = zero < f;
    if ((u8)ok) {
    {
        u8 *q = r->state_type;
        PickupScrambleBuf buf;
        s32 n, k, m, i;
        u8 *d;
        if (*q == 0) {
            x = 0;
        } else {
            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = scramble_table_us[m + ((k + i) & 7) * 255];
            }
            buf.w[0] ^= (u32)q;
            buf.w[1] ^= buf.w[0];
            x = buf.w[1];
        }
    }
    if ((x ^ 20) != 0) {
    if (((u32)r->collector_uid >> 28) == mp_network_state_us.unk_08) {
        s32 h = class_sound_play_mp(1, 0, a0, 0x1ABA);
        {
            PickupScrambleBuf fx;
            fx.q = 0;
            fx.f[2] = 0.5f;
            sound_set_offset_mp(h, &fx);
        }
    }
    if (moby_has_attachment(a0)) {
        PickupWeaponRow *e;
        s32 i;
        mp_weapon_give(r->owned_items, s->weapon_id_7C, 0);
        i = s->weapon_id_7C;
        if (hero_weapon_upgraded_mp_us(r, i)) {
            e = D_L40_003C3010 + D_L40_003C3010[i].unk_21;
        } else {
            e = &D_L40_003C3010[i];
        }
        {
            u8 *q;
            s16 vv;
            u8 *hk;
            PickupScrambleBuf buf;
            u32 key;
            s32 k, m, j, tt;
            u8 *dp;

            q = (u8 *)(s->weapon_id_7C + (u32)r); q += 0x1A52;
            vv = e->full_ammo;
            hk = q;
            if (*q == 0) {
                *q = ++hero_weapon_bits_decode_table_l40_us[0];
            } else {
                tt = *q;
                *q = hero_weapon_bits_spare_handle_l40_us[0];
                hero_weapon_bits_spare_handle_l40_us[0] = tt;
            }
            key = ((u32 *)hero_weapon_bits_decode_table_l40_us)[((u32)hk * scramble_key_multiplier_us) % 418];
            k = ((u32)q - *q) & 7;
            buf.h[2] = vv;
            buf.w[0] = (u32)q ^ key;
            buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
            m = *q + 1;
            dp = buf.b;
            for (j = 0; j < 24; j += 3) {
                hero_weapon_bits_decode_table_l40_us[((k + j) & 7) * 209 + m] = *dp++;
            }
        }
        if (r->is_local != 0) {
            PickupWeaponRow *e2;
            i = s->weapon_id_7C;
            if (hero_weapon_upgraded_mp_us(r, i)) {
                e2 = D_L40_003C3010 + D_L40_003C3010[i].unk_21;
            } else {
                e2 = &D_L40_003C3010[i];
            }
            message_show(e2->text, -1, r->local_player);
        }
    } else if (moby_is_class_1f1e(a0)) {
        PickupWeaponRow *e;
        s32 i;
        mp_weapon_give(r->owned_items, s->weapon_id_80, 0);
        i = s->weapon_id_80;
        if (hero_weapon_upgraded_mp_us(r, i)) {
            e = D_L40_003C3010 + D_L40_003C3010[i].unk_21;
        } else {
            e = &D_L40_003C3010[i];
        }
        {
            u8 *q;
            s16 vv;
            u8 *hk;
            PickupScrambleBuf buf;
            u32 key;
            s32 k, m, j, tt;
            u8 *dp;

            q = (u8 *)(s->weapon_id_80 + (u32)r); q += 0x1A52;
            vv = e->full_ammo;
            hk = q;
            if (*q == 0) {
                *q = ++hero_weapon_bits_decode_table_l40_us[0];
            } else {
                tt = *q;
                *q = hero_weapon_bits_spare_handle_l40_us[0];
                hero_weapon_bits_spare_handle_l40_us[0] = tt;
            }
            key = ((u32 *)hero_weapon_bits_decode_table_l40_us)[((u32)hk * scramble_key_multiplier_us) % 418];
            k = ((u32)q - *q) & 7;
            buf.h[2] = vv;
            buf.w[0] = (u32)q ^ key;
            buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
            m = *q + 1;
            dp = buf.b;
            for (j = 0; j < 24; j += 3) {
                hero_weapon_bits_decode_table_l40_us[((k + j) & 7) * 209 + m] = *dp++;
            }
        }
        if (r->is_local != 0) {
            PickupWeaponRow *e2;
            i = s->weapon_id_80;
            if (hero_weapon_upgraded_mp_us(r, i)) {
                e2 = D_L40_003C3010 + D_L40_003C3010[i].unk_21;
            } else {
                e2 = &D_L40_003C3010[i];
            }
            message_show(e2->text, -1, r->local_player);
        }
    } else if (moby_is_class_1af2(a0)) {
        if ((s32)s->held_model != 0) {
            orb_trail_init_us((s32)s->held_model, r);
            s->held_model = 0;
        }
        {
            u8 *q = r->scrambled;
            PickupScrambleBuf buf;
            s32 n, k, m, i;
            u8 *d;
            if (*q == 0) {
                g = 0.0f;
            } else {
                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = scramble_table_us[m + ((k + i) & 7) * 255];
                }
                buf.w[0] ^= (u32)q;
                buf.w[1] ^= buf.w[0];
                g = buf.f[1];
            }
        }
        {
            u8 *q = r->health;
            u8 *hk = q;
            PickupScrambleBuf buf;
            u32 key;
            s32 k, m, i, tt;
            u8 *d;
            if (*q == 0) {
                *q = ++scramble_table_us[0];
            } else {
                tt = *q;
                *q = scramble_spare_key_us[0];
                scramble_spare_key_us[0] = tt;
            }
            key = ((u32 *)scramble_table_us)[((u32)hk * scramble_key_multiplier_us) % 510];
            k = ((u32)q - *q) & 7;
            buf.w[0] = (u32)q ^ key;
            buf.f[1] = g;
            buf.w[1] ^= key;
            m = *q + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                scramble_table_us[m + ((k + i) & 7) * 255] = *d++;
            }
        }
        if (r->is_local != 0) {
            r->unk_2514 = 360;
            if (mp_profile_flag_test_us(r, 15) == 0) {
                help_show_mp_us(r, 15);
            } else {
                message_show(0x1250, -1, r->local_player);
            }
        }
    } else {
        moby_is_class_1b0b(a0);
    }
    return 1;
    }
    }
    }
    return 0;
}
/* localdecomp:end func_L40_004235C0 */
