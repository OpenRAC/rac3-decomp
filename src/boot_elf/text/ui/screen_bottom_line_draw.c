#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/screen_bottom_line_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00381080 */
typedef unsigned int U128_00381080 __attribute__((mode(TI)));
extern u8 *packet_write_ptr_short;
extern u8 *packet_write_ptr;
__asm__(".extern D_1DA050, 16");
extern U128_00381080 screen_bottom_line_giftag;

/* Appends a short drawing packet to the display list at `packet_write_ptr_short`: the GIF tag at `screen_bottom_line_giftag` and
   two vertices 512 pixels apart on one line (x 0x6FF8 and 0x8FF8, y 0x8FE8 in GS 1/16 pixel
   units). */
void front_screen_bottom_line_draw(void) {
    *(u32 *)(packet_write_ptr_short + 0) = 0x10000003;
    *(u32 *)(packet_write_ptr_short + 4) = 0;
    *(u32 *)(packet_write_ptr_short + 8) = 0;
    *(u32 *)(packet_write_ptr_short + 12) = 0x50000003;
    { u8 *p = packet_write_ptr_short; packet_write_ptr_short = p + 16; *(U128_00381080 *)(p + 16) = screen_bottom_line_giftag; }
    { u8 *p = packet_write_ptr_short; u8 *q = p + 16; packet_write_ptr_short = q;
    *(unsigned long *)(p + 16) = 0x101;
    *(unsigned long *)(q + 8) = 0x80000000UL;
    *(unsigned long *)(q + 16) = 0x8FE86FF8UL;
    *(unsigned long *)(q + 24) = 0x8FE88FF8UL;
    }
    packet_write_ptr = packet_write_ptr_short + 32;
}
/* localdecomp:end func_00381080 */

/* localdecomp:start func_00381140 */
extern void exec_disc_program(s32, s32);

/* Calls `exec_disc_program` with both arguments zero. */
void func_00381140(void) {
    exec_disc_program(0, 0);
}
/* localdecomp:end func_00381140 */

/* localdecomp:start func_00381160 */
extern void func_003BBB68(s32);
extern void card_set_buffer(void *);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern u8 front_save_data_buffer[];

/* Calls func_003BBB68(1), passes `front_save_data_buffer` to `card_set_buffer`, then calls `game_mode_push` with
   0x12, 1 and 7. */
void func_00381160(void) {
    func_003BBB68(1);
    card_set_buffer(front_save_data_buffer);
    game_mode_push(0x12, 1, 7, 0, 0);
}
/* localdecomp:end func_00381160 */

/* localdecomp:start func_003811A0 */
extern void func_003BBB68(s32);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);

/* Calls func_003BBB68(1), then `game_mode_push` with 0x12, 1 and 8. */
void func_003811A0(void) {
    func_003BBB68(1);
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
typedef struct { u8 pad[0x84]; s32 f84; } GuiBufferOwner;
extern GuiBufferOwner packet_buffer_info;
extern s32 display_is_50hz[];
extern s32 hud_gui;
__asm__(".extern D_001D5C78_003811E8, 16");
extern s32 func_0011A264(s32, s32, s32);
extern s32 operator_new_placement(s32, s32);
extern void *gui_memory_map_construct();
extern void gui_set_aspect_mode(s32);

/* Fills the 256 KB buffer at `packet_buffer_info`+0x84 with 0xCD, stores in `hud_gui` what `gui_memory_map_construct`
   sets up for it, and calls `gui_set_aspect_mode` with the first word of `display_is_50hz`. */
void front_end_gui_memory_init(void) {
    func_0011A264(packet_buffer_info.f84, 0xCD, 0x40000);
    hud_gui = (s32)gui_memory_map_construct(operator_new_placement(0x24F10, packet_buffer_info.f84), 0x40000);
    gui_set_aspect_mode(display_is_50hz[0]);
}
/* localdecomp:end func_003811E8 */
