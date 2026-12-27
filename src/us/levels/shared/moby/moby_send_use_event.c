#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/mp_match.h"

extern s32 moby_is_class_1f1e(u8 *a0);

/* localdecomp:start func_L40_00421FA0 */
extern f32 vec_distance_squared(void *, void *);
extern s32 moby_guber_event_new(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 match_enabled_player_count(void);
extern s32 mp_source_enabled(s32);
extern s32 mp_rand_us(void);
extern s32 mp_source_to_stat_slot(u32);
extern s32 mp_stat_slot_to_source(s32);
extern void guber_event_write(s32 a0, void *a1, s32 a2);
extern u8 *mp_player_table_us[8] __attribute__((section(".sdata")));
extern struct MpMatchSettings *D_L40_002417C0;

/* Chooses a random other player from a bitmask and sends that player's id in a network message for
 * the moby, after checking whether the other moby is within 4.0 of it and no other moby within
 * 20.0. */
void moby_send_use_event_us(u8 *self, u8 *other) {
    s32 r = 0;
    s32 i;
    s32 j;
    struct MpPlayerTableRecord *p;
    s32 h;
    u8 bits;
    s32 k;
    s32 n;
    s32 me;
    u8 buf[1];

    if (other == 0 || !(vec_distance_squared(other + 0xA0, self + 0x10) < 4.0f)) {
        r = 250;
    } else {
        for (i = 0; i < 8; i++) {
            p = mp_player_table_us[i];
            if (p != 0 && p != other && vec_distance_squared(other + 0xA0, &p->unk_A0) < 20.0f) {
                r = 250;
                break;
            }
        }
    }
    h = moby_guber_event_new((s32)self, 0, 0, r);
    if (moby_is_class_1f1e(self) != 0) {
        bits = D_L40_002417C0->options.weapon_mask;
        k = 0;
        n = match_enabled_player_count();
        if (mp_source_enabled(1) != 0) {
            n--;
        }
        if (n >= 2) {
            k = mp_rand_us() % n;
        }
        me = mp_source_to_stat_slot(1);
        for (j = 0; j < 8; j++) {
            if (j != me && ((bits >> j) & 1)) {
                if (k == 0) {
                    break;
                }
                k--;
            }
        }
        buf[0] = mp_stat_slot_to_source(j);
        guber_event_write(h, buf, 1);
    }
}
/* localdecomp:end func_L40_00421FA0 */
