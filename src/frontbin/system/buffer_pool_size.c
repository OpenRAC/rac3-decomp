#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void wad_decompress(u8 *, u32);
void wad_decompress(u8 *, u32);
extern void gui_highlight_apply_pulse(s32);
extern void wad_decompress();
extern s32 buffer_pool_size(s32);


/* localdecomp:start func_003BB530 */
extern int buffer_pool_slots[] __attribute__((section(".sdata")));
extern int buffer_pool_slot_flags[] __attribute__((section(".sdata")));

/* Returns the size of the pooled buffer at the given address (0x4F000 or 0x12C00), or -1 if it
   is not in the pool. */
int buffer_pool_size(int address)
{
    int count = 0;
    unsigned int large_size = 0x4F000;
    int *flags = buffer_pool_slot_flags;
    int *keys = buffer_pool_slots;
    do {
        count++;
        if (*keys == address)
            return (*flags & 1) ? large_size : 0x12C00;
        flags += 2;
        keys += 2;
    } while (count < 7);
    return -1;
}
/* localdecomp:end func_003BB530 */

/* localdecomp:start func_003BB590 */
extern f32 highlight_pulse_value;
extern s32 colour_lerp(f32, s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
/* Gives the element the current pulsing highlight color. */
void gui_highlight_apply_pulse(s32 element) {
    gui_element_set_colour_by_id(element, ((s32 (*)(s32, s32, f32))colour_lerp)(0x20000000, 0x402299DE, highlight_pulse_value));
}
/* localdecomp:end func_003BB590 */
