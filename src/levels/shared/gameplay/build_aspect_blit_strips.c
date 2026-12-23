#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

typedef int Q_00597230 __attribute__((mode(TI)));
typedef struct { unsigned long v : 9; unsigned long r : 55; } GsBufferPageFieldMp;
typedef struct {
    unsigned long dx : 12;
    unsigned long dy : 11;
    unsigned long magh : 4;
    unsigned long magv : 2;
    unsigned long p0 : 3;
    unsigned long dw : 12;
    unsigned long dh : 11;
    unsigned long p1 : 9;
} GsDisplayRegisterMp;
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
} GifTagBitsMp;
typedef struct {
    u8 p0[0x10];
    GsBufferPageFieldMp q10;
    GsDisplayRegisterMp q18;
    u8 p20[0x10];
    GifTagBitsMp t30;
    GsBufferPageFieldMp q40;
    unsigned long q48;
    unsigned long q50;
    u8 p58[0x68];
    GifTagBitsMp tC0;
    GsBufferPageFieldMp qD0;
    unsigned long qD8;
    unsigned long qE0;
    u8 pE8[0x68];
    s16 draw_width, draw_height, draw_psm, draw_page, display_width, display_height, display_psm, display_page;
    s16 h160, h162, h164, h166, display_x, display_y, z_psm, z_page;
    s32 w170;
} VideoEnvironmentMp;

extern VideoEnvironmentMp *draw_env_block_mp;
extern s32 video_mode_flag_mp;
extern unsigned long aspect_copy_packet_mp[];
extern u8 widescreen_flag_mp[];

/* localdecomp:start func_L39_00597058 */
/* Builds the packet of 16 vertical strips that copies the drawn frame to the display buffer, at
   full height or squeezed to 0x73/0xA0 of it. With use_argument zero the saved setting chooses,
   otherwise full_height. */
void func_L39_00597058(s32 use_argument, s32 full_height) {
    unsigned long *packet = aspect_copy_packet_mp;
    s32 index;
    s32 half_height;
    s32 i;
    packet[0] = (0xC22DUL << 46) | 1;
    packet[1] = 0xEEE;
    packet[2] = 0x30000;
    packet[3] = 0x47;
    packet[4] = (0x8000UL << 17) | 0x261;
    packet[5] = 0x14;
    packet[6] = ((long)draw_env_block_mp->draw_page << 5) | ((long)(((u16)draw_env_block_mp->draw_width >> 6) & 0x3F) << 14) | ((long)draw_env_block_mp->draw_psm << 20) | (0xEA80UL << 20);
    packet[7] = 6;
    packet[8] = (0x8800UL << 47) | 0x8010;
    packet[9] = 0x5353;
    if (use_argument == 0) {
        full_height = widescreen_flag_mp[0] != 0;
    }
    if (full_height) {
        half_height = draw_env_block_mp->display_height;
    } else {
        half_height = draw_env_block_mp->display_height * 0x73 / 0xA0;
    }
    index = 10;
    for (i = 0; i < 16; i++) {
        if (video_mode_flag_mp != 0) {
            s32 left = i * 0x280 + 0x6BF8;
            s32 right = (i + 1) * 0x280 + 0x6BF8;
            packet[index++] = i * draw_env_block_mp->draw_width;
            packet[index++] = left | ((long)(0x7FF8 - (half_height << 3)) << 16);
            packet[index++] = ((i + 1) * draw_env_block_mp->draw_width) | 0x1A000000;
            packet[index++] = right | ((long)((half_height << 3) + 0x7FF8) << 16);
        } else {
            s32 left = i * 0x200 + 0x6FF8;
            s32 right = (i + 1) * 0x200 + 0x6FF8;
            packet[index++] = i * draw_env_block_mp->draw_width;
            packet[index++] = left | ((long)(0x7FF8 - (half_height << 3)) << 16);
            packet[index++] = ((i + 1) * draw_env_block_mp->draw_width) | 0x1A000000;
            packet[index++] = right | ((long)((half_height << 3) + 0x7FF8) << 16);
        }
    }
}
/* localdecomp:end func_L39_00597058 */

/* localdecomp:start func_L39_00597230 */

extern VideoEnvironmentMp video_state_mp[];
extern VideoEnvironmentMp *draw_env_block_mp;
extern s32 mp_vram_layout[];
extern s32 video_mode_flag_mp;
extern u8 launch_flag_count_mp;
extern s32 display_x_mp;
extern s32 display_y_mp;
extern s32 display_magh_mp;
extern s32 display_magv_mp;
extern s32 display_dw_mp;
extern s32 display_dh_mp;
extern s32 saved_display_x_mp;
extern s32 saved_display_y_mp;
extern s32 saved_display_magh_mp;
extern s32 saved_display_magv_mp;
extern s32 saved_display_dw_mp;
extern s32 saved_display_dh_mp;
extern unsigned long display_copy_packet_mp[];
extern unsigned long copy_environment_packet_mp[];
extern unsigned long clear_packet_mp[];
extern unsigned long alternate_clear_packet_mp[];
extern unsigned long darken_packet_mp[];
extern unsigned long fade_packet_mp[];
extern unsigned long first_effect_copy_packet_mp[];
extern unsigned long second_effect_copy_packet_mp[];
extern unsigned long frame_copy_registers_mp[];
extern void sce_gs_set_def_disp_env(void *, s32, s16, s16, s16, s16);
extern void sce_gs_set_def_draw_env(s32, s32, s32, s32, s32, s32);
extern void display_register_update(void);
extern void func_L39_00597058(s32, s32);
extern void copy_memory_aligned(void *, void *, s32);
extern void mp_flush_cache(s32);
/* Sets up the display and draw environments for a w by h frame shown at display_width by
   display_height with offset (display_x, display_y), then builds the fixed GS packets that
   depend on those sizes: screen copies, clears, full-screen fills and buffer-to-texture copies.
   From the US draft of func_00391A58 (nonmatching/boot_elf/func_00391A58.c; rac3-uya-decomp
   func_00391998). */
void func_L39_00597230(s32 w, s32 h, s32 display_width, s32 display_height, s32 display_x, s32 display_y) {
    unsigned long *packet;
    s32 display_page = mp_vram_layout[0] >> 13;
    video_state_mp->draw_width = w;
    video_state_mp->draw_height = h;
    video_state_mp->display_psm = 1;
    video_state_mp->z_psm = 0x31;
    video_state_mp->display_page = display_page;
    video_state_mp->draw_page = mp_vram_layout[1] >> 13;
    video_state_mp->z_page = mp_vram_layout[2] >> 13;
    draw_env_block_mp = video_state_mp;
    video_state_mp->w170 = 0;
    video_state_mp->display_width = display_width;
    video_state_mp->display_height = display_height;
    video_state_mp->display_x = display_x;
    video_state_mp->display_y = display_y;
    video_state_mp->draw_psm = 0;
    video_state_mp->h164 = 0;
    sce_gs_set_def_disp_env(video_state_mp, 1, display_width, display_height, display_x, display_y);
    draw_env_block_mp->q10.v = video_state_mp->display_page;
    if (video_mode_flag_mp != 0) {
        *(unsigned long *)&draw_env_block_mp->q18 = 0x1BF4FF00834140UL;
    }
    if (launch_flag_count_mp == 0) {
        display_x_mp = *(unsigned long *)((u8 *)draw_env_block_mp + 0x18) & 0xFFF;
        display_y_mp = (*(unsigned long *)((u8 *)draw_env_block_mp + 0x18) >> 12) & 0x7FF;
    }
    display_magh_mp = (*(unsigned long *)((u8 *)draw_env_block_mp + 0x18) >> 23) & 0xF;
    display_magv_mp = (*(unsigned long *)((u8 *)draw_env_block_mp + 0x18) >> 27) & 0x3;
    display_dw_mp = (*(unsigned long *)((u8 *)draw_env_block_mp + 0x18) >> 32) & 0xFFF;
    display_dh_mp = (*(unsigned long *)((u8 *)draw_env_block_mp + 0x18) >> 44) & 0x7FF;
    saved_display_x_mp = display_x_mp;
    saved_display_y_mp = display_y_mp;
    saved_display_magh_mp = display_magh_mp;
    saved_display_magv_mp = display_magv_mp;
    saved_display_dw_mp = display_dw_mp;
    saved_display_dh_mp = display_dh_mp;
    if (launch_flag_count_mp != 0) {
        display_register_update();
    }
    sce_gs_set_def_draw_env((s32)&draw_env_block_mp->q40, video_state_mp->draw_psm, video_state_mp->draw_width, video_state_mp->draw_height, 3, video_state_mp->z_psm);
    draw_env_block_mp->q40.v = video_state_mp->draw_page;
    *(unsigned long *)((u8 *)draw_env_block_mp + 0x50) = video_state_mp->z_page | ((long)(video_state_mp->z_psm & 0xF) << 24);
    *(Q_00597230 *)((u8 *)draw_env_block_mp + 0x30) = 0;
    {
        VideoEnvironmentMp *p = draw_env_block_mp;
        p->t30.nloop = 8;
        p->t30.eop = 1;
        p->t30.nreg = 1;
        p->t30.regs0 = 0xE;
        sce_gs_set_def_draw_env((s32)&p->qD0, video_state_mp->display_psm, video_state_mp->display_width, video_state_mp->display_height, 0, 0);
    }
    {
        VideoEnvironmentMp *p = draw_env_block_mp;
        p->qD0.v = video_state_mp->display_page;
        *(unsigned long *)((u8 *)p + 0xE0) = 0x8000UL << 17;
    }
    *(Q_00597230 *)((u8 *)draw_env_block_mp + 0xC0) = 0;
    {
        VideoEnvironmentMp *p = draw_env_block_mp;
        p->tC0.nloop = 8;
        p->tC0.eop = 1;
        p->tC0.nreg = 1;
        p->tC0.regs0 = 0xE;
    }
    packet = display_copy_packet_mp;
    packet[0] = (((0x8156UL << 16) | 0x8000) << 31) | 1;
    packet[1] = 0xEEEE;
    packet[2] = 0x30000;
    packet[3] = 0x47;
    packet[4] = 5;
    packet[5] = 8;
    packet[6] = (0x8000UL << 17) | 0x261;
    packet[7] = 0x14;
    packet[8] = ((long)draw_env_block_mp->draw_page << 5) | ((long)(((u16)draw_env_block_mp->draw_width >> 6) & 0x3F) << 14) | ((long)draw_env_block_mp->draw_psm << 20) | (0xEA80UL << 20);
    packet[9] = 6;
    packet[10] = (0x8800UL << 47) | 0x8010;
    packet[11] = 0x5353;
    if (video_mode_flag_mp != 0) {
        s32 n = 12;
        s32 i;
        for (i = 0; i < 16; i++) {
            s32 xa = i * 0x280 + 0x7FF8;
            s32 xb = (i + 1) * 0x280 + 0x7FF8;
            packet[n++] = i * draw_env_block_mp->draw_width;
            packet[n++] = (xa - (draw_env_block_mp->display_width << 3)) | ((long)(0x7FF8 - (draw_env_block_mp->display_height << 3)) << 16);
            packet[n++] = ((i + 1) * draw_env_block_mp->draw_width) | ((long)draw_env_block_mp->draw_height << 20);
            packet[n++] = (xb - (draw_env_block_mp->display_width << 3)) | ((long)((draw_env_block_mp->display_height << 3) + 0x7FF8) << 16);
        }
    } else {
        s32 n = 12;
        s32 i;
        for (i = 0; i < 16; i++) {
            packet[n++] = i * draw_env_block_mp->draw_width;
            {
                s32 w = draw_env_block_mp->display_width;
                s32 t = i * w + 0x7FF8;
                packet[n++] = (t - (w << 3)) | ((long)(0x7FF8 - (draw_env_block_mp->display_height << 3)) << 16);
            }
            packet[n++] = ((i + 1) * draw_env_block_mp->draw_width) | ((long)draw_env_block_mp->draw_height << 20);
            {
                s32 w = draw_env_block_mp->display_width;
                s32 t = (i + 1) * w + 0x7FF8;
                packet[n++] = (t - (w << 3)) | ((long)((draw_env_block_mp->display_height << 3) + 0x7FF8) << 16);
            }
        }
    }
    packet[0x4C] = (0x8800UL << 47) | 0x8001;
    packet[0x4D] = 0x4410;
    packet[0x4E] = 0x181;
    packet[0x4F] = 0x8000UL << 16;
    packet[0x50] = (0x7FF8 - (draw_env_block_mp->display_width << 3)) | ((long)(0x7FF8 - (draw_env_block_mp->display_height << 3)) << 16);
    packet[0x51] = (0x7FF8 - (draw_env_block_mp->display_width << 3)) | ((long)((draw_env_block_mp->display_height << 3) + 0x7FF8) << 16);
    func_L39_00597058(0, 0);
    packet = copy_environment_packet_mp;
    packet[0] = (((0x8116UL << 16) | 0x8000) << 31) | 1;
    packet[1] = 0xEEEE;
    packet[2] = 0x31001;
    packet[3] = 0x47;
    packet[4] = 5;
    packet[5] = 8;
    packet[6] = (0x8000UL << 17) | 0x261;
    packet[7] = 0x14;
    packet[8] = ((long)draw_env_block_mp->draw_page << 5) | ((long)(((u16)draw_env_block_mp->draw_width >> 6) & 0x3F) << 14) | ((long)draw_env_block_mp->draw_psm << 20) | (0xEA80UL << 20);
    packet[9] = 6;
    packet[10] = (0x8800UL << 47) | 0x8010;
    packet[11] = 0x5353;
    {
        s32 n = 12;
        s32 i;
        for (i = 0; i < 16; i++) {
            packet[n++] = i << 9;
            packet[n++] = (0x6FFC + i * 0x200) | ((long)(0x7FFC - (draw_env_block_mp->draw_height << 3)) << 16);
            packet[n++] = (0x200 + i * 0x200) | ((long)draw_env_block_mp->draw_height << 20);
            packet[n++] = (0x71FC + i * 0x200) | ((long)((draw_env_block_mp->draw_height << 3) + 0x7FFC) << 16);
        }
    }
    packet = clear_packet_mp;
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
            packet[n++] = (0x6FF8 + i * 0x200) | ((long)(0x7FF8 - (draw_env_block_mp->draw_height << 3)) << 16);
            packet[n++] = (0x6FF8 + (i + 1) * 0x200) | ((long)((draw_env_block_mp->draw_height << 3) + 0x7FF8) << 16);
        }
    }
    copy_memory_aligned(alternate_clear_packet_mp, clear_packet_mp, 0x150);
    packet = darken_packet_mp;
    {
        s32 n = 8;
        s32 i;
        for (i = 0; i < 16; i++) {
            packet[n++] = (0x6FF8 + i * 0x200) | ((long)(0x7FF8 - (draw_env_block_mp->draw_height << 3)) << 16);
            packet[n++] = (0x6FF8 + (i + 1) * 0x200) | ((long)((draw_env_block_mp->draw_height << 3) + 0x7FF8) << 16);
        }
    }
    packet = fade_packet_mp;
    {
        s32 n = 8;
        s32 i;
        for (i = 0; i < 16; i++) {
            if (video_mode_flag_mp != 0) {
                packet[n++] = (i * 0x280 + 0x6BF8) | ((long)(0x7FF8 - (draw_env_block_mp->display_height << 3)) << 16);
                packet[n++] = ((i + 1) * 0x280 + 0x6BF8) | ((long)((draw_env_block_mp->display_height << 3) + 0x7FF8) << 16);
            } else {
                packet[n++] = ((i << 9) + 0x6FF8) | ((long)(0x7FF8 - (draw_env_block_mp->display_height << 3)) << 16);
                packet[n++] = (((i + 1) << 9) + 0x6FF8) | ((long)((draw_env_block_mp->display_height << 3) + 0x7FF8) << 16);
            }
        }
    }
    packet = first_effect_copy_packet_mp;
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
            packet[n++] = u | ((long)draw_env_block_mp->draw_height << 20);
            v += 0x100;
            packet[n++] = v | 0x10000000;
        }
    }
    packet = second_effect_copy_packet_mp;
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
            packet[n++] = u | ((long)draw_env_block_mp->draw_height << 20);
            v += 0x40;
            packet[n++] = v | 0x4000000;
        }
    }
    {
        s32 x = mp_vram_layout[1];
        frame_copy_registers_mp[2] = ((long)x >> 13) | (((((0xFFFFUL << 16) | 0xFF00) << 20) | 0x8000) << 4);
        frame_copy_registers_mp[10] = (long)((x >> 8) | 0x24020000) | (0xC800UL << 19);
    }
    mp_flush_cache(0);
}
/* localdecomp:end func_L39_00597230 */
