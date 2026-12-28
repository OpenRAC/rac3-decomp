#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `hero_surface_bob_mp`. Constants changed from PAL to NTSC-U: 0.139626 ->
 * 0.116355.
 */
extern u8 hero_value_decode_table_us[];

/* localdecomp:start func_L39_0062F290 */

extern void moby_bob(void *, void *, void *, f32, f32, f32);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2524];
    /* 0x2524 */ void *unk_2524;
} HeroSurfaceBobMpData;


/* Only when the hero state is 0x7E, or 0x90 with a second state 0x7E, drives the joint layer with
 * `moby_bob` using fixed values (0.3 and about 6.7 degrees). */
void hero_surface_bob_mp_us(u8 *s) {
    SurfaceBobScrambleBuf buf;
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
    moby_bob(((HeroSurfaceBobMpData *)s)->unk_2524, s + 0x13F8, s + 0x13FC, 0.3f, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME, -1.0f);
}
/* localdecomp:end func_L39_0062F290 */
