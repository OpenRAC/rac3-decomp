#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_movie.h"

extern u8 hero_value_decode_table_us[];
extern struct MpPlayerSettings mp_player_settings_us;

/* localdecomp:start func_L39_0063C608 */
typedef union Buf_0063EE68 {
    u8 b[8];
    u32 w[2];
} Buf_0063EE68;

extern void hero_equip_items_mp_us(void *);
extern void hero_place_item_mobys_mp(void *, void *);
extern void hero_item_glow_mp_us(void *);
extern void gadget_events_update_us(void *);
extern void hand_slots_update_mp(void *);

#define DECRYPT(OFF)                                                         \
    {                                                                        \
        u8 *q = s + (OFF);                                                   \
        if (*q == 0) {                                                       \
            dec = 0;                                                         \
        } else {                                                             \
            u32 a;                                                           \
            u32 b;                                                           \
            s32 n;                                                           \
            s32 k;                                                           \
            s32 m;                                                           \
            s32 i;                                                           \
            u8 *d;                                                           \
            n = *q;                                                          \
            k = ((u32)q - n) & 7;                                            \
            m = n + 1;                                                       \
            d = buf.b;                                                       \
            for (i = 0; i < 40; i += 5) {                                    \
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];              \
            }                                                                \
            a = buf.w[0] ^ (u32)q;                                           \
            b = buf.w[1] ^ a;                                                \
            buf.w[0] = a;                                                    \
            buf.w[1] = b;                                                    \
            dec = b;                                                         \
        }                                                                    \
    }

/* Per-frame update of an actor record: sets byte 0x1A10 when a decoded value is 0x31, 0x8F or 3
 * (else clears it), updates flag 8 from a per-slot table, then runs several update helpers on it. */
void hero_items_update_mp_us(u8 *s) {
    Buf_0063EE68 buf;
    u32 dec;
    s32 eq;

    DECRYPT(0x19E4)
    eq = dec == 0x31;
    if (eq) {
        ((struct MpHero *)s)->fall_fade_pending = 1;
    } else {
        DECRYPT(0x19E4)
        eq = dec == 0x8F;
        if (eq) {
            ((struct MpHero *)s)->fall_fade_pending = 1;
        } else {
            DECRYPT(0x19E6)
            eq = dec == 3;
            if (eq) {
                ((struct MpHero *)s)->fall_fade_pending = 1;
            } else {
                ((struct MpHero *)s)->fall_fade_pending = 0;
            }
        }
    }
    hero_equip_items_mp_us(s);
    if (((struct MpHero *)s)->item_in_hand != 0xA) {
        if (mp_player_settings_us.time[((struct MpHero *)s)->player_index] != 0) {
            ((struct MpHero *)s)->fire_button |= 8;
        } else if (((struct MpHero *)s)->fire_button & 8) {
            ((struct MpHero *)s)->fire_button &= ~8;
        }
    }
    hero_place_item_mobys_mp(s, ((struct MpHero *)s)->body_moby);
    if ((((u8 *)((struct MpHero *)s)->body_moby))[0x31] != 0) {
        hero_item_glow_mp_us(s);
    }
    gadget_events_update_us(&((struct MpHero *)s)->owned_items[0]);
    hand_slots_update_mp(s);
}
/* localdecomp:end func_L39_0063C608 */
