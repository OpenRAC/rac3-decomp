#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_004132C8 (src/levels/shared/L40_004132C8.c): 50 -> 60 */
/* localdecomp:start func_L40_00412AA8 */
extern void guber_event_read(u8 *, void *, s32);
extern void player_start_vehicle_board(u8 *g, void *pos, s32 a2, s32 a3, f32 f);
extern u8 *mp_player_table_us[8] __attribute__((section(".sdata")));
extern u8 *moby_array_base_us;
__asm__(".extern D_L40_002485DC, 16");

/* Reads an index, a 16-byte position, a float and a word from a message buffer (if its type is
 * below 8), then calls `player_start_vehicle_board` for the object at that index and stores the word in its
 * byte at +0x1A15. */
void vehicle_pad_net_event(u8 *self, u8 *buf) {
    s32 *vars = *(s32 **)(self + 0x68);
    s32 pos[4];
    s32 idx;
    f32 f;
    s32 b;

    if ((*(u32 *)buf & 0xF) < 8) {
        guber_event_read(buf, &idx, 4);
        guber_event_read(buf, pos, 16);
        guber_event_read(buf, &f, 4);
        guber_event_read(buf, &b, 4);
        if (mp_player_table_us[idx] != 0) {
            player_start_vehicle_board(mp_player_table_us[idx], pos, (s32)(moby_array_base_us + (vars[0] << 8)), 0x3C, f);
            mp_player_table_us[idx][0x1A15] = b;
        }
    }
}
/* localdecomp:end func_L40_00412AA8 */
