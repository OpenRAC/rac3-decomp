#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00284D30 */
typedef struct { s16 a; s16 b; } P_392108;
typedef struct {
    void *data;
    u16 address;
    u8 width;
    u8 height;
} Tex_00396E18;
typedef struct {
    void *clut;
    u16 zero;
    u16 clutAddress;
    void *image;
    u8 width;
    u8 height;
    u16 address;
} Upload_00396E18;
extern s32 D_002441BC;
extern s32 D_002402F0;
extern P_392108 *D_00244428_00284D30;
extern Tex_00396E18 *D_0024442C_00284D30;
extern Tex_00396E18 *D_00244430_00284D30;
extern s32 D_001FC454[];
extern Upload_00396E18 D_00246300[];
unsigned long func_00284D30(s32 index) {
    P_392108 *p = (P_392108 *)((index << 2) + (s32)D_00244428_00284D30);
    Tex_00396E18 *clut = &D_00244430_00284D30[p->a];
    Tex_00396E18 *image = &D_0024442C_00284D30[p->b];
    s32 added = 0;
    s32 width;
    s32 format;
    unsigned long result, palette;

    if (!clut->address || !image->address) {
        Upload_00396E18 *u = &D_00246300[D_002441BC];
        u->clut = clut->data;
        u->zero = 0;
        u->clutAddress = 0x3FF0;
        D_00246300[D_002441BC].image = clut->data;
        u->width = 5;
        u->height = 5;
        u->address = 0x3FF0;
    }
    if (!clut->address) {
        s32 top = D_002402F0;
        clut->address = top >> 8;
        D_002402F0 = top + 0x400;
        if (D_002441BC < 64) {
            Upload_00396E18 *u = &D_00246300[D_002441BC];
            u->clut = clut->data;
            u->zero = 0;
            u->clutAddress = clut->address;
            added = 1;
        }
    }
    if (!image->address) {
        s32 top = D_002402F0;
        u8 size;
        image->address = top >> 8;
        size = image->height < image->width ? image->width : image->height;
        D_002402F0 = top + (1 << (size * 2));
        if (D_002441BC < 64) {
            Upload_00396E18 *u = &D_00246300[D_002441BC];
            D_00246300[D_002441BC].image = image->data;
            u->width = image->width;
            u->height = image->height;
            u->address = image->address;
            added = 1;
        }
    }
    if (added) D_002441BC++;
    width = image->width - 6;
    if (width < 0) width = 0;
    width = 1 << width;
    format = image->address < (D_001FC454[0] >> 8) ? 27 : 19;
    result = image->address | ((unsigned long)width << 14) |
        ((unsigned long)format << 20) | ((unsigned long)image->width << 26) |
        ((unsigned long)image->height << 30);
    palette = ((unsigned long)clut->address << 37) | (0x8000UL << 19);
    return result | palette | ((unsigned long)-1 << 63);
}
/* localdecomp:end func_00284D30 */
