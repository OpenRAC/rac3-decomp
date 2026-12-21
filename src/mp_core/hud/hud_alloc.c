#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

extern u8 *mp_hud_arena_cursor __attribute__((section(".data")));
extern u8 *mp_hud_arena_end __attribute__((section(".data")));
extern void mp_init_hud_arena(void);

/* localdecomp:start mp_hud_alloc */
/* Takes `size` bytes, rounded up to 16, from the bump arena set up by func_00284B00; 0 when it
 * is full. Its callers (2865F8.c) also pass a flag, a source file name and a line, unused here. */
/* mp_hud_alloc: Return a 16-byte aligned block of size bytes from the HUD arena, or null on
   exhaustion. The flags, file and line arguments are unused. */
void *mp_hud_alloc(s32 size, s32 flags, char *file, s32 line) {
    u8 *block;

    if (mp_hud_arena_cursor == 0) {
        mp_init_hud_arena();
    }
    if (mp_hud_arena_end - mp_hud_arena_cursor < size) {
        return 0;
    }
    size = (size + 15) & 0xFFFFFFF0;
    block = mp_hud_arena_cursor;
    mp_hud_arena_cursor += size;
    return block;
}
/* localdecomp:end mp_hud_alloc */
TEXT_PADDING(2);
LINKER_REMNANT("asm/mp_core/remnants", func_00284BB8);
