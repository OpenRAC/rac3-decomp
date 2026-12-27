#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vehicles_types.h"

/*
 * NTSC-U version of `timed_message_screen_enter` in src/boot_elf/text/vehicles/ship_moby_draw.c:
 * (boot_elf): 150 -> 180.
 */


extern void screen_chunk_load(s32, s32);
u8 scene_advance_frame_us(void);
u8 scene_advance_frame_us(void);
/* localdecomp:start func_U_003C0D18 */
extern ShipMobyDrawTimedMessageScreen timed_message_screen_us[];
extern s32 text_get(s32); extern s32 func_11BB58(void *, s32, s32);
extern void screen_fade_set(f32);
/* Enters a text message screen: copies message 0x14D7 into the screen's buffer, starts a
   180-frame timer in the first state and blacks the screen. Returns 1. */
s32 timed_message_screen_enter_us(void) {
    screen_chunk_load(0, 0);
    func_11BB58(timed_message_screen_us, text_get(0x14D7), 0x40);
    timed_message_screen_us[0].timer = 0xB4;
    timed_message_screen_us[0].state = 0;
    screen_fade_set(1.0f);
    return 1;
}
/* localdecomp:end func_U_003C0D18 */
