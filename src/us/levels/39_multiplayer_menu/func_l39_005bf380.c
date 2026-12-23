#include "common.h"
#include "names/us/levels/level_39.h"

/* localdecomp:start func_L39_005BF380 */
typedef struct {
    s32 offset;
    s32 pad;
} Ent_L39_005BF380;
extern struct {
    u8 pad0[0x79A4];
    s32 base;
    u8 pad79A8[0x40];
    Ent_L39_005BF380 tab[1];
} mp_disc_directory_level_us;
extern struct {
    u8 pad0[0x90];
    u32 slot[1];
} mp_sound_state_us;
extern void func_L39_005BF310(void);
extern void func_00193978(s32, s32, void (*)(void), unsigned long);

/* Starts loading the table entry idx: if it has a nonzero offset it marks the slot as pending (-1)
 * and queues the read with func_00193978 and a completion callback, else marks the slot 0. */
void func_L39_005BF380(s32 idx) {
    s32 off = mp_disc_directory_level_us.tab[idx].offset;

    if (off != 0) {
        mp_sound_state_us.slot[idx + 1] = 0xFFFFFFFF;
        func_00193978(off + mp_disc_directory_level_us.base, 0, func_L39_005BF310, (u32)&mp_sound_state_us.slot[idx + 1]);
    } else {
        mp_sound_state_us.slot[idx + 1] = 0;
    }
}
/* localdecomp:end func_L39_005BF380 */
