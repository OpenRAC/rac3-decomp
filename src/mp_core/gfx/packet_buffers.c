#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_queue_gs_register(s32, unsigned long);
extern void mp_queue_texture_upload_tail();
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_set_scissor(s32, s32, s32, s32);
extern void mp_install_draw_dma_handlers(void);
extern void mp_remove_draw_dma_handlers(void);
extern void mp_queue_scene_draw_state(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_queue_gs_register */
#include "vu0.h"
extern u32 *mp_packet_cursor_00299158;
/* mp_queue_gs_register: Append one packed A+D write to the command stream. The first argument
   selects the GS register and the second supplies its 64-bit value. */
void mp_queue_gs_register(s32 reg, unsigned long value) {
    mp_packet_cursor_00299158[0] = 0x10000002;
    mp_packet_cursor_00299158[1] = 0;
    mp_packet_cursor_00299158[2] = 0;
    /* DIRECT transfers the GIF tag and its single register write. */
    mp_packet_cursor_00299158[3] = 0x50000002;
    mp_packet_cursor_00299158[4] = 0x8001;
    mp_packet_cursor_00299158[5] = 0x10000000;
    mp_packet_cursor_00299158[6] = 0xE;
    mp_packet_cursor_00299158[7] = 0;
    *(unsigned long *)(mp_packet_cursor_00299158 + 8) = value;
    mp_packet_cursor_00299158[10] = reg;
    mp_packet_cursor_00299158[11] = 0;
    mp_packet_cursor_00299158 += 12;
}
/* localdecomp:end mp_queue_gs_register */

LINKER_REMNANT("asm/mp_core/remnants", func_00299210);

/* localdecomp:start mp_set_scissor */
#include "vu0.h"
typedef struct { u8 pad[0x150]; s16 width; s16 height; } DisplayDimensions;
extern DisplayDimensions mp_video_state_00299218;
extern u32 *mp_packet_cursor_00299218;
/* mp_set_scissor: Clip the inclusive left, right, top and bottom bounds to the display and
   queue the GS scissor register write. */
void mp_set_scissor(s32 left, s32 right, s32 top, s32 bottom) {
    s32 lastColumn = mp_video_state_00299218.width - 1;
    s32 lastRow = mp_video_state_00299218.height - 1;
    if (left < 0) left = 0;
    if (top < 0) top = 0;
    if (lastColumn < right) right = lastColumn;
    if (lastRow < bottom) bottom = lastRow;
    mp_packet_cursor_00299218[0] = 0x10000002;
    mp_packet_cursor_00299218[1] = 0;
    mp_packet_cursor_00299218[2] = 0;
    mp_packet_cursor_00299218[3] = 0x50000002;
    mp_packet_cursor_00299218[4] = 0x8001;
    mp_packet_cursor_00299218[5] = 0x10000000;
    mp_packet_cursor_00299218[6] = 0xE;
    mp_packet_cursor_00299218[7] = 0;
    /* SCISSOR_1 stores each bound in a separate 16-bit field. */
    *(unsigned long *)(mp_packet_cursor_00299218 + 8) = (unsigned long)left | ((unsigned long)right << 16) | ((unsigned long)top << 32) | ((unsigned long)bottom << 48);
    mp_packet_cursor_00299218[10] = 0x40;
    mp_packet_cursor_00299218[11] = 0;
    mp_packet_cursor_00299218 += 12;
}
/* localdecomp:end mp_set_scissor */

/* localdecomp:start mp_queue_texture_upload_tail */
extern u32 *mp_packet_cursor_00299330;
extern u8 mp_texture_upload_tail[];
/* mp_queue_texture_upload_tail: Reference the shared three-quadword packet that follows texture
   and font palette uploads. */
void mp_queue_texture_upload_tail(void) {
    mp_packet_cursor_00299330[0] = 0x30000003;
    mp_packet_cursor_00299330[1] = (u32)mp_texture_upload_tail;
    mp_packet_cursor_00299330[2] = 0;
    mp_packet_cursor_00299330[3] = 0x50000003;
    mp_packet_cursor_00299330 += 4;
}
/* localdecomp:end mp_queue_texture_upload_tail */

LINKER_REMNANT("asm/mp_core/remnants", func_00299390);

/* localdecomp:start mp_queue_scene_draw_state */
#include "vu0.h"
extern u32 *mp_packet_cursor_00299398;
extern u8 mp_scene_draw_packet[];
/* mp_queue_scene_draw_state: Reference the four-quadword GS packet used before the scene and
   post-draw passes. */
void mp_queue_scene_draw_state(void) {
    mp_packet_cursor_00299398[0] = 0x30000004;
    mp_packet_cursor_00299398[1] = (u32)mp_scene_draw_packet;
    mp_packet_cursor_00299398[2] = 0;
    mp_packet_cursor_00299398[3] = 0x50000004;
    mp_packet_cursor_00299398 += 4;
}
/* localdecomp:end mp_queue_scene_draw_state */

LINKER_REMNANT("asm/mp_core/remnants", func_002993F8);

/* localdecomp:start mp_install_draw_dma_handlers */
extern s32 mp_draw_dma_handler_id;
extern s32 mp_dma_handler_15_id;
extern void func_00299510();
extern void func_00299610();
extern s32 func_00125F70();
extern void func_00126E38();
/* mp_install_draw_dma_handlers: Enable the channel 1 interrupt and register handlers for
   channels 1 and 15 once during front-end setup. */
void mp_install_draw_dma_handlers(void) {
    if (mp_draw_dma_handler_id == 0 && mp_dma_handler_15_id == 0) {
        volatile u32 *dmaStatus = (volatile u32 *)0x1000E010;
        /* Writing a one toggles the corresponding interrupt mask bit. */
        if ((*dmaStatus & 0x20000) == 0) {
            *(u32 *)0x1000E010 = 0x20000;
        }
        mp_draw_dma_handler_id = func_00125F70(1, func_00299510, 0);
        mp_dma_handler_15_id = func_00125F70(0xF, func_00299610, 0);
        func_00126E38(1);
    }
}
/* localdecomp:end mp_install_draw_dma_handlers */

/* localdecomp:start mp_remove_draw_dma_handlers */
#include "vu0.h"
extern s32 mp_draw_dma_handler_id;
extern s32 mp_dma_handler_15_id;
extern void func_00125F90(s32, s32);
extern void func_00126DD0(s32);
/* mp_remove_draw_dma_handlers: Mask the channel 1 interrupt, remove both DMA handlers and clear
   their IDs at the end of a transition. */
void mp_remove_draw_dma_handlers(void) {
    if (*(volatile u32 *)0x1000E010 & 0x20000) {
        *(volatile u32 *)0x1000E010 = 0x20000;
    }
    func_00125F90(1, mp_draw_dma_handler_id);
    func_00125F90(15, mp_dma_handler_15_id);
    func_00126DD0(1);
    mp_draw_dma_handler_id = 0;
    mp_dma_handler_15_id = 0;
}
/* localdecomp:end mp_remove_draw_dma_handlers */

/* Matches boot 003A9EF8 and frontbin 003A9B40 apart from GP-relative offsets. */
ASM_FUNC("asm/mp_core/handwritten", func_00299510);
ASM_FUNC("asm/mp_core/handwritten", func_00299610);
LINKER_REMNANT("asm/mp_core/remnants", func_00299640);
