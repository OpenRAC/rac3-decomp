#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005BF328 */
extern struct {
    u8 pad0[0x79A4 + DISC_TOC_SHIFT];
    s32 base;
    u8 pad79A8[0x10];
    s32 f79B8;
} mp_disc_directory_level_us;
extern struct {
    u8 pad0[0x90];
    u32 slot[1];
} mp_sound_state_us;
extern void func_L39_005BF310(void);
extern void sound_load_bank_async_us(s32, s32, void (*)(void), unsigned long);

/* Sets a global slot to -1 and calls `sound_load_bank_async_us` with a base address, the callback
 * func_L39_005BF310 and the slot's address. */
void mp_slot_read_queue_us(void) {
    mp_sound_state_us.slot[0] = 0xFFFFFFFF;
    sound_load_bank_async_us(mp_disc_directory_level_us.f79B8 + mp_disc_directory_level_us.base, 0, func_L39_005BF310, (u32)&mp_sound_state_us.slot[0]);
}
/* localdecomp:end func_L39_005BF328 */
