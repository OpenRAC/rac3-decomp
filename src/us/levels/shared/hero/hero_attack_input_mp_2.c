#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `hero_pending_state_22_start_mp` in
 * src/levels/shared/hero/hero_attack_input_mp.c. Constants changed from PAL to NTSC-U: 5 -> 6.
 */
extern u8 hero_value_decode_table_us[];

/* localdecomp:start func_L39_0065C8D0 */

typedef struct HeroPendingStateMethods {
    u8 pad0[0x34];
    void (*fn34)(void *, s32, s32, s32, s32);
} HeroPendingStateMethods;


extern void hero_fire_anim_stop_mp(void *);

/* Checks several values decoded from a byte table at the view's +0x19E4 and, when the conditions
 * hold and a flag is set, calls `hero_fire_anim_stop_mp`, sets state 2, asks the vtable fn34 with 0x22 and
 * returns 1, else 0. */
s32 hero_pending_state_22_start_mp_us(struct MpHero *s) {
    HeroPendingDecodeBuf buf;

    if (({
            u32 r;
            u8 *q = &s->state;
            if (*q == 0) {
                r = 0;
            } else {
                u32 a, b;
                s32 n = *q;
                s32 k = ((u32)q - n) & 7;
                s32 m = n + 1;
                s32 i;
                u8 *d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                r = b;
            }
            r == 2;
        }) ||
        ({
            u32 r;
            u8 *q = &s->state;
            if (*q == 0) {
                r = 0;
            } else {
                u32 a, b;
                s32 n = *q;
                s32 k = ((u32)q - n) & 7;
                s32 m = n + 1;
                s32 i;
                u8 *d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                r = b;
            }
            r == 3;
        }) ||
        ({
            u32 r;
            u8 *q = &s->state;
            if (*q == 0) {
                r = 0;
            } else {
                u32 a, b;
                s32 n = *q;
                s32 k = ((u32)q - n) & 7;
                s32 m = n + 1;
                s32 i;
                u8 *d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                r = b;
            }
            r == 0;
        })) {
        if (s->firing != 0 && s->unk_30C < 6 && s->stick_mag < 0.7f) {
            if (({
                    u8 r;
                    u8 *q = &s->unk_1A17[0];
                    if (*q == 0) {
                        r = 0;
                    } else {
                                u32 a, b;
                        s32 n = *q;
                        s32 k = ((u32)q - n) & 7;
                        s32 m = n + 1;
                        s32 i;
                        u8 *d = buf.b;
                        for (i = 0; i < 24; i += 3) {
                            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
                        }
                        a = buf.w[0] ^ (u32)q;
                        b = buf.w[1] ^ a;
                        buf.w[0] = a;
                        buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
                        r = buf.b[4];
                    }
                    r;
                }) == 0) {
                hero_fire_anim_stop_mp(s);
                s->fire_layers_fade = 2;
                ((struct HeroPendingStateMethods *)s->vtable)->fn34(s, 0x22, 1, 0, 1);
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0065C8D0 */
