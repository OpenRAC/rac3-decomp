#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start gs_check_rom_date */
extern s32 sce_open(void *, s32);
extern s32 sce_read(s32, void *, s32);
extern s32 sce_close(s32);
extern s32 func_00118F88(void *);
extern u8 mp_gs_version_path[];

/* gs_check_rom_date: Read the version string and test whether its trailing date is later than
 * 20010608. Return one if later, zero otherwise or -1 if open failed. */
s32 gs_check_rom_date(void) {
    s8 version[0x100];
    s8 *cursor;
    s32 descriptor;
    u32 index;
    s8 character;

    descriptor = sce_open(mp_gs_version_path, 1);
    if (descriptor < 0) {
        return -1;
    }
    index = 0;
    cursor = version;
    while (index < 0x100) {
        sce_read(descriptor, cursor, 1);
        character = *cursor;
        cursor++;
        if (character == 0) {
            break;
        }
        index++;
    }
    sce_close(descriptor);
    return 0x1315670 < func_00118F88(version + (index - 9));
}
/* localdecomp:end gs_check_rom_date */

/* get_gs_display_offsets: Look up horizontal and vertical offsets for both display circuits
 * in the selected video mode. */
ASM_FUNC("asm/mp_core/handwritten", func_00139628);

/* localdecomp:start sce_gs_set_def_disp_env */
extern int func_00128BF0();
typedef struct {
    s16 interlace;
    s16 outputMode;
    s16 frameMode;
    u16 version;
    int vsyncCallback;
    int handlerId;
} GraphicsState_12BEE8;
GraphicsState_12BEE8 *gs_parameters_00139638(void);

/* libgraph sceGsSetDefDispEnv (graph003.o), as rac1-decomp and rac2-decomp have it */
typedef struct {
    u64 pmode;
    u64 smode2;
    u64 dispfb;
    u64 display;
    u64 backgroundColor;
} DisplayEnvironment_12C138;
extern char mp_gs_display_mode_error[];

/* sce_gs_set_def_disp_env: Build the default display registers for a width by height
 * framebuffer in format. Apply x and y offsets and the timing corrections for the current
 * output mode. */
void sce_gs_set_def_disp_env(DisplayEnvironment_12C138 *display, s16 format, s16 width, s16 height, s16 x, s16 y) {
    extern s32 gs_check_rom_date(void);
    extern void func_00139628(s32, s32 *, s32 *, s32 *, s32 *);
    GraphicsState_12BEE8 *graphics;
    int firstX, firstY, secondX, secondY;
    int mode;
    short outputMode;
    unsigned short interlace;

    graphics = gs_parameters_00139638();
    if (graphics->outputMode != 2 && graphics->outputMode != 3 && gs_check_rom_date() != 0) {
        func_00139628(graphics->outputMode, &firstX, &firstY, &secondX, &secondY);
    } else {
        secondY = 0;
        secondX = 0;
        firstY = 0;
        firstX = 0;
    }
    interlace = graphics->interlace;
    display->pmode = 0x66;
    if (graphics->interlace != 0) {
        if (graphics->frameMode != 0) {
            display->smode2 = 3;
        } else {
            display->smode2 = 1;
        }
    } else {
        display->smode2 = 2;
    }
    /* Frame width is stored in units of 64 pixels. */
    display->dispfb = ((unsigned long)(format & 0xF) << 15) | ((unsigned long)(((width + 63) >> 6) & 0x3F) << 9);
    outputMode = graphics->outputMode;
    if (outputMode == 2) {
        if ((short)interlace == 1) {
            int magnification = (width + 2559) / width;
            unsigned long origin = (unsigned long)firstX + 636;
            display->display =
                ((((unsigned long)(magnification - 1) << 23) |
                  (((x * magnification + origin) & 0xFFF) | ((unsigned long)(graphics->frameMode ? (height << 1) - 1 : height - 1) << 44))) |
                 (((unsigned long)(y + firstY + 50) & 0xFFF) << 12)) |
                ((unsigned long)(magnification * width - 1) << 32);
        } else {
            int magnification = (width + 2559) / width;
            unsigned long origin = (unsigned long)firstX + 636;
            magnification = (width + 2559) / width;
            display->display = ((((unsigned long)((width + 2559) / width - 1) << 23) |
                              (((x * ((width + 2559) / width) + origin) & 0xFFF) | ((unsigned long)(height - 1) << 44))) |
                             (((unsigned long)(y + firstY + 25) & 0xFFF) << 12)) |
                            ((unsigned long)((width + 2559) / width * width - 1) << 32);
        }
    } else if (outputMode == 3) {
        if ((short)interlace == 1) {
            int magnification = (width + 2559) / width;
            unsigned long origin = (unsigned long)firstX + 656;
            display->display =
                ((((unsigned long)(magnification - 1) << 23) |
                  (((x * magnification + origin) & 0xFFF) | ((unsigned long)(graphics->frameMode ? (height << 1) - 1 : height - 1) << 44))) |
                 (((unsigned long)(y + firstY + 72) & 0xFFF) << 12)) |
                ((unsigned long)(magnification * width - 1) << 32);
        } else {
            int magnification = (width + 2559) / width;
            unsigned long origin = (unsigned long)firstX + 656;
            magnification = (width + 2559) / width;
            display->display = ((((unsigned long)((width + 2559) / width - 1) << 23) |
                              (((x * ((width + 2559) / width) + origin) & 0xFFF) | ((unsigned long)(height - 1) << 44))) |
                             (((unsigned long)(y + firstY + 36) & 0xFFF) << 12)) |
                            ((unsigned long)((width + 2559) / width * width - 1) << 32);
        }
    } else if (outputMode == 0x50) {
        unsigned long origin = (unsigned long)(x * 2) + 232;
        display->display =
            ((((unsigned long)(height - 1) << 44) | ((((720 - width) / 2 * 2 + (unsigned long)firstX + origin) & 0xFFF) | 0x800000)) |
             (((unsigned long)(y + firstY + 35) & 0xFFF) << 12)) |
            ((unsigned long)(width * 2 - 1) << 32);
    } else {
        func_00128BF0(mp_gs_display_mode_error);
    }
    display->backgroundColor = 0;
}
/* localdecomp:end sce_gs_set_def_disp_env */
TEXT_FILL(1);
