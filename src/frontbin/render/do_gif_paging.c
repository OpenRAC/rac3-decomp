#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/do_gif_paging.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void do_gif_paging(void);


extern u32 *front_dma_cursor;
extern u32 *sky_dma_reserved_qword;
extern u32 *D_001DA604_003CE2C0;
extern s32 front_vram_next_free;
extern s32 front_vram_free_start;
extern void texture_upload_queue_flush();
extern void packet_add_texflush_tex0();
/* localdecomp:start func_003CE2C0 */
/* from frontbin's `dma_close_draw_section` */
__asm__(".extern D_001DA600_003CE2C0, 16");
__asm__(".extern D_001DA050_003CE2C0, 16");
__asm__(".extern D_001DA604_003CE2C0, 16");
__asm__(".extern D_001D4BB0_003CE2C0, 16");
__asm__(".extern D_001D4BB4_003CE2C0, 16");
/* Appends the texture paging packets after the sky's drawing and chains the DMA tags so that
   they are sent before it. */
void do_gif_paging(void) {
    u32 *dma_ptr = front_dma_cursor;
    D_001DA604_003CE2C0 = dma_ptr;
    dma_ptr += 4;
    front_dma_cursor = dma_ptr;
    sky_dma_reserved_qword[0] = 0x20000000;
    sky_dma_reserved_qword[1] = (u32)front_dma_cursor;
    sky_dma_reserved_qword[2] = 0;
    sky_dma_reserved_qword[3] = 0;
    texture_upload_queue_flush();
    packet_add_texflush_tex0();
    front_dma_cursor[0] = 0x20000000;
    front_dma_cursor[1] = (u32)(sky_dma_reserved_qword + 4);
    front_dma_cursor[2] = 0;
    front_dma_cursor[3] = 0;
    front_dma_cursor += 4;
    D_001DA604_003CE2C0[0] = 0x20000000;
    D_001DA604_003CE2C0[1] = (u32)front_dma_cursor;
    D_001DA604_003CE2C0[2] = 0;
    D_001DA604_003CE2C0[3] = 0;
    front_vram_next_free = front_vram_free_start;
}
/* localdecomp:end func_003CE2C0 */

LINKER_REMNANT("asm/remnants", func_003CE3D8);

/* localdecomp:start func_003CE3E0 */
typedef struct { u16 pad; u16 flags; } Q_3C8E70;
typedef struct { u8 pad[6]; s16 n; u8 pad2[0x18]; Q_3C8E70 *arr[1]; } SkyHeader;
extern SkyHeader *sky_data[];
extern void sky_draw_shell_gouraud(Q_3C8E70 *);
extern void sky_draw_shell_textured(Q_3C8E70 *);
/* Draws one sky shell if the index is in range, with the untextured (Gouraud) routine when flag
   bit 0 is set and the textured one otherwise. */
void sky_draw_shell(s32 shell_index) {
    SkyHeader *sky = sky_data[0];
    if (shell_index < sky->n) {
        Q_3C8E70 *shell = sky->arr[shell_index];
        if (shell->flags & 1) sky_draw_shell_gouraud(shell);
        else sky_draw_shell_textured(shell);
    }
}
/* localdecomp:end func_003CE3E0 */
