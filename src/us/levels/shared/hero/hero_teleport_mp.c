#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_0061A850 */
extern u8 hero_value_decode_table_us[];
extern struct MpNetworkState mp_network_state_us[];
extern void hero_place_mp_us(void *, void *, void *, s32, s32, s32, s32);
extern void net_smooth_reset(s32, void *, s32);

/* Derives a scrambled value from the byte at self + 0x19E4 and a table (`hero_value_decode_table_us`), then calls
 * `hero_place_mp_us` with it and passes the block at self + 0xA0 to `net_smooth_reset`. */
void hero_teleport_mp_us(struct FlagRecord *self, void *a1, void *a2, s32 a3, s32 a4) {
    u32 buf[2];
    u8 *p;
    u8 *b;
    u8 *q;
    s32 x;
    s32 i;
    p = self->unk_19E4;
    if (*p == 0) {
        x = 0;
    } else {
        s32 n = *p;
        s32 m = n + 1;
        s32 k = ((s32)p - n) & 7;
        b = (u8 *)buf;
        for (i = 0; i < 40; i += 5) {
            *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        buf[0] ^= (u32)p;
        buf[1] ^= buf[0];
        x = buf[1];
    }
    q = &self->position;
    hero_place_mp_us(self, a1, a2, x, a4, a3, 0);
    net_smooth_reset((s32)self->net_data + 0x10, q, mp_network_state_us->time);
}
/* localdecomp:end func_L39_0061A850 */
