#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start gs_depth_buffer_page */
#include "cpu.h"
extern void *gs_parameters(void);

/* gs_depth_buffer_page: Compute the first depth buffer page after the color buffers. Round
 * width to 64 pixels and height to the page size selected by format. Return the page index. */
s16 gs_depth_buffer_page(s16 format, s16 width, s16 height)
{
    u64 *graphics;
    s32 columns;
    s32 rows;

    graphics = gs_parameters();
    columns = (width + 63) / 64;
    if (format & 2) {
        rows = (height + 63) / 64;
    } else {
        rows = (height + 31) / 32;
    }
    if ((*graphics & 0x0000FFFF0000FFFFULL) == 1) {
        return columns * rows;
    }
    return columns * rows * 2;
}
/* localdecomp:end gs_depth_buffer_page */

/* localdecomp:start sce_gs_set_def_draw_env */
#include "cpu.h"

typedef struct {
    u64 alphaTestEnabled : 1;
    u64 pad : 63;
} AlphaTest_12C638;
typedef struct {
    u64 frame1;
    u64 frame1addr;
    u64 zbuf1;
    u64 zbuf1addr;
    u64 xyoffset1;
    u64 xyoffset1addr;
    u64 scissor1;
    u64 scissor1addr;
    AlphaTest_12C638 prmodecont;
    u64 prmodecontaddr;
    AlphaTest_12C638 colclamp;
    u64 colclampaddr;
    AlphaTest_12C638 dthe;
    u64 dtheaddr;
    u64 test1;
    u64 test1addr;
} DrawEnvironment_12C638;
short gs_depth_buffer_page(short psm, short w, short h);

/* sce_gs_set_def_draw_env: Build draw for a width by height surface with color format,
 * depthTest and depthFormat. Return the eight register writes needed for this environment. */
int sce_gs_set_def_draw_env(DrawEnvironment_12C638 *draw, short format, short width, short height, short depthTest, short depthFormat)
{
    draw->frame1addr = 0x4C;
    draw->frame1 = ((u64)(((width + 63) >> 6) & 0x3F) << 16) | ((u64)(format & 0xF) << 24);
    draw->zbuf1addr = 0x4E;
    /* Disable depth writes as well when no depth test is requested. */
    if (depthTest == 0) {
        draw->zbuf1 = (u64)gs_depth_buffer_page(format, width, height) | ((u64)(depthFormat & 0xF) << 24) | ((u64)1 << 32);
    } else {
        draw->zbuf1 = (u64)gs_depth_buffer_page(format, width, height) | ((u64)(depthFormat & 0xF) << 24);
    }
    draw->xyoffset1addr = 0x18;
    draw->xyoffset1 = ((0x800L - (short)(width >> 1)) << 4) | ((0x800L - (short)(height >> 1)) << 36);
    draw->scissor1addr = 0x40;
    draw->scissor1 = ((u64)(width - 1) << 16) | ((u64)(height - 1) << 48);
    draw->prmodecontaddr = 0x1A;
    draw->prmodecont.alphaTestEnabled = 1;
    draw->colclampaddr = 0x46;
    draw->colclamp.alphaTestEnabled = 1;
    draw->dtheaddr = 0x45;
    if (format & 2) {
        draw->dthe.alphaTestEnabled = 1;
    } else {
        draw->dthe.alphaTestEnabled = 0;
    }
    draw->test1addr = 0x47;
    if (depthTest) {
        draw->test1 = ((u64)(depthTest & 3) << 17) | 0x10000;
    } else {
        draw->test1 = 0x30000;
    }
    CpuSync();
    return 8;
}
/* localdecomp:end sce_gs_set_def_draw_env */
TEXT_FILL(1);
