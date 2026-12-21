#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_init_video_buffers */
typedef struct { s32 displayBase, frameBase, depthBase, textureBase, textureStart, page1, page2, page3, page4; } VideoMemory;
typedef struct { u8 pad[0x150]; s16 display_width, display_height, psm, fbp0, storage_width, storage_height; } VideoSize;
typedef struct { s32 x0, x1, y0, y1; } ScissorRect;
typedef struct { u8 pad[0x240]; ScissorRect scissor; } ViewScissor;
typedef struct {
    unsigned long pad0[2];
    unsigned long frame1, pad18, frame2, pad28, zbuf1, pad38, zbuf2, pad48, xyoffset1, pad58, xyoffset2;
} DrawEnvironment;
typedef struct { u8 packet[0x60]; } ClearImage;

extern VideoMemory mp_vram_layout;
extern VideoSize mp_video_state;
extern s32 mp_player_settings[];
extern s32 mp_video_mode_flag; __asm__(".extern mp_video_mode_flag, 16");
extern ViewScissor mp_view_parameters;
extern DrawEnvironment mp_draw_environment_packet;
extern unsigned long mp_writable_depth_buffer[];
extern unsigned long mp_masked_depth_buffer[];
extern unsigned long mp_scissor_packet[];
extern u8 mp_blank_tile[];
extern s32 mp_texture_cursor; __asm__(".extern mp_texture_cursor, 16");
extern s32 mp_texture_allocation_base; __asm__(".extern mp_texture_allocation_base, 16");
typedef struct { s32 width, height, half_width, half_height, left, top, right, bottom; } DisplayExtent;
extern DisplayExtent mp_screen_width __attribute__((section(".sdata")));
extern void func_001264E0(s32);
extern s32 sce_gs_sync_path(s32, s32);
extern void sce_gs_set_def_load_image(ClearImage *, s16, s16, s16, s16, s16, s16, s16);
extern void sce_gs_exec_load_image(ClearImage *, u8 *);
extern void mp_build_video_environment(s32, s32, s32, s32, s32, s32);
extern void mp_apply_draw_environment(void);
extern void mp_queue_clear(s32);
extern void mp_apply_display_environment(void);
extern void func_00280130(void *, s32, s32);
extern void mp_init_screen_effects(void);

/* from rac2-decomp's func_0027B440 (SetPalMode) */
/* mp_init_video_buffers: Lay out frame, depth and texture storage for the video mode. Set both
   GS drawing contexts and upload blank tiles when clear is set. */
void mp_init_video_buffers(s32 clear) {
    ClearImage image;
    s32 tileCount;
    s32 tileIndex;
    unsigned long zbuf;
    unsigned long frame;

    func_001264E0(0);
    if (mp_player_settings[0] != 0) {
        mp_vram_layout.depthBase = 0x100000;
        mp_vram_layout.frameBase = 0x1E0000;
        mp_vram_layout.displayBase = 0;
        mp_vram_layout.textureBase = 0x2C0000;
        mp_build_video_environment(0x200, 0x1C0, 0x200, 0x200, 4, 0);
    } else if (mp_video_mode_flag != 0) {
        mp_vram_layout.depthBase = 0x118000;
        mp_vram_layout.frameBase = 0x1E8000;
        mp_vram_layout.displayBase = 0;
        mp_vram_layout.textureBase = 0x2C0000;
        mp_build_video_environment(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    } else {
        mp_vram_layout.depthBase = 0x118000;
        mp_vram_layout.frameBase = 0x1E8000;
        mp_vram_layout.displayBase = 0;
        mp_vram_layout.textureBase = 0x2C0000;
        mp_build_video_environment(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
    }
    mp_vram_layout.textureStart = mp_vram_layout.textureBase;
    mp_vram_layout.page1 = mp_vram_layout.textureBase + 0x1000;
    mp_vram_layout.page2 = mp_vram_layout.textureBase + 0x1400;
    mp_vram_layout.page3 = mp_vram_layout.textureBase + 0x1800;
    mp_vram_layout.page4 = mp_vram_layout.textureBase + 0x1C00;
    mp_screen_width.width = mp_video_state.display_width;
    mp_screen_width.height = mp_video_state.display_height;
    mp_screen_width.half_width = mp_screen_width.width >> 1;
    mp_screen_width.half_height = mp_screen_width.height >> 1;
    mp_screen_width.left = (0x800 - mp_screen_width.half_width) << 4;
    mp_screen_width.top = (0x800 - mp_screen_width.half_height) << 4;
    mp_screen_width.right = (mp_screen_width.half_width + 0x800) << 4;
    mp_screen_width.bottom = (mp_screen_width.half_height + 0x800) << 4;
    mp_view_parameters.scissor.x0 = 0;
    mp_view_parameters.scissor.x1 = mp_screen_width.width - 1;
    mp_view_parameters.scissor.y0 = 0;
    mp_view_parameters.scissor.y1 = mp_screen_width.height - 1;
    /* FRAME and ZBUF both take page numbers in 8 KiB units. */
    frame = (mp_vram_layout.frameBase >> 13) | ((unsigned long)(mp_screen_width.width >> 6) << 16);
    mp_draw_environment_packet.frame1 = frame;
    zbuf = (mp_vram_layout.depthBase >> 13) | 0x1000000;
    mp_draw_environment_packet.frame2 = frame;
    mp_draw_environment_packet.xyoffset1 = mp_screen_width.left | ((unsigned long)mp_screen_width.top << 32);
    mp_draw_environment_packet.zbuf1 = zbuf;
    mp_draw_environment_packet.zbuf2 = zbuf;
    mp_draw_environment_packet.xyoffset2 = mp_screen_width.left | ((unsigned long)mp_screen_width.top << 32);
    mp_scissor_packet[2] = mp_view_parameters.scissor.x0 | ((unsigned long)mp_view_parameters.scissor.x1 << 16) | ((unsigned long)mp_view_parameters.scissor.y0 << 32) | ((unsigned long)mp_view_parameters.scissor.y1 << 48);
    mp_masked_depth_buffer[0] = zbuf | ((unsigned long)0x8000 << 17);
    mp_writable_depth_buffer[0] = zbuf;
    mp_scissor_packet[4] = mp_view_parameters.scissor.x0 | ((unsigned long)mp_view_parameters.scissor.x1 << 16) | ((unsigned long)mp_view_parameters.scissor.y0 << 32) | ((unsigned long)mp_view_parameters.scissor.y1 << 48);
    if (clear) {
        mp_texture_cursor = mp_vram_layout.textureBase;
        mp_texture_allocation_base = mp_vram_layout.textureBase;
        func_001264E0(0);
        sce_gs_sync_path(0, 0);
        func_001264E0(0);
        mp_apply_draw_environment();
        mp_queue_clear(0);
        func_001264E0(0);
        sce_gs_sync_path(0, 0);
        mp_apply_display_environment();
        func_00280130(mp_blank_tile, 0, 0x1000);
        tileCount = (mp_video_state.storage_width * mp_video_state.storage_height) >> 10;
        for (tileIndex = 0; tileIndex < tileCount; tileIndex++) {
            sce_gs_set_def_load_image(&image, tileIndex << 4, 1, 0, 0, 0, 32, 32);
            func_001264E0(0);
            sce_gs_exec_load_image(&image, mp_blank_tile);
            sce_gs_sync_path(0, 0);
        }
    }
    mp_init_screen_effects();
}
/* localdecomp:end mp_init_video_buffers */
