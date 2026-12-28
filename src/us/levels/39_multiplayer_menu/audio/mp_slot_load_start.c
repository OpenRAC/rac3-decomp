#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005BF380 */
typedef struct {
    s32 offset;
    s32 pad;
} Ent;
extern struct {
    u8 pad0[0x79A4 + DISC_TOC_SHIFT];
    s32 base;
    u8 pad79A8[0x40];
    Ent tab[1];
} mp_disc_directory_level_us;
extern struct {
    u8 pad0[0x90];
    u32 slot[1];
} mp_sound_state_us;
extern void func_L39_005BF310(void);
extern void sound_load_bank_async_us(s32, s32, void (*)(void), unsigned long);

/* Starts loading the table entry idx: if it has a nonzero offset it marks the slot as pending (-1)
 * and queues the read with `sound_load_bank_async_us` and a completion callback, else marks the slot 0. */
void mp_slot_load_start_us(s32 idx) {
    s32 off = mp_disc_directory_level_us.tab[idx].offset;

    if (off != 0) {
        mp_sound_state_us.slot[idx + 1] = 0xFFFFFFFF;
        sound_load_bank_async_us(off + mp_disc_directory_level_us.base, 0, func_L39_005BF310, (u32)&mp_sound_state_us.slot[idx + 1]);
    } else {
        mp_sound_state_us.slot[idx + 1] = 0;
    }
}
/* localdecomp:end func_L39_005BF380 */
