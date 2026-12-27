#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/screen_bottom_line_draw.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00381080 */
typedef unsigned int U128_00381080 __attribute__((mode(TI)));
extern struct PacketWritePtr *packet_write_ptr_short;
extern u8 *packet_write_ptr;
__asm__(".extern D_1DA050, 16");
extern U128_00381080 screen_bottom_line_giftag;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ u32 unk_0C;
} PacketWritePtrShortData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} ScreenBottomLineDrawData;


/* Appends a short drawing packet to the display list at `packet_write_ptr_short`: the GIF tag at `screen_bottom_line_giftag` and
   two vertices 512 pixels apart on one line (x 0x6FF8 and 0x8FF8, y 0x8FE8 in GS 1/16 pixel
   units). */
void front_screen_bottom_line_draw(void) {
    *(u32 *)&packet_write_ptr_short->unk_00 = 0x10000003;
    *(u32 *)&((PacketWritePtrShortData *)packet_write_ptr_short)->unk_04 = 0;
    *(u32 *)&packet_write_ptr_short->unk_08 = 0;
    *(u32 *)&((PacketWritePtrShortData *)packet_write_ptr_short)->unk_0C = 0x50000003;
    { u8 *p = (u8 *)packet_write_ptr_short; packet_write_ptr_short = (struct PacketWritePtr *)(p + 16); *(U128_00381080 *)&((ScreenBottomLineDrawData *)p)->unk_10 = screen_bottom_line_giftag; }
    { struct PacketWritePtr *p = packet_write_ptr_short; struct PacketWritePtr *q = (struct PacketWritePtr *)&p->unk_10; packet_write_ptr_short = q;
    p->unk_10 = 0x101;
    *(unsigned long *)&q->unk_08 = 0x80000000UL;
    *(unsigned long *)&q->unk_10 = 0x8FE86FF8UL;
    *(unsigned long *)&q->unk_18 = 0x8FE88FF8UL;
    }
    packet_write_ptr = (u8 *)packet_write_ptr_short + 32;
}
/* localdecomp:end func_00381080 */

/* localdecomp:start func_00381140 */
extern void exec_disc_program(s32, s32);

/* Calls `exec_disc_program` with both arguments zero. */
void exec_disc_program_default(void) {
    exec_disc_program(0, 0);
}
/* localdecomp:end func_00381140 */

/* localdecomp:start func_00381160 */
extern void level_name_flag_set(s32);
extern void card_set_buffer(void *);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern u8 front_save_data_buffer[];

/* Calls `level_name_flag_set`(1), passes `front_save_data_buffer` to `card_set_buffer`, then calls `game_mode_push` with
   0x12, 1 and 7. */
void front_save_screen_open_7(void) {
    level_name_flag_set(1);
    card_set_buffer(front_save_data_buffer);
    game_mode_push(0x12, 1, 7, 0, 0);
}
/* localdecomp:end func_00381160 */

/* localdecomp:start func_003811A0 */

/* Calls `level_name_flag_set`(1), then `game_mode_push` with 0x12, 1 and 8. */
void front_save_screen_open_8(void) {
    level_name_flag_set(1);
    game_mode_push(0x12, 1, 8, 0, 0);
}
/* localdecomp:end func_003811A0 */

/* localdecomp:start func_003811D8 */
/* Empty function. */
s32 func_003811D8(void) {
}
/* localdecomp:end func_003811D8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003811E0);

/* localdecomp:start func_003811E8 */
extern GuiBufferOwner packet_buffer_info;
extern s32 display_is_50hz[];
extern s32 hud_gui;
__asm__(".extern D_001D5C78_003811E8, 16");
extern s32 mem_set(s32, s32, s32);
extern s32 operator_new_placement(s32, s32);
extern void *gui_memory_map_construct();
extern void gui_set_aspect_mode(s32);

/* Fills the 256 KB buffer at `packet_buffer_info`+0x84 with 0xCD, stores in `hud_gui` what `gui_memory_map_construct`
   sets up for it, and calls `gui_set_aspect_mode` with the first word of `display_is_50hz`. */
void front_end_gui_memory_init(void) {
    mem_set(packet_buffer_info.unk_84, 0xCD, 0x40000);
    hud_gui = (s32)gui_memory_map_construct(operator_new_placement(0x24F10, packet_buffer_info.unk_84), 0x40000);
    gui_set_aspect_mode(display_is_50hz[0]);
}
/* localdecomp:end func_003811E8 */
