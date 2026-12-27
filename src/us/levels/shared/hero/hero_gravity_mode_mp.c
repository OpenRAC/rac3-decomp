#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"

/* localdecomp:start func_L39_0062A5B0 */
typedef union {
    u8 b[8];
    u16 h[4];
    u32 w[2];
} Buffer;
extern s32 non_flat_gravity_mp_us;
__asm__(".extern D_L39_00242B3C, 16");
extern s32 D_001D72B0_sda;
extern u8 hero_value_decode_table_us[];
extern u8 hero_weapon_bits_decode_table_us[];

/*
 * Computes a status value from a moby's fields: starts from the short, decodes a scrambled value
 * against several checks, and returns 1 or 2 in some cases; returns 0 when a flag is set.
 */
s32 hero_gravity_mode_mp_us(struct HeroGravityModeRecord *s) {
    Buffer buf;
    u32 dec;
    s32 result = s->unk_2D8;
    if (non_flat_gravity_mp_us) { if (D_001D72B0_sda == 0) result = 2; }
    if (D_001D72B0_sda) goto force_one;
    else {
    {
        u8 *q = (u8 *)s + 0x19E4;
        if (*q == 0) {
            dec = 0;
        } else {
            u32 a, b;
            s32 n, k, m, i;
            u8 *d;
            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }

            a = buf.w[0] ^ (u32)q;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            dec = b;
        }
    }
    if ((dec ^ 0x3B) == 0) goto force_one;
    else {
    {
        u8 *q = (u8 *)s + 0x19E4;
        if (*q == 0) {
            dec = 0;
        } else {
            u32 a, b;
            s32 n, k, m, i;
            u8 *d;
            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }

            a = buf.w[0] ^ (u32)q;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            dec = b;
        }
    }
    if ((dec ^ 0x70) == 0 && !s->unk_378) goto force_one;
    else {
    {
        u8 *q = (u8 *)s + 0x19E4;
        if (*q == 0) {
            dec = 0;
        } else {
            u32 a, b;
            s32 n, k, m, i;
            u8 *d;
            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }

            a = buf.w[0] ^ (u32)q;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            dec = b;
        }
    }
    if ((dec ^ 0x6F) == 0) goto force_one;
    else if (s->unk_33E != 0) goto force_one;
    else if (s->unk_377) {
    u16 short_dec;
    {
        u8 *q = (u8 *)s + 0x1A40;
        if (*q == 0) {
            short_dec = 0;
        } else {
            u32 a, b, x;
            s32 n, k, m, i;
            u8 *d;
            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 24; i += 3) {
                *d++ = hero_weapon_bits_decode_table_us[m + ((k + i) & 7) * 209];
            }

            a = buf.w[0] ^ (u32)q;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            x = b >> 16;
            buf.w[1] = x / (((b ^ x) << 16) + 1);
            short_dec = buf.h[2];
        }
    }
    if ((short_dec >> 14) & 1) {
    {
        u8 *q = (u8 *)s + 0x19E4;
        if (*q == 0) {
            dec = 0;
        } else {
            u32 a, b;
            s32 n, k, m, i;
            u8 *d;
            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }

            a = buf.w[0] ^ (u32)q;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            dec = b;
        }
    }
    if (dec == 0) {
        if (s->unk_2DE < 4) { goto force_one; goto done; }
    }
    }
    }
    }
    }
    }
    goto done;
force_one:
    result = 1;
done:
    if (result == 1 && s->unk_378) result = 0;
    return result;
}
/* localdecomp:end func_L39_0062A5B0 */
