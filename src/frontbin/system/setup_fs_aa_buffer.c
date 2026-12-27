#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/setup_fs_aa_buffer.h"
#include "vu0.h"
#include "structs/ui_types.h"
#include "structs/system_types.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gfx_init_buffers(s32, s32, s32, s32, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00391678 */

extern SetupFsAaBufferGfxDrawBuffers front_display_settings[];
extern SetupFsAaBufferGfxDrawBuffers *gfx_draw_buffers;
extern s32 front_vram_layout[];
extern s32 display_wide_buffer_enabled;
extern u8 boot_recognised_argument_count;
extern s32 gfx_display_x;
extern s32 gfx_display_y;
extern s32 gfx_display_magh;
extern s32 gfx_display_magv;
extern s32 gfx_display_dw;
extern s32 gfx_display_dh;
extern s32 gfx_display_initial_x;
extern s32 gfx_display_initial_y;
extern s32 gfx_display_initial_magh;
extern s32 gfx_display_initial_magv;
extern s32 gfx_display_initial_dw;
extern s32 gfx_display_initial_dh;
extern unsigned long gfx_display_copy_packet[];
extern unsigned long fs_aa_resolve_packet[];
extern unsigned long gfx_clear_packet_ref[];
extern unsigned long gfx_clear_packet_copy_ref[];
extern unsigned long screen_cover_packet[];
extern unsigned long fade_frame_packet[];
extern unsigned long screen_copy_256_packet[];
extern unsigned long screen_copy_64_packet[];
extern unsigned long D_001420B0[];
extern void sceGsDefDispEnv(void *, s32, s16, s16, s16, s16);
extern void sceGsSetDefDrawEnv(s32, s32, s32, s32, s32, s32);
extern void display_register_update(void);
extern void gfx_build_frame_blit(s32, s32);
extern void copy_memory_aligned(void *, void *, s32) __asm__("func_0038CC88");
extern void flush_cache_syscall(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ unsigned long unk_E0;
} SetupFsAaBufferData;


/* Sets up video output: fills the environment record at `front_display_settings` for a frame_width by
   frame_height frame shown as display_width by display_height at offset (display_x, display_y),
   then prebuilds the display and draw registers and the packets used to clear and copy the
   screen. */
void gfx_init_buffers(s32 frame_width, s32 frame_height, s32 display_width, s32 display_height, s32 display_x, s32 display_y) {
    unsigned long *packet;
    s32 front_page = front_vram_layout[0] >> 13;
    front_display_settings->frame_width = frame_width;
    front_display_settings->frame_height = frame_height;
    front_display_settings->psm2 = 1;
    front_display_settings->zpsm = 0x31;
    front_display_settings->h15E = front_page;
    front_display_settings->h156 = front_vram_layout[1] >> 13;
    front_display_settings->h16E = front_vram_layout[2] >> 13;
    gfx_draw_buffers = front_display_settings;
    front_display_settings->w170 = 0;
    front_display_settings->frame_width2 = display_width;
    front_display_settings->display_height = display_height;
    front_display_settings->display_x = display_x;
    front_display_settings->display_y = display_y;
    front_display_settings->psm = 0;
    front_display_settings->h164 = 0;
    sceGsDefDispEnv(front_display_settings, 1, display_width, display_height, display_x, display_y);
    gfx_draw_buffers->unk_10.v = front_display_settings->h15E;
    if (display_wide_buffer_enabled != 0) {
        *(unsigned long *)&gfx_draw_buffers->q18 = 0x1BF4FF00834140UL;
    }
    if (boot_recognised_argument_count == 0) {
        gfx_display_x = *(unsigned long *)&((GfxDrawBuffersData *)gfx_draw_buffers)->unk_18 & 0xFFF;
        gfx_display_y = (*(unsigned long *)&((GfxDrawBuffersData *)gfx_draw_buffers)->unk_18 >> 12) & 0x7FF;
    }
    gfx_display_magh = (*(unsigned long *)&((GfxDrawBuffersData *)gfx_draw_buffers)->unk_18 >> 23) & 0xF;
    gfx_display_magv = (*(unsigned long *)&((GfxDrawBuffersData *)gfx_draw_buffers)->unk_18 >> 27) & 0x3;
    gfx_display_dw = (*(unsigned long *)&((GfxDrawBuffersData *)gfx_draw_buffers)->unk_18 >> 32) & 0xFFF;
    gfx_display_dh = (*(unsigned long *)&((GfxDrawBuffersData *)gfx_draw_buffers)->unk_18 >> 44) & 0x7FF;
    gfx_display_initial_x = gfx_display_x;
    gfx_display_initial_y = gfx_display_y;
    gfx_display_initial_magh = gfx_display_magh;
    gfx_display_initial_magv = gfx_display_magv;
    gfx_display_initial_dw = gfx_display_dw;
    gfx_display_initial_dh = gfx_display_dh;
    if (boot_recognised_argument_count != 0) {
        display_register_update();
    }
    sceGsSetDefDrawEnv((s32)&gfx_draw_buffers->q40, front_display_settings->psm, front_display_settings->frame_width, front_display_settings->frame_height, 3, front_display_settings->zpsm);
    gfx_draw_buffers->q40.v = front_display_settings->h156;
    *(unsigned long *)&((GfxDrawBuffersData *)gfx_draw_buffers)->unk_50 = front_display_settings->h16E | ((long)(front_display_settings->zpsm & 0xF) << 24);
    *(vu0_q *)&((GfxDrawBuffersData *)gfx_draw_buffers)->unk_30 = 0;
    {
        SetupFsAaBufferGfxDrawBuffers *p = gfx_draw_buffers;
        p->t30.nloop = 8;
        p->t30.eop = 1;
        p->t30.nreg = 1;
        p->t30.regs0 = 0xE;
        sceGsSetDefDrawEnv((s32)&p->qD0, front_display_settings->psm2, front_display_settings->frame_width2, front_display_settings->display_height, 0, 0);
    }
    {
        SetupFsAaBufferGfxDrawBuffers *p = gfx_draw_buffers;
        p->qD0.v = front_display_settings->h15E;
        *(unsigned long *)&((SetupFsAaBufferData *)p)->unk_E0 = 0x8000UL << 17;
    }
    *(vu0_q *)&((GfxDrawBuffersData *)gfx_draw_buffers)->unk_C0 = 0;
    {
        SetupFsAaBufferGfxDrawBuffers *p = gfx_draw_buffers;
        p->tC0.nloop = 8;
        p->tC0.eop = 1;
        p->tC0.nreg = 1;
        p->tC0.regs0 = 0xE;
    }
    packet = gfx_display_copy_packet;
    packet[0] = (((0x8156UL << 16) | 0x8000) << 31) | 1;
    packet[1] = 0xEEEE;
    packet[2] = 0x30000;
    packet[3] = 0x47;
    packet[4] = 5;
    packet[5] = 8;
    packet[6] = (0x8000UL << 17) | 0x261;
    packet[7] = 0x14;
    packet[8] = (gfx_draw_buffers->h156 << 5) | ((long)((gfx_draw_buffers->frame_width >> 6) & 0x3F) << 14) | ((long)gfx_draw_buffers->psm << 20) | (0xEA80UL << 20);
    packet[9] = 6;
    packet[10] = (0x8800UL << 47) | 0x8010;
    packet[11] = 0x5353;
    if (display_wide_buffer_enabled != 0) {
        s32 n = 12;
        s32 i;
        for (i = 0; i < 16; i++) {
            s32 xa = i * 0x280 + 0x7FF8;
            s32 xb = (i + 1) * 0x280 + 0x7FF8;
            packet[n++] = i * gfx_draw_buffers->frame_width;
            packet[n++] = (xa - (gfx_draw_buffers->frame_width2 << 3)) | ((long)(0x7FF8 - (gfx_draw_buffers->display_height << 3)) << 16);
            packet[n++] = ((i + 1) * gfx_draw_buffers->frame_width) | ((long)gfx_draw_buffers->frame_height << 20);
            packet[n++] = (xb - (gfx_draw_buffers->frame_width2 << 3)) | ((long)((gfx_draw_buffers->display_height << 3) + 0x7FF8) << 16);
        }
    } else {
        s32 n = 12;
        s32 i;
        for (i = 0; i < 16; i++) {
            packet[n++] = i * gfx_draw_buffers->frame_width;
            {
                s32 frame_width = gfx_draw_buffers->frame_width2;
                s32 t = i * frame_width + 0x7FF8;
                packet[n++] = (t - (frame_width << 3)) | ((long)(0x7FF8 - (gfx_draw_buffers->display_height << 3)) << 16);
            }
            packet[n++] = ((i + 1) * gfx_draw_buffers->frame_width) | ((long)gfx_draw_buffers->frame_height << 20);
            {
                s32 frame_width = gfx_draw_buffers->frame_width2;
                s32 t = (i + 1) * frame_width + 0x7FF8;
                packet[n++] = (t - (frame_width << 3)) | ((long)((gfx_draw_buffers->display_height << 3) + 0x7FF8) << 16);
            }
        }
    }
    packet[0x4C] = (0x8800UL << 47) | 0x8001;
    packet[0x4D] = 0x4410;
    packet[0x4E] = 0x181;
    packet[0x4F] = 0x8000UL << 16;
    packet[0x50] = (0x7FF8 - (gfx_draw_buffers->frame_width2 << 3)) | ((long)(0x7FF8 - (gfx_draw_buffers->display_height << 3)) << 16);
    packet[0x51] = (0x7FF8 - (gfx_draw_buffers->frame_width2 << 3)) | ((long)((gfx_draw_buffers->display_height << 3) + 0x7FF8) << 16);
    gfx_build_frame_blit(0, 0);
    packet = fs_aa_resolve_packet;
    packet[0] = (((0x8116UL << 16) | 0x8000) << 31) | 1;
    packet[1] = 0xEEEE;
    packet[2] = 0x31001;
    packet[3] = 0x47;
    packet[4] = 5;
    packet[5] = 8;
    packet[6] = (0x8000UL << 17) | 0x261;
    packet[7] = 0x14;
    packet[8] = (gfx_draw_buffers->h156 << 5) | ((long)((gfx_draw_buffers->frame_width >> 6) & 0x3F) << 14) | ((long)gfx_draw_buffers->psm << 20) | (0xEA80UL << 20);
    packet[9] = 6;
    packet[10] = (0x8800UL << 47) | 0x8010;
    packet[11] = 0x5353;
    {
        s32 n = 12;
        s32 i;
        for (i = 0; i < 16; i++) {
            packet[n++] = i << 9;
            packet[n++] = (0x6FFC + i * 0x200) | ((long)(0x7FFC - (gfx_draw_buffers->frame_height << 3)) << 16);
            packet[n++] = (0x200 + i * 0x200) | ((long)gfx_draw_buffers->frame_height << 20);
            packet[n++] = (0x71FC + i * 0x200) | ((long)((gfx_draw_buffers->frame_height << 3) + 0x7FFC) << 16);
        }
    }
    packet = gfx_clear_packet_ref;
    packet[0] = (0x8000UL << 45) | 1;
    packet[1] = 0xE;
    packet[2] = 0x30000;
    packet[3] = 0x47;
    packet[4] = (0x9000UL << 46) | 0x8001;
    packet[5] = 0x10;
    packet[6] = 0x106;
    packet[7] = 0x8000UL << 16;
    packet[8] = (0x9000UL << 46) | 0x8010;
    packet[9] = 0x44;
    {
        s32 n = 10;
        s32 i;
        for (i = 0; i < 16; i++) {
            packet[n++] = (0x6FF8 + i * 0x200) | ((long)(0x7FF8 - (gfx_draw_buffers->frame_height << 3)) << 16);
            packet[n++] = (0x6FF8 + (i + 1) * 0x200) | ((long)((gfx_draw_buffers->frame_height << 3) + 0x7FF8) << 16);
        }
    }
    copy_memory_aligned(gfx_clear_packet_copy_ref, gfx_clear_packet_ref, 0x150);
    packet = screen_cover_packet;
    {
        s32 n = 8;
        s32 i;
        for (i = 0; i < 16; i++) {
            packet[n++] = (0x6FF8 + i * 0x200) | ((long)(0x7FF8 - (gfx_draw_buffers->frame_height << 3)) << 16);
            packet[n++] = (0x6FF8 + (i + 1) * 0x200) | ((long)((gfx_draw_buffers->frame_height << 3) + 0x7FF8) << 16);
        }
    }
    packet = fade_frame_packet;
    {
        s32 n = 8;
        s32 i;
        for (i = 0; i < 16; i++) {
            if (display_wide_buffer_enabled != 0) {
                packet[n++] = (i * 0x280 + 0x6BF8) | ((long)(0x7FF8 - (gfx_draw_buffers->display_height << 3)) << 16);
                packet[n++] = ((i + 1) * 0x280 + 0x6BF8) | ((long)((gfx_draw_buffers->display_height << 3) + 0x7FF8) << 16);
            } else {
                packet[n++] = ((i << 9) + 0x6FF8) | ((long)(0x7FF8 - (gfx_draw_buffers->display_height << 3)) << 16);
                packet[n++] = (((i + 1) << 9) + 0x6FF8) | ((long)((gfx_draw_buffers->display_height << 3) + 0x7FF8) << 16);
            }
        }
    }
    packet = screen_copy_256_packet;
    {
        s32 n = 0x18;
        s32 i;
        u32 u, v;
        v = 0;
        u = 0;
        for (i = 0; i < 16; i++) {
            packet[n++] = u;
            packet[n++] = v;
            u += 0x200;
            packet[n++] = u | ((long)gfx_draw_buffers->frame_height << 20);
            v += 0x100;
            packet[n++] = v | 0x10000000;
        }
    }
    packet = screen_copy_64_packet;
    {
        s32 n = 0x18;
        s32 i;
        u32 u, v;
        v = 0;
        u = 0;
        for (i = 0; i < 16; i++) {
            packet[n++] = u;
            packet[n++] = v;
            u += 0x200;
            packet[n++] = u | ((long)gfx_draw_buffers->frame_height << 20);
            v += 0x40;
            packet[n++] = v | 0x4000000;
        }
    }
    {
        s32 x = front_vram_layout[1];
        D_001420B0[2] = (x >> 13) | (((((0xFFFFUL << 16) | 0xFF00) << 20) | 0x8000) << 4);
        D_001420B0[10] = (long)((x >> 8) | 0x24020000) | (0xC800UL << 19);
    }
    flush_cache_syscall(0);
}
/* localdecomp:end func_00391678 */

