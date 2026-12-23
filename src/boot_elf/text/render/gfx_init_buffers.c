#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/gfx_init_buffers.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void gfx_init_buffers(s32, s32, s32, s32, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 38E518.c's earlier functions */
extern s32 video_wide_buffer;

typedef int Q_38CE40 __attribute__((mode(TI)));
typedef struct { unsigned long v : 9; unsigned long r : 55; } GsFrameBaseBits;
typedef struct {
    unsigned long dx : 12;
    unsigned long dy : 11;
    unsigned long magh : 4;
    unsigned long magv : 2;
    unsigned long p0 : 3;
    unsigned long dw : 12;
    unsigned long dh : 11;
    unsigned long p1 : 9;
} GsDisplayBits;
typedef struct {
    unsigned long nloop : 15;
    unsigned long eop : 1;
    unsigned long p0 : 16;
    unsigned long id : 14;
    unsigned long pre : 1;
    unsigned long prim : 11;
    unsigned long flg : 2;
    unsigned long nreg : 4;
    unsigned long regs0 : 4;
    unsigned long regs : 60;
} GsGiftagBits;
typedef struct {
    u8 p0[0x10];
    GsFrameBaseBits q10;
    GsDisplayBits q18;
    u8 p20[0x10];
    GsGiftagBits t30;
    GsFrameBaseBits q40;
    unsigned long q48;
    unsigned long q50;
    u8 p58[0x68];
    GsGiftagBits tC0;
    GsFrameBaseBits qD0;
    unsigned long qD8;
    unsigned long qE0;
    u8 pE8[0x68];
    s16 h150, h152, h154, h156, h158, h15A, h15C, h15E;
    s16 h160, h162, h164, h166, h168, h16A, h16C, h16E;
    s32 w170;
} GfxDrawBuffers;
extern GfxDrawBuffers screen_state[];
extern GfxDrawBuffers *gfx_draw_buffers;
extern s32 gs_buffer_addresses[];
extern s32 video_wide_buffer;
extern u8 boot_recognised_argument_count;
extern s32 gfx_display_dx;
extern s32 gfx_display_dy;
extern s32 gfx_display_magh;
extern s32 gfx_display_magv;
extern s32 gfx_display_dw;
extern s32 gfx_display_dh;
extern s32 D_001D4D20_00391A58;
extern s32 D_001D4D24_00391A58;
extern s32 D_001D4D28_00391A58;
extern s32 D_001D4D2C_00391A58;
extern s32 D_001D4D30_00391A58;
extern s32 D_001D4D34_00391A58;
extern unsigned long gfx_display_copy_packet[];
extern unsigned long gfx_frame_texture_copy_packet[];
extern unsigned long gfx_clear_packet_ref[];
extern unsigned long gfx_clear_packet_copy_ref[];
extern unsigned long screen_cover_packet[];
extern unsigned long fade_frame_packet[];
extern unsigned long screen_copy_256_packet[];
extern unsigned long screen_copy_64_packet[];
extern unsigned long D_001420B0_00391A58[];
extern void sceGsDefDispEnv(void *, s32, s16, s16, s16, s16);
extern int sceGsSetDefDrawEnv(s32, s32, s32, s32, s32, s32);
extern void gfx_build_frame_blit(s32, s32);
extern void copy_memory_aligned();
extern void flush_cache_syscall(s32);
/* localdecomp:start func_00391A58 */
extern void display_register_update(void);
/* Sets up the frame, display and depth buffers for the given frame size and display rectangle,
   then builds the fixed GIF packets used for clearing, copying and fading the screen. */
void gfx_init_buffers(s32 frame_width, s32 frame_height, s32 display_width, s32 display_height, s32 display_x, s32 display_y) {
    unsigned long *packet;
    s32 first_page = gs_buffer_addresses[0] >> 13;
    screen_state->h150 = frame_width;
    screen_state->h152 = frame_height;
    screen_state->h15C = 1;
    screen_state->h16C = 0x31;
    screen_state->h15E = first_page;
    screen_state->h156 = gs_buffer_addresses[1] >> 13;
    screen_state->h16E = gs_buffer_addresses[2] >> 13;
    gfx_draw_buffers = screen_state;
    screen_state->w170 = 0;
    screen_state->h158 = display_width;
    screen_state->h15A = display_height;
    screen_state->h168 = display_x;
    screen_state->h16A = display_y;
    screen_state->h154 = 0;
    screen_state->h164 = 0;
    sceGsDefDispEnv(screen_state, 1, display_width, display_height, display_x, display_y);
    gfx_draw_buffers->q10.v = screen_state->h15E;
    if (video_wide_buffer != 0) {
        *(unsigned long *)&gfx_draw_buffers->q18 = 0x1BF4FF00834140UL;
    }
    if (boot_recognised_argument_count == 0) {
        gfx_display_dx = *(unsigned long *)((u8 *)gfx_draw_buffers + 0x18) & 0xFFF;
        gfx_display_dy = (*(unsigned long *)((u8 *)gfx_draw_buffers + 0x18) >> 12) & 0x7FF;
    }
    gfx_display_magh = (*(unsigned long *)((u8 *)gfx_draw_buffers + 0x18) >> 23) & 0xF;
    gfx_display_magv = (*(unsigned long *)((u8 *)gfx_draw_buffers + 0x18) >> 27) & 0x3;
    gfx_display_dw = (*(unsigned long *)((u8 *)gfx_draw_buffers + 0x18) >> 32) & 0xFFF;
    gfx_display_dh = (*(unsigned long *)((u8 *)gfx_draw_buffers + 0x18) >> 44) & 0x7FF;
    D_001D4D20_00391A58 = gfx_display_dx;
    D_001D4D24_00391A58 = gfx_display_dy;
    D_001D4D28_00391A58 = gfx_display_magh;
    D_001D4D2C_00391A58 = gfx_display_magv;
    D_001D4D30_00391A58 = gfx_display_dw;
    D_001D4D34_00391A58 = gfx_display_dh;
    if (boot_recognised_argument_count != 0) {
        display_register_update();
    }
    sceGsSetDefDrawEnv((s32)&gfx_draw_buffers->q40, screen_state->h154, screen_state->h150, screen_state->h152, 3, screen_state->h16C);
    gfx_draw_buffers->q40.v = screen_state->h156;
    *(unsigned long *)((u8 *)gfx_draw_buffers + 0x50) = screen_state->h16E | ((long)(screen_state->h16C & 0xF) << 24);
    *(Q_38CE40 *)((u8 *)gfx_draw_buffers + 0x30) = 0;
    {
        GfxDrawBuffers *p = gfx_draw_buffers;
        p->t30.nloop = 8;
        p->t30.eop = 1;
        p->t30.nreg = 1;
        p->t30.regs0 = 0xE;
        sceGsSetDefDrawEnv((s32)&p->qD0, screen_state->h15C, screen_state->h158, screen_state->h15A, 0, 0);
    }
    {
        GfxDrawBuffers *p = gfx_draw_buffers;
        p->qD0.v = screen_state->h15E;
        *(unsigned long *)((u8 *)p + 0xE0) = 0x8000UL << 17;
    }
    *(Q_38CE40 *)((u8 *)gfx_draw_buffers + 0xC0) = 0;
    {
        GfxDrawBuffers *p = gfx_draw_buffers;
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
    packet[8] = ((long)gfx_draw_buffers->h156 << 5) | ((long)(((u16)gfx_draw_buffers->h150 >> 6) & 0x3F) << 14) | ((long)gfx_draw_buffers->h154 << 20) | (0xEA80UL << 20);
    packet[9] = 6;
    packet[10] = (0x8800UL << 47) | 0x8010;
    packet[11] = 0x5353;
    if (video_wide_buffer != 0) {
        s32 n = 12;
        s32 i;
        for (i = 0; i < 16; i++) {
            s32 xa = i * 0x280 + 0x7FF8;
            s32 xb = (i + 1) * 0x280 + 0x7FF8;
            packet[n++] = i * gfx_draw_buffers->h150;
            packet[n++] = (xa - (gfx_draw_buffers->h158 << 3)) | ((long)(0x7FF8 - (gfx_draw_buffers->h15A << 3)) << 16);
            packet[n++] = ((i + 1) * gfx_draw_buffers->h150) | ((long)gfx_draw_buffers->h152 << 20);
            packet[n++] = (xb - (gfx_draw_buffers->h158 << 3)) | ((long)((gfx_draw_buffers->h15A << 3) + 0x7FF8) << 16);
        }
    } else {
        s32 n = 12;
        s32 i;
        for (i = 0; i < 16; i++) {
            packet[n++] = i * gfx_draw_buffers->h150;
            {
                s32 frame_width = gfx_draw_buffers->h158;
                s32 t = i * frame_width + 0x7FF8;
                packet[n++] = (t - (frame_width << 3)) | ((long)(0x7FF8 - (gfx_draw_buffers->h15A << 3)) << 16);
            }
            packet[n++] = ((i + 1) * gfx_draw_buffers->h150) | ((long)gfx_draw_buffers->h152 << 20);
            {
                s32 frame_width = gfx_draw_buffers->h158;
                s32 t = (i + 1) * frame_width + 0x7FF8;
                packet[n++] = (t - (frame_width << 3)) | ((long)((gfx_draw_buffers->h15A << 3) + 0x7FF8) << 16);
            }
        }
    }
    packet[0x4C] = (0x8800UL << 47) | 0x8001;
    packet[0x4D] = 0x4410;
    packet[0x4E] = 0x181;
    packet[0x4F] = 0x8000UL << 16;
    packet[0x50] = (0x7FF8 - (gfx_draw_buffers->h158 << 3)) | ((long)(0x7FF8 - (gfx_draw_buffers->h15A << 3)) << 16);
    packet[0x51] = (0x7FF8 - (gfx_draw_buffers->h158 << 3)) | ((long)((gfx_draw_buffers->h15A << 3) + 0x7FF8) << 16);
    gfx_build_frame_blit(0, 0);
    packet = gfx_frame_texture_copy_packet;
    packet[0] = (((0x8116UL << 16) | 0x8000) << 31) | 1;
    packet[1] = 0xEEEE;
    packet[2] = 0x31001;
    packet[3] = 0x47;
    packet[4] = 5;
    packet[5] = 8;
    packet[6] = (0x8000UL << 17) | 0x261;
    packet[7] = 0x14;
    packet[8] = ((long)gfx_draw_buffers->h156 << 5) | ((long)(((u16)gfx_draw_buffers->h150 >> 6) & 0x3F) << 14) | ((long)gfx_draw_buffers->h154 << 20) | (0xEA80UL << 20);
    packet[9] = 6;
    packet[10] = (0x8800UL << 47) | 0x8010;
    packet[11] = 0x5353;
    {
        s32 n = 12;
        s32 i;
        for (i = 0; i < 16; i++) {
            packet[n++] = i << 9;
            packet[n++] = (0x6FFC + i * 0x200) | ((long)(0x7FFC - (gfx_draw_buffers->h152 << 3)) << 16);
            packet[n++] = (0x200 + i * 0x200) | ((long)gfx_draw_buffers->h152 << 20);
            packet[n++] = (0x71FC + i * 0x200) | ((long)((gfx_draw_buffers->h152 << 3) + 0x7FFC) << 16);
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
            packet[n++] = (0x6FF8 + i * 0x200) | ((long)(0x7FF8 - (gfx_draw_buffers->h152 << 3)) << 16);
            packet[n++] = (0x71F8 + i * 0x200) | ((long)((gfx_draw_buffers->h152 << 3) + 0x7FF8) << 16);
        }
    }
    copy_memory_aligned(gfx_clear_packet_copy_ref, gfx_clear_packet_ref, 0x150);
    packet = screen_cover_packet;
    {
        s32 n = 8;
        s32 i;
        for (i = 0; i < 16; i++) {
            packet[n++] = (0x6FF8 + i * 0x200) | ((long)(0x7FF8 - (gfx_draw_buffers->h152 << 3)) << 16);
            packet[n++] = (0x71F8 + i * 0x200) | ((long)((gfx_draw_buffers->h152 << 3) + 0x7FF8) << 16);
        }
    }
    packet = fade_frame_packet;
    {
        s32 n = 8;
        s32 i;
        for (i = 0; i < 16; i++) {
            if (video_wide_buffer != 0) {
                packet[n++] = (i * 0x280 + 0x6BF8) | ((long)(0x7FF8 - (gfx_draw_buffers->h15A << 3)) << 16);
                packet[n++] = ((i + 1) * 0x280 + 0x6BF8) | ((long)((gfx_draw_buffers->h15A << 3) + 0x7FF8) << 16);
            } else {
                packet[n++] = ((i << 9) + 0x6FF8) | ((long)(0x7FF8 - (gfx_draw_buffers->h15A << 3)) << 16);
                packet[n++] = (((i + 1) << 9) + 0x6FF8) | ((long)((gfx_draw_buffers->h15A << 3) + 0x7FF8) << 16);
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
            packet[n++] = u | ((long)gfx_draw_buffers->h152 << 20);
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
            packet[n++] = u | ((long)gfx_draw_buffers->h152 << 20);
            v += 0x40;
            packet[n++] = v | 0x4000000;
        }
    }
    {
        s32 x = gs_buffer_addresses[1];
        D_001420B0_00391A58[2] = ((long)x >> 13) | (((((0xFFFFUL << 16) | 0xFF00) << 20) | 0x8000) << 4);
        D_001420B0_00391A58[10] = (long)((x >> 8) | 0x24020000) | (0xC800UL << 19);
    }
    flush_cache_syscall(0);
}
/* localdecomp:end func_00391A58 */
