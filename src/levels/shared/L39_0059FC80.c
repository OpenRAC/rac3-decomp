#include "common.h"

/* localdecomp:start func_L39_0059FC80 */
typedef struct { s32 type; s32 packed; s32 offset; s32 size; } UploadChunk_0059FC80;
typedef struct { u8 p0[0x20]; s32 w20; u8 p24[0x10]; s32 w34; } Cfg_0059FC80;
typedef struct { u8 d[0x60]; } UploadImage_0059FC80;

extern Cfg_0059FC80 D_001FC450;
extern s32 D_L39_002402F0;
extern s32 D_L39_002402F4;
extern s32 D_001D4BE0_sda;
extern s32 D_001D4BE4_sda;
extern s32 func_00139EA0(UploadImage_0059FC80 *, s16, s32, s32, s32, s32, s16, s16);
extern void func_001264E0(s32);
extern void func_0013A1C8(UploadImage_0059FC80 *, void *);
extern void func_001331A0(s32, s32);

/* Uploads textures from base to GS memory: first count entries (8-bit, 16-bit or 32-bit, chosen
   by the entry's pixel format) at consecutive blocks, then palettes more PSMT8H images from a
   second VRAM base. */
void func_L39_0059FC80(s32 base, s32 image_count, s32 indexed_count, UploadChunk_0059FC80 *entry) {
    UploadImage_0059FC80 load_image;
    s32 i, j, vram_addr;
    D_L39_002402F4 = D_001D4BE0_sda = D_001FC450.w20;
    for (i = 0; i < image_count; i++, entry++) {
        s32 pixels = base + entry->size;
        s32 packed = entry->packed;
        s32 t = D_L39_002402F0;
        s32 type = entry->type;
        s32 width = packed & 0xffff;
        s32 height = packed >> 16;
        if (type == 0x13) {
            s32 dbw = width >> 6;
            s32 size;
            if (dbw < 1) dbw = 1;
            func_00139EA0(&load_image, t >> 8, dbw, 0x13, 0, 0, width, height);
            size = width * height;
            if (size < 0x100) size = 0x100;
            D_001D4BE0_sda = D_L39_002402F0 + size;
        } else if (type == 2) {
            func_00139EA0(&load_image, t >> 8, 1, 2, 0, 0, 16, 16);
            D_L39_002402F0 += 0x200;
        } else if (type == 0) {
            func_00139EA0(&load_image, t >> 8, 1, 0, 0, 0, 16, 16);
            D_L39_002402F0 += 0x400;
        }
        func_001264E0(0);
        func_0013A1C8(&load_image, (void *)pixels);
        func_001331A0(0, 0);
    }
    D_001D4BE4_sda = D_L39_002402F0;
    vram_addr = D_001FC450.w34;
    for (j = 0; j < indexed_count; j++, entry++) {
        s32 packed = entry->packed;
        s32 pixels = base + entry->offset;
        s32 width = packed & 0xffff;
        s32 height = packed >> 16;
        s32 dbw = width >> 6;
        if (dbw < 1) dbw = 1;
        func_00139EA0(&load_image, vram_addr >> 8, dbw, 0x1b, 0, 0, width, height);
        vram_addr += width * height * 4;
        func_001264E0(0);
        func_0013A1C8(&load_image, (void *)pixels);
        func_001331A0(0, 0);
    }
}
/* localdecomp:end func_L39_0059FC80 */
