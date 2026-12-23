#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/do_gif_paging.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void do_gif_paging(void);
/* --- end of declarations from other files --- */

/* declarations of 3CE2E8.c's earlier functions (tools/port_from_us.py) */
typedef struct { u8 pad[0x20]; s16 *arr[1]; } S_3C8B28;
extern S_3C8B28 *sky_data_003CE450;
extern s32 sky_shell_rotation_matrix[2];
extern void mat4_from_euler_ee(void *, void *);
extern s32 sky_shell_rotate(s32, s32);
s32 sky_draw_shell(s32);
extern s32 level_frame_counter;
extern void *sky_data_003CE568;
extern s32 sky_last_draw_frame;
typedef struct Config_003C8CE0 {
    unsigned char padding[0xC];
    short count;
    unsigned char padding2[2];
    unsigned char *buffer;
} Config_003C8CE0;
extern int packet_write_ptr;
extern Config_003C8CE0 *sky_data_003CE608;
extern int sky_begin_packet_slot;
extern int vram_alloc_base;
extern int vram_alloc_ptr;
extern int texture_upload_count;

/* localdecomp:start func_003CE678 */
extern u32 *packet_write_ptr_003CE678;
extern u32 *sky_begin_packet_slot_003CE678;
extern u32 *D_001DA604_003CE678;
extern s32 vram_alloc_ptr_003CE678;
extern s32 vram_alloc_base_003CE678;
__asm__(".extern D_001DA600_003CE678, 16");
__asm__(".extern D_001DA050_003CE678, 16");
__asm__(".extern D_001DA604_003CE678, 16");
__asm__(".extern D_001D4BB0_003CE678, 16");
__asm__(".extern D_001D4BB4_003CE678, 16");
extern void texture_upload_queue_flush();
extern s32 packet_add_texflush_tex0();
/* Ends that pass: fills the slot reserved at `sky_begin_packet_slot` with a side segment from `texture_upload_queue_flush`
   and `packet_add_texflush_tex0`, links it into the DMA chain and restores `vram_alloc_ptr`. */
void do_gif_paging(void) {
    D_001DA604_003CE678 = packet_write_ptr_003CE678;
    packet_write_ptr_003CE678 += 4;
    sky_begin_packet_slot_003CE678[0] = 0x20000000;
    { u32 *reserved = sky_begin_packet_slot_003CE678; reserved[1] = (u32)packet_write_ptr_003CE678; sky_begin_packet_slot_003CE678[2] = 0; sky_begin_packet_slot_003CE678[3] = 0; texture_upload_queue_flush(reserved); }
    packet_add_texflush_tex0();
    packet_write_ptr_003CE678[0] = 0x20000000;
    packet_write_ptr_003CE678[1] = (u32)(sky_begin_packet_slot_003CE678 + 4);
    packet_write_ptr_003CE678[2] = 0;
    packet_write_ptr_003CE678[3] = 0;
    packet_write_ptr_003CE678 += 4;
    D_001DA604_003CE678[0] = 0x20000000;
    D_001DA604_003CE678[1] = (u32)packet_write_ptr_003CE678;
    D_001DA604_003CE678[2] = 0;
    D_001DA604_003CE678[3] = 0;
    vram_alloc_ptr_003CE678 = vram_alloc_base_003CE678;
}
/* localdecomp:end func_003CE678 */
