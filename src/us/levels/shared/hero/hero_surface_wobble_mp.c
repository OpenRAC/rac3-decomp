#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

extern u8 hero_value_decode_table_us[];

/* localdecomp:start func_L39_0062F468 */
typedef union SurfaceWobbleScrambleBuf {
    u8 b[8];
    u32 w[2];
} SurfaceWobbleScrambleBuf;

extern void moby_wobble(void *, void *, void *, f32, f32, f32);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2524];
    /* 0x2524 */ void *unk_2524;
} HeroSurfaceWobbleMpData;


/*
 * Decodes the scrambled value of the object and, only if it equals 0x7E, calls `moby_wobble` with
 * the object's field and fixed angle limits.
 */
void hero_surface_wobble_mp_us(u8 *s) {
    SurfaceWobbleScrambleBuf buf;
    u32 dec;
    s32 eq;

    {
        u8 *q = s + 0x19E4;
        if (*q == 0) {
            dec = 0;
        } else {
            u32 a;
            u32 b;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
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
    eq = dec == 0x7E;
    if (!eq) {
        {
            u8 *q = s + 0x19E4;
            if (*q == 0) {
                dec = 0;
            } else {
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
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
        eq = dec == 0x90;
        if (!eq) {
            return;
        }
        {
            u8 *q = s + 0x19E7;
            if (*q == 0) {
                dec = 0;
            } else {
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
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
        eq = dec == 0x7E;
        if (!eq) {
            return;
        }
    }
    moby_wobble(((HeroSurfaceWobbleMpData *)s)->unk_2524, s + 0x1400, s + 0x1404, DEG_TO_RAD(10.0f), DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
}
/* localdecomp:end func_L39_0062F468 */
