#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_00423E90 (src/levels/shared/L40_00423528.c): 300 -> 360 */
/* localdecomp:start func_L40_004235C0 */
typedef int Q_00423E90 __attribute__((mode(TI)));

typedef union PickupScrambleBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[4];
    Q_00423E90 q;
} PickupScrambleBuf;

typedef struct PickupWeaponRow {
    s16 h0;
    u8 pad2[0x1E - 0x2];
    s16 h1E;
    u8 pad20;
    s8 b21;
    u8 pad22[0x80 - 0x22];
} PickupWeaponRow;

typedef struct PickupContentVars {
    u8 pad0[0x78];
    s32 w78;
    s32 w7C;
    s32 w80;
} PickupContentVars;

typedef struct G_00423E90 {
    u8 pad0[8];
    u32 w8;
} G_00423E90;

extern G_00423E90 mp_network_state_us;
extern u8 scramble_table_us[];
extern u8 scramble_spare_key_us[];
extern u8 hero_weapon_bits_decode_table_l40_us[];
extern u8 hero_weapon_bits_spare_handle_l40_us[];
__asm__(".extern D_L40_00248048, 16");
extern u32 scramble_key_multiplier_us;
extern PickupWeaponRow D_L40_003C3010[];

extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern void sound_set_offset_mp(s32, void *);
extern s32 moby_has_attachment(u8 *a0);
extern s32 moby_is_class_1f1e(u8 *a0);
extern s32 moby_is_class_1af2(u8 *);
extern s32 moby_is_class_1b0b(u8 *a0);
extern void mp_weapon_give(void *, s32, s32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void message_show(s32, s32, s32);
extern void orb_trail_init(s32, u8 *);
extern s32 mp_profile_flag_test_us(void *, s32);
extern void help_show_mp_us(void *, s32);

/* Handles an item pickup by the player r: reads obfuscated stored values, shows a message with
 * message_show when the player is active, or sets a 360 timer and the unlock for item 15. */
s32 pickup_give_to_player(u8 *a0, u8 *r) {
    PickupContentVars *s = *(PickupContentVars **)(a0 + 0x68);
    f32 f;
    f32 g;
    u32 x;
    s16 ok;

    if (r != 0) {
    f32 zero = 0.0f;
    {
        u8 *q = r + 0x2476;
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
        u8 *q = r + 0x19E6;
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
    if ((*(u32 *)r >> 28) == mp_network_state_us.w8) {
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
        mp_weapon_give(r + 0x1A40, s->w7C, 0);
        i = s->w7C;
        if (hero_weapon_upgraded_mp(r, i)) {
            e = D_L40_003C3010 + D_L40_003C3010[i].b21;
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

            q = (u8 *)(s->w7C + (u32)r); q += 0x1A52;
            vv = e->h1E;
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
        if (r[0x1A14] != 0) {
            PickupWeaponRow *e2;
            i = s->w7C;
            if (hero_weapon_upgraded_mp(r, i)) {
                e2 = D_L40_003C3010 + D_L40_003C3010[i].b21;
            } else {
                e2 = &D_L40_003C3010[i];
            }
            message_show(e2->h0, -1, r[0x24C9]);
        }
    } else if (moby_is_class_1f1e(a0)) {
        PickupWeaponRow *e;
        s32 i;
        mp_weapon_give(r + 0x1A40, s->w80, 0);
        i = s->w80;
        if (hero_weapon_upgraded_mp(r, i)) {
            e = D_L40_003C3010 + D_L40_003C3010[i].b21;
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

            q = (u8 *)(s->w80 + (u32)r); q += 0x1A52;
            vv = e->h1E;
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
        if (r[0x1A14] != 0) {
            PickupWeaponRow *e2;
            i = s->w80;
            if (hero_weapon_upgraded_mp(r, i)) {
                e2 = D_L40_003C3010 + D_L40_003C3010[i].b21;
            } else {
                e2 = &D_L40_003C3010[i];
            }
            message_show(e2->h0, -1, r[0x24C9]);
        }
    } else if (moby_is_class_1af2(a0)) {
        if (s->w78 != 0) {
            orb_trail_init(s->w78, r);
            s->w78 = 0;
        }
        {
            u8 *q = r + 0x2554;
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
            u8 *q = r + 0x2476;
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
        if (r[0x1A14] != 0) {
            *(s32 *)(r + 0x2514) = 360;
            if (mp_profile_flag_test_us(r, 15) == 0) {
                help_show_mp_us(r, 15);
            } else {
                message_show(0x1250, -1, r[0x24C9]);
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
