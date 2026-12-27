#include "common.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_build_video_environment(s32, s32, s32, s32, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_build_video_environment */
extern s32 mp_video_mode_flag;
typedef struct { unsigned long page : 9; unsigned long remainingBits : 55; } FrameBase;
typedef struct {
    u8 unk_00[0x10];
    FrameBase displayBuffer;
    DisplayWindow window;
    u8 p20[0x10];
    GifTagBitsMp drawTag;
    FrameBase drawFrame;
    unsigned long frameRegister;
    unsigned long depthBuffer;
    unsigned long unk_E0;
    u8 pad_E8[0x60];
    GifTagBitsMp copyTag;
    FrameBase copyFrame;
    unsigned long copyFrameRegister;
    unsigned long copyDepthBuffer;
    u8 pE8[0x68];
    s16 width, height, pixelFormat, framePage, storageWidth, storageHeight, displayFormat, displayPage;
    s16 reserved160, reserved162, reserved164, reserved166, offsetX, offsetY, depthFormat, depthPage;
    s32 status;
} VideoEnvironment;
extern VideoEnvironment mp_video_state_002836A8[];
extern VideoEnvironment *mp_video_environment_002836A8;
extern s32 mp_vram_layout_002836A8[];
extern u8 mp_launch_flag_count;
extern s32 mp_display_x_002836A8;
extern s32 mp_display_y_002836A8;
extern s32 mp_display_magh_002836A8;
extern s32 mp_display_magv_002836A8;
extern s32 mp_display_dw_002836A8;
extern s32 mp_display_dh_002836A8;
extern s32 mp_saved_display_x;
extern s32 mp_saved_display_y;
extern s32 mp_saved_display_magh;
extern s32 mp_saved_display_magv;
extern s32 mp_saved_display_dw;
extern s32 mp_saved_display_dh;
extern unsigned long mp_display_copy_packet_002836A8[];
extern unsigned long mp_copy_environment_packet_002836A8[];
extern unsigned long mp_clear_packet_002836A8[];
extern unsigned long mp_alternate_clear_packet_002836A8[];
extern unsigned long mp_darken_packet_002836A8[];
extern unsigned long mp_fade_packet_002836A8[];
extern unsigned long mp_first_effect_copy_packet_002836A8[];
extern unsigned long mp_second_effect_copy_packet_002836A8[];
extern unsigned long mp_frame_copy_registers[];
extern void sce_gs_set_def_disp_env(void *, s32, s16, s16, s16, s16);
extern int sce_gs_set_def_draw_env(s32, s32, s32, s32, s32, s32);
extern void mp_build_scaled_copy(s32, s32);
extern void func_00280180();
extern void func_001264E0(s32);
extern void mp_pack_display_window(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ unsigned long unk_E0;
} VideoModeEnvironment;


/*
 * Configure draw and display buffers for the requested image and storage sizes, horizontal offset
 * and vertical offset. Prepare reusable copy, clear and fade packets.
 */
void mp_build_video_environment(s32 width, s32 height, s32 storageWidth, s32 storageHeight, s32 offsetX, s32 offsetY) {
    unsigned long *packet;
    s32 displayPage = mp_vram_layout_002836A8[0] >> 13;
    mp_video_state_002836A8->width = width;
    mp_video_state_002836A8->height = height;
    mp_video_state_002836A8->displayFormat = 1;
    mp_video_state_002836A8->depthFormat = 0x31;
    mp_video_state_002836A8->displayPage = displayPage;
    mp_video_state_002836A8->framePage = mp_vram_layout_002836A8[1] >> 13;
    mp_video_state_002836A8->depthPage = mp_vram_layout_002836A8[2] >> 13;
    mp_video_environment_002836A8 = mp_video_state_002836A8;
    mp_video_state_002836A8->status = 0;
    mp_video_state_002836A8->storageWidth = storageWidth;
    mp_video_state_002836A8->storageHeight = storageHeight;
    mp_video_state_002836A8->offsetX = offsetX;
    mp_video_state_002836A8->offsetY = offsetY;
    mp_video_state_002836A8->pixelFormat = 0;
    mp_video_state_002836A8->reserved164 = 0;
    sce_gs_set_def_disp_env(mp_video_state_002836A8, 1, storageWidth, storageHeight, offsetX, offsetY);
    mp_video_environment_002836A8->displayBuffer.page = mp_video_state_002836A8->displayPage;
    if (mp_video_mode_flag != 0) {
        *(unsigned long *)&mp_video_environment_002836A8->window = 0x1BF4FF00834140UL;
    }
    if (mp_launch_flag_count == 0) {
        mp_display_x_002836A8 = *(unsigned long *)&((GfxDrawBuffersData *)mp_video_environment_002836A8)->unk_18 & 0xFFF;
        mp_display_y_002836A8 = (*(unsigned long *)&((GfxDrawBuffersData *)mp_video_environment_002836A8)->unk_18 >> 12) & 0x7FF;
    }
    mp_display_magh_002836A8 = (*(unsigned long *)&((GfxDrawBuffersData *)mp_video_environment_002836A8)->unk_18 >> 23) & 0xF;
    mp_display_magv_002836A8 = (*(unsigned long *)&((GfxDrawBuffersData *)mp_video_environment_002836A8)->unk_18 >> 27) & 0x3;
    mp_display_dw_002836A8 = (*(unsigned long *)&((GfxDrawBuffersData *)mp_video_environment_002836A8)->unk_18 >> 32) & 0xFFF;
    mp_display_dh_002836A8 = (*(unsigned long *)&((GfxDrawBuffersData *)mp_video_environment_002836A8)->unk_18 >> 44) & 0x7FF;
    mp_saved_display_x = mp_display_x_002836A8;
    mp_saved_display_y = mp_display_y_002836A8;
    mp_saved_display_magh = mp_display_magh_002836A8;
    mp_saved_display_magv = mp_display_magv_002836A8;
    mp_saved_display_dw = mp_display_dw_002836A8;
    mp_saved_display_dh = mp_display_dh_002836A8;
    if (mp_launch_flag_count != 0) {
        mp_pack_display_window();
    }
    sce_gs_set_def_draw_env((s32)&mp_video_environment_002836A8->drawFrame, mp_video_state_002836A8->pixelFormat, mp_video_state_002836A8->width, mp_video_state_002836A8->height, 3, mp_video_state_002836A8->depthFormat);
    mp_video_environment_002836A8->drawFrame.page = mp_video_state_002836A8->framePage;
    *(unsigned long *)&((GfxDrawBuffersData *)mp_video_environment_002836A8)->unk_50 = mp_video_state_002836A8->depthPage | ((long)(mp_video_state_002836A8->depthFormat & 0xF) << 24);
    *(vu0_q *)&((GfxDrawBuffersData *)mp_video_environment_002836A8)->unk_30 = 0;
    {
        VideoEnvironment *environment = mp_video_environment_002836A8;
        /* Each draw environment sends eight GS register writes. */
        environment->drawTag.nloop = 8;
        environment->drawTag.eop = 1;
        environment->drawTag.nreg = 1;
        environment->drawTag.regs0 = 0xE;
        sce_gs_set_def_draw_env((s32)&environment->copyFrame, mp_video_state_002836A8->displayFormat, mp_video_state_002836A8->storageWidth, mp_video_state_002836A8->storageHeight, 0, 0);
    }
    {
        VideoEnvironment *environment = mp_video_environment_002836A8;
        environment->copyFrame.page = mp_video_state_002836A8->displayPage;
        *(unsigned long *)&((VideoModeEnvironment *)environment)->unk_E0 = 0x8000UL << 17;
    }
    *(vu0_q *)&((GfxDrawBuffersData *)mp_video_environment_002836A8)->unk_C0 = 0;
    {
        VideoEnvironment *environment = mp_video_environment_002836A8;
        environment->copyTag.nloop = 8;
        environment->copyTag.eop = 1;
        environment->copyTag.nreg = 1;
        environment->copyTag.regs0 = 0xE;
    }
    packet = mp_display_copy_packet_002836A8;
    packet[0] = (((0x8156UL << 16) | 0x8000) << 31) | 1;
    packet[1] = 0xEEEE;
    packet[2] = 0x30000;
    packet[3] = 0x47;
    packet[4] = 5;
    packet[5] = 8;
    packet[6] = (0x8000UL << 17) | 0x261;
    packet[7] = 0x14;
    packet[8] = (mp_video_environment_002836A8->framePage << 5) | ((long)((mp_video_environment_002836A8->width >> 6) & 0x3F) << 14) | ((long)mp_video_environment_002836A8->pixelFormat << 20) | (0xEA80UL << 20);
    packet[9] = 6;
    packet[10] = (0x8800UL << 47) | 0x8010;
    packet[11] = 0x5353;
    if (mp_video_mode_flag != 0) {
        s32 word = 12;
        s32 strip;
        for (strip = 0; strip < 16; strip++) {
            s32 left = strip * 0x280 + 0x7FF8;
            s32 right = (strip + 1) * 0x280 + 0x7FF8;
            packet[word++] = strip * mp_video_environment_002836A8->width;
            packet[word++] = (left - (mp_video_environment_002836A8->storageWidth << 3)) | ((long)(0x7FF8 - (mp_video_environment_002836A8->storageHeight << 3)) << 16);
            packet[word++] = ((strip + 1) * mp_video_environment_002836A8->width) | ((long)mp_video_environment_002836A8->height << 20);
            packet[word++] = (right - (mp_video_environment_002836A8->storageWidth << 3)) | ((long)((mp_video_environment_002836A8->storageHeight << 3) + 0x7FF8) << 16);
        }
    } else {
        s32 word = 12;
        s32 strip;
        for (strip = 0; strip < 16; strip++) {
            packet[word++] = strip * mp_video_environment_002836A8->width;
            {
                s32 width = mp_video_environment_002836A8->storageWidth;
                s32 edge = strip * width + 0x7FF8;
                packet[word++] = (edge - (width << 3)) | ((long)(0x7FF8 - (mp_video_environment_002836A8->storageHeight << 3)) << 16);
            }
            packet[word++] = ((strip + 1) * mp_video_environment_002836A8->width) | ((long)mp_video_environment_002836A8->height << 20);
            {
                s32 width = mp_video_environment_002836A8->storageWidth;
                s32 edge = (strip + 1) * width + 0x7FF8;
                packet[word++] = (edge - (width << 3)) | ((long)((mp_video_environment_002836A8->storageHeight << 3) + 0x7FF8) << 16);
            }
        }
    }
    packet[0x4C] = (0x8800UL << 47) | 0x8001;
    packet[0x4D] = 0x4410;
    packet[0x4E] = 0x181;
    packet[0x4F] = 0x8000UL << 16;
    packet[0x50] = (0x7FF8 - (mp_video_environment_002836A8->storageWidth << 3)) | ((long)(0x7FF8 - (mp_video_environment_002836A8->storageHeight << 3)) << 16);
    packet[0x51] = (0x7FF8 - (mp_video_environment_002836A8->storageWidth << 3)) | ((long)((mp_video_environment_002836A8->storageHeight << 3) + 0x7FF8) << 16);
    /* Prepare the aspect-dependent copy after the normal full-screen pass. */
    mp_build_scaled_copy(0, 0);
    packet = mp_copy_environment_packet_002836A8;
    packet[0] = (((0x8116UL << 16) | 0x8000) << 31) | 1;
    packet[1] = 0xEEEE;
    packet[2] = 0x31001;
    packet[3] = 0x47;
    packet[4] = 5;
    packet[5] = 8;
    packet[6] = (0x8000UL << 17) | 0x261;
    packet[7] = 0x14;
    packet[8] = (mp_video_environment_002836A8->framePage << 5) | ((long)(((u16)mp_video_environment_002836A8->width >> 6) & 0x3F) << 14) | ((long)mp_video_environment_002836A8->pixelFormat << 20) | (0xEA80UL << 20);
    packet[9] = 6;
    packet[10] = (0x8800UL << 47) | 0x8010;
    packet[11] = 0x5353;
    {
        s32 word = 12;
        s32 strip;
        for (strip = 0; strip < 16; strip++) {
            packet[word++] = strip << 9;
            packet[word++] = (0x6FFC + strip * 0x200) | ((long)(0x7FFC - (mp_video_environment_002836A8->height << 3)) << 16);
            packet[word++] = (0x200 + strip * 0x200) | ((long)mp_video_environment_002836A8->height << 20);
            packet[word++] = (0x71FC + strip * 0x200) | ((long)((mp_video_environment_002836A8->height << 3) + 0x7FFC) << 16);
        }
    }
    packet = mp_clear_packet_002836A8;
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
        s32 word = 10;
        s32 strip;
        for (strip = 0; strip < 16; strip++) {
            packet[word++] = (0x6FF8 + strip * 0x200) | ((long)(0x7FF8 - (mp_video_environment_002836A8->height << 3)) << 16);
            packet[word++] = (0x71F8 + strip * 0x200) | ((long)((mp_video_environment_002836A8->height << 3) + 0x7FF8) << 16);
        }
    }
    func_00280180(mp_alternate_clear_packet_002836A8, mp_clear_packet_002836A8, 0x150);
    packet = mp_darken_packet_002836A8;
    {
        s32 word = 8;
        s32 strip;
        for (strip = 0; strip < 16; strip++) {
            packet[word++] = (0x6FF8 + strip * 0x200) | ((long)(0x7FF8 - (mp_video_environment_002836A8->height << 3)) << 16);
            packet[word++] = (0x71F8 + strip * 0x200) | ((long)((mp_video_environment_002836A8->height << 3) + 0x7FF8) << 16);
        }
    }
    packet = mp_fade_packet_002836A8;
    {
        s32 word = 8;
        s32 strip;
        for (strip = 0; strip < 16; strip++) {
            if (mp_video_mode_flag != 0) {
                packet[word++] = (strip * 0x280 + 0x6BF8) | ((long)(0x7FF8 - (mp_video_environment_002836A8->storageHeight << 3)) << 16);
                packet[word++] = ((strip + 1) * 0x280 + 0x6BF8) | ((long)((mp_video_environment_002836A8->storageHeight << 3) + 0x7FF8) << 16);
            } else {
                packet[word++] = ((strip << 9) + 0x6FF8) | ((long)(0x7FF8 - (mp_video_environment_002836A8->storageHeight << 3)) << 16);
                packet[word++] = (((strip + 1) << 9) + 0x6FF8) | ((long)((mp_video_environment_002836A8->storageHeight << 3) + 0x7FF8) << 16);
            }
        }
    }
    packet = mp_first_effect_copy_packet_002836A8;
    {
        s32 word = 0x18;
        s32 strip;
        u32 sourceU, destX;
        destX = 0;
        sourceU = 0;
        for (strip = 0; strip < 16; strip++) {
            packet[word++] = sourceU;
            packet[word++] = destX;
            sourceU += 0x200;
            packet[word++] = sourceU | ((long)mp_video_environment_002836A8->height << 20);
            destX += 0x100;
            packet[word++] = destX | 0x10000000;
        }
    }
    packet = mp_second_effect_copy_packet_002836A8;
    {
        s32 word = 0x18;
        s32 strip;
        u32 sourceU, destX;
        destX = 0;
        sourceU = 0;
        for (strip = 0; strip < 16; strip++) {
            packet[word++] = sourceU;
            packet[word++] = destX;
            sourceU += 0x200;
            packet[word++] = sourceU | ((long)mp_video_environment_002836A8->height << 20);
            destX += 0x40;
            packet[word++] = destX | 0x4000000;
        }
    }
    {
        s32 frameAddress = mp_vram_layout_002836A8[1];
        mp_frame_copy_registers[2] = ((long)frameAddress >> 13) | (((((0xFFFFUL << 16) | 0xFF00) << 20) | 0x8000) << 4);
        mp_frame_copy_registers[10] = (long)((frameAddress >> 8) | 0x24020000) | (0xC800UL << 19);
    }
    func_001264E0(0);
}
/* localdecomp:end mp_build_video_environment */
