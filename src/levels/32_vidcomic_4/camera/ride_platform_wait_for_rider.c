#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */
extern void moby_set_state(void *, s32, s32);
extern void ride_platform_wait_for_rider(void *);

/* localdecomp:start func_L32_003B70F8 */
s32 moby_play_sound(s32, s32, void *);
void moby_set_state(void *, s32, s32);
s32 hero_is_on_moby(void *);
void ride_platform_move();
extern u8 sound_slots_base[];

/* State 5 of the platform: it bobs in place with its idle sound and starts off (state 2) when
   the hero stands on it. */
void ride_platform_wait_for_rider(void *moby) {
    s32 slot;
    void *sound_slot;
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    ride_platform_move();
    slot = *(s32 *)((u8 *)pvars + 0x258);
    if ((slot == -1) || (sound_slot = (slot << 7) + sound_slots_base, ((*(s32 *)((u8 *)sound_slot + 0xDC)) != moby)) || ((*(u8 *)((u8 *)sound_slot + 0xD0)) == 0)) {
        *(s32 *)((u8 *)pvars + 0x258) = moby_play_sound(5, 4, moby);
    }
    if (hero_is_on_moby(moby) != 0) {
        moby_set_state(moby, 2, -1);
    }
}
/* localdecomp:end func_L32_003B70F8 */
