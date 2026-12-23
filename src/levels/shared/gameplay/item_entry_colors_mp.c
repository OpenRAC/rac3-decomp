#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00602258 */
typedef struct {
    u8 pad0[0x8];
    u8 unk8;
    u8 pad9[0x77];
} D_0049C950_t;

typedef struct {
    u8 pad0[0x1A41];
    u8 unk1A41;
} func_006197C0_t;

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} func_005FFAA8_buf;

extern func_006197C0_t *hero_local_get(s32);
extern u8 hero_weapon_bits_decode_table[];
extern D_0049C950_t mp_weapon_table[];

/* Picks the colors for an item's entry: color depends on whether bit arg1 of the player's
   scrambled 16-bit mask at +0x1A41 is set, and the two other outputs are orange only if the
   item's table byte at +8 is set, else 0. */
void item_entry_colors_mp(s32 player, s32 item, u32 *highlight_a, u32 *highlight_b, u32 *color) {
    func_005FFAA8_buf buf;
    func_006197C0_t *ratchet;
    s32 n;
    u8 *q;
    u8 *d;
    s32 k;
    s32 i;
    u16 mask;
    s32 m;
    u32 a;
    u32 b;

    *highlight_a = 0;
    *highlight_b = 0;
    ratchet = hero_local_get(player);
    q = &ratchet->unk1A41;
    if (ratchet->unk1A41 == 0) {
        mask = 0;
    } else {
        n = ratchet->unk1A41;
        k = ((u32)q - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 24; i += 3) {
            *d++ = hero_weapon_bits_decode_table[((k + i) & 7) * 209 + m];
        }
        a = buf.w[0] ^ (u32)q;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        mask = buf.h[2];
    }
    *color = (((s16)mask >> item) & 1) ? 0x70D04040 : 0x706EC8FF;
    if (((D_0049C950_t *)((item << 7) + (u32)mp_weapon_table))->unk8 != 0) {
        *highlight_a = 0x706EC8FF;
        *highlight_b = 0x706EC8FF;
    }
}
/* localdecomp:end func_L39_00602258 */
