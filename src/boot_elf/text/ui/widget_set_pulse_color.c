#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/widget_set_pulse_color.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void gui_highlight_apply_pulse(s32);
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */
extern s32 screen_request_code[];
typedef struct {
    char pad_0[0x74];
    s32 field_74;      
    s32 field_78;       
} SaveScreenRequestBlock;
extern SaveScreenRequestBlock save_screen_request_block;
extern s32 screen_request_code[];
extern s8 level_save_picture_ids[1];
typedef struct { u8 pad[0xC]; u8 *buf[4]; } SaveListTextBuffers;
extern SaveListTextBuffers save_screen_request_block_003BB538[];
extern u8 D_002D0040[];
extern void fill_words();
typedef struct { u32 a; u32 b; } BufferPoolSlot;
extern BufferPoolSlot buffer_pool_slots_003BB5A8[1];
extern u8 front_end_active;
extern u8 buffer_pool_memory[];
extern void *buffer_pool_slots[];
extern u32 buffer_pool_slot_flags[];
extern s32 buffer_pool_size(s32);
extern void fill_words();
typedef struct { s32 id; s32 fl; } BufferPoolEntry;
typedef struct { u8 pad[4]; s16 f4; } MusicStreamView;
extern BufferPoolEntry buffer_pool_slots_003BB820[1];
extern s32 buffer_pool_slot_flags_003BB820[2];
extern s32 buffer_pool_slot_flags_003B5F88b[2];
extern MusicStreamView sound_stream_state[];
extern void disc_read_cancel();
extern s32 buffer_pool_slots_003BB8E8[];
extern s32 buffer_pool_slot_flags_003BB8E8[];

/* localdecomp:start func_003BB948 */
extern f32 highlight_pulse_value;
extern s32 colour_lerp(f32, s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
/* Colors widget a with a blend of two fixed colors at the current pulse value (`highlight_pulse_value`). */
void gui_highlight_apply_pulse(s32 widget_id) {
    gui_element_set_colour_by_id(widget_id, ((s32 (*)(s32, s32, f32))colour_lerp)(0x20000000, 0x402299DE, highlight_pulse_value));
}
/* localdecomp:end func_003BB948 */
