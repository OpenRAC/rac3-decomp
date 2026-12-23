#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/put_draw_buffer_large.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void gfx_put_draw_env(void);
extern void queue_clear_packet(s32);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_display_copy(s32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void render_target_begin(s32, s32, s32, s32);
extern void gfx_draw_center_mask_rect(s32, s32);
extern void gfx_queue_fs_aa_resolve(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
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


extern u32 *front_dma_cursor;
extern s32 gfx_draw_buffers_003922B8;
extern void sceGsPutDrawEnv(s32);
/* localdecomp:start func_003922B8 */
extern GfxDrawBuffers front_display_settings_00391A58[];
extern GfxDrawBuffers *gfx_draw_buffers_00391A58;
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
extern unsigned long gfx_display_copy_packet_00391A58[];
extern unsigned long fs_aa_resolve_packet_00391A58[];
extern unsigned long gfx_clear_packet_ref_00391A58[];
extern unsigned long gfx_clear_packet_copy_ref_00391A58[];
extern unsigned long screen_cover_packet[];
extern unsigned long fade_frame_packet[];
extern unsigned long screen_copy_256_packet[];
extern unsigned long screen_copy_64_packet[];
extern unsigned long D_001420B0_00391A58[];
extern void sceGsDefDispEnv(void *, s32, s16, s16, s16, s16);
extern void sceGsSetDefDrawEnv_003922B8(s32, s32, s32, s32, s32, s32);
extern void func_00391778(void);
extern void func_00391880(s32, s32);
extern void func_0038D068();
extern void flush_cache_syscall(s32);
extern unsigned long gfx_screen_fill_colour[];
extern void sce_gs_put_disp_env(s32);
extern s32 gfx_draw_buffers_003922B8b[];

extern u32 *front_dma_cursor_003922B8;
extern s32 gfx_draw_buffers_003922B8_003922B8; 
extern void sceGsPutDrawEnv_003922B8(s32);

/* Applies the first draw environment: appends a reference to it to the DMA chain, or sends it
   directly when there is no chain. */
void gfx_put_draw_env(void) {
    if (front_dma_cursor_003922B8 != 0) {
        front_dma_cursor_003922B8[0] = 0x30000009;
        front_dma_cursor_003922B8[1] = (gfx_draw_buffers_003922B8_003922B8 + 0x30) & 0xFFFFFFF;
        front_dma_cursor_003922B8[2] = 0;
        front_dma_cursor_003922B8[3] = 0x50000009;
        front_dma_cursor_003922B8 += 4;
    } else {
        sceGsPutDrawEnv_003922B8(gfx_draw_buffers_003922B8_003922B8 + 0x30);
    }
}
/* localdecomp:end func_003922B8 */

extern u32 *front_dma_cursor;
extern u8 gfx_clear_packet_ref_short[], gfx_clear_packet_copy_ref_short[];
/* localdecomp:start func_00392350 */
extern char gfx_clear_packet_ref[];
extern char gfx_clear_packet_copy_ref[];

/* Appends a reference to the prebuilt 21-quadword packet at `gfx_clear_packet_ref`, or with use_copy set its
   copy at `gfx_clear_packet_copy_ref`, to the DMA chain if there is one. */
void queue_clear_packet(int use_copy)
{
    int *chain = (int *)front_dma_cursor;
    if (chain == 0)
        return;
    chain[0] = 0x30000015;
    if (use_copy == 0)
        front_dma_cursor[1] = (int)gfx_clear_packet_ref;
    else
        front_dma_cursor[1] = (int)gfx_clear_packet_copy_ref;
    front_dma_cursor[2] = 0;
    front_dma_cursor[3] = 0x50000015;
    front_dma_cursor = front_dma_cursor + 4;
}
/* localdecomp:end func_00392350 */

extern u32 *front_dma_cursor;
extern s32 gfx_draw_buffers_003923D0;
/* localdecomp:start func_003923D0 */
extern u32 *front_dma_cursor_003923D0;
extern s32 gfx_draw_buffers_003923D0_003923D0;
/* Appends a reference to the second draw environment to the DMA chain. */
void gfx_queue_second_draw_env(void) {
    front_dma_cursor_003923D0[0] = 0x30000009;
    front_dma_cursor_003923D0[1] = (gfx_draw_buffers_003923D0_003923D0 + 0xC0) & 0xFFFFFFF;
    front_dma_cursor_003923D0[2] = 0;
    front_dma_cursor_003923D0[3] = 0x50000009;
    front_dma_cursor_003923D0 += 4;
}
/* localdecomp:end func_003923D0 */

typedef struct { unsigned long lo : 9; unsigned long hi : 55; } GfxEnvBaseBits;
typedef struct { u8 p0[0x160]; s16 h160; s16 h162; s16 h164; s16 h166; u8 p168[4]; u16 h16C; s16 h16E; } GfxDrawEnvView;
extern GfxDrawEnvView front_display_settings_00392440[];
extern s32 front_dma_cursor_00392440;
extern long offscreen_target_tex0;
extern void zero_qwords();
extern void sceGsSetDefDrawEnv(s32, s32, s32, s32, s32, s32);
/* localdecomp:start func_00392440 */
/* from level 39's func_L39_00597FF8 (the same code, already matched) */
typedef struct {
    unsigned long FBP : 9;
    unsigned long pad09 : 7;
    unsigned long FBW : 6;
    unsigned long pad22 : 2;
    unsigned long PSM : 6;
    unsigned long pad30 : 2;
    unsigned long FBMSK : 32;
} GsFrameRegisterBits;

__asm__(".extern D_001DA050_00392440_a, 16");
extern u32 *front_dma_cursor_00392440_a;
extern u32 *front_dma_cursor_00392440_b;
__asm__(".extern D_001DA050_00392440_b, 4");
extern void zero_qwords();

/* Redirects drawing to an off-screen buffer of 2^width_log2 by 2^height_log2 pixels at video
   memory address vram_addr and clears it, leaving its texture register value in `offscreen_target_tex0`. A
   zero own_depth keeps the main depth buffer; otherwise one just below the buffer is used. */
void render_target_begin(s32 width_log2, s32 height_log2, s32 vram_addr, s32 own_depth) {
    s32 buffer_width_log2;
    unsigned long *draw_env;
    unsigned long *packet;

    buffer_width_log2 = width_log2 - 6;
    if (buffer_width_log2 <= 0) {
        buffer_width_log2 = 1;
    }
    front_display_settings_00392440[0].h166 = vram_addr >> 13;
    front_display_settings_00392440[0].h160 = 1 << width_log2;
    front_display_settings_00392440[0].h162 = 1 << height_log2;
    offscreen_target_tex0 = (unsigned long)(vram_addr >> 8) | ((unsigned long)(1 << buffer_width_log2) << 14) | ((unsigned long)width_log2 << 26) | ((unsigned long)height_log2 << 30) | ((unsigned long)1 << 34);
    zero_qwords(front_dma_cursor_00392440_a, 0xF0);
    front_dma_cursor_00392440_a[0] = 0x1000000E;
    front_dma_cursor_00392440_a[1] = 0;
    front_dma_cursor_00392440_a[2] = 0;
    front_dma_cursor_00392440_a[3] = 0x5000000E;
    front_dma_cursor_00392440_a += 4;
    packet = (unsigned long *)front_dma_cursor_00392440_a;
    packet[0] = 0x1000000000000008L;
    packet[1] = 0xE;
    front_dma_cursor_00392440_b = front_dma_cursor_00392440_a + 4;
    draw_env = (unsigned long *)front_dma_cursor_00392440_b;
    sceGsSetDefDrawEnv((s32)draw_env, front_display_settings_00392440[0].h164, front_display_settings_00392440[0].h160, front_display_settings_00392440[0].h162, 3, 0);
    ((GsFrameRegisterBits *)draw_env)->FBP = front_display_settings_00392440[0].h166;
    if (own_depth == 0) {
        draw_env[2] = (unsigned long)front_display_settings_00392440[0].h16E | ((unsigned long)(front_display_settings_00392440[0].h16C & 0xF) << 24);
    } else {
        s32 t = width_log2 + height_log2;
        if (t > 16) {
            t = 16;
        }
        draw_env[2] = (unsigned long)((vram_addr - (4 << t)) >> 13) | ((unsigned long)(front_display_settings_00392440[0].h16C & 0xF) << 24);
    }
    front_dma_cursor_00392440_a += 0x20;
    packet = (unsigned long *)front_dma_cursor_00392440_a;
    packet[0] = 0x1000000000000001L;
    packet[1] = 0xE;
    packet[2] = 0x30003;
    packet[3] = 0x47;
    packet[4] = 0x4400000000008001L;
    packet[5] = 0x4410;
    packet[6] = 0x106;
    packet[7] = 0;
    packet[8] = (unsigned long)(0x8000 - front_display_settings_00392440[0].h160 * 8) | ((unsigned long)(0x8000 - front_display_settings_00392440[0].h162 * 8) << 16);
    packet[9] = (unsigned long)(front_display_settings_00392440[0].h160 * 8 + 0x8000) | ((unsigned long)(front_display_settings_00392440[0].h162 * 8 + 0x7FF0) << 16);
    front_dma_cursor_00392440_a += 0x14;
}
/* localdecomp:end func_00392440 */

extern u32 *front_dma_cursor;
extern u8 fs_aa_resolve_packet[];
/* localdecomp:start func_003926E8 */
/* Appends a reference to the prebuilt 38-quadword packet at `fs_aa_resolve_packet` to the DMA chain. */
void gfx_queue_fs_aa_resolve(void)
{
    *(int *)(*(char * *)&front_dma_cursor + 0) = 0x30000026;
    *(char **)(*(char * *)&front_dma_cursor + 4) = fs_aa_resolve_packet;
    *(int *)(*(char * *)&front_dma_cursor + 8) = 0;
    *(int *)(*(char * *)&front_dma_cursor + 12) = 0x50000026;
    front_dma_cursor = *(char * *)&front_dma_cursor + 16;
}
/* localdecomp:end func_003926E8 */

extern u32 *front_dma_cursor;
extern u8 display_copy_preamble_alt[];
extern u8 display_copy_preamble[];
extern u8 gfx_display_copy_packet[];
extern u8 gif_packet_test_alpha[];
/* localdecomp:start func_00392748 */
extern u32 *front_dma_cursor;
extern u8 display_copy_preamble_alt[], display_copy_preamble[], gfx_display_copy_packet[], gif_packet_test_alpha[];
/* from rac4-decomp's func_004597B8 */
/* Appends three prebuilt packets to the DMA chain: one of `display_copy_preamble_alt` or `display_copy_preamble` (chosen by
   alternate), then `gfx_display_copy_packet` and `gif_packet_test_alpha`. */
void gfx_queue_display_copy(s32 alternate)
{
    front_dma_cursor[0] = 0x30000002;
    if (alternate)
        front_dma_cursor[1] = (u32)display_copy_preamble_alt;
    else
        front_dma_cursor[1] = (u32)display_copy_preamble;
    front_dma_cursor[2] = 0;
    front_dma_cursor[3] = 0x50000002;
    front_dma_cursor += 4;
    front_dma_cursor[0] = 0x30000029;
    front_dma_cursor[1] = (u32)gfx_display_copy_packet;
    front_dma_cursor[2] = 0;
    front_dma_cursor[3] = 0x50000029;
    front_dma_cursor += 4;
    front_dma_cursor[0] = 0x30000003;
    front_dma_cursor[1] = (u32)gif_packet_test_alpha;
    front_dma_cursor[2] = 0;
    front_dma_cursor[3] = 0x50000003;
    front_dma_cursor += 4;
}
/* localdecomp:end func_00392748 */

extern u32 *front_dma_cursor_00392868;
extern void packet_set_gs_register(s32, unsigned long);
/* localdecomp:start func_00392868 */
/* Queues a blended rectangle of width by height pixels centered on the screen, drawn as 32-pixel
   wide strips. The blend keeps the existing color, so it probably only writes alpha or depth. */
void gfx_draw_center_mask_rect(int width, int height) {
    int *tag;
    long *packet;
    long *vertex;
    int strips;
    int i;
    int zero;
    int step;
    int x;
    int y;
    long top_bits;
    long bottom_bits;
    strips = width / 32;
    packet_set_gs_register(0x42, 0x800000004AL);
    *(int *)((char *)front_dma_cursor + 0) = (strips + 5) | 0x10000000;
    *(int *)((char *)front_dma_cursor + 4) = 0;
    *(int *)((char *)front_dma_cursor + 8) = 0;
    *(int *)((char *)front_dma_cursor + 12) = (strips + 5) | 0x50000000;
    tag = front_dma_cursor;
    packet = (long *)(tag + 4);
    front_dma_cursor = tag + 4;
    zero = 0;
    packet[zero] = 0x1000000000000001L;
    packet[1] = 0xE;
    packet[2] = 0x32003;
    packet[3] = 0x47;
    packet[4] = 0x2400000000000001L;
    packet[5] = 0x10;
    packet[6] = 0x146;
    packet[7] = 0x80008080L;
    packet[8] = (long)(strips | 0x8000) | 0x2400000000000000L;
    packet[9] = 0x44;
    i = zero;
    if (strips > zero) {
        top_bits = (long)(0x8000 - height * 8) << 16;
        x = 0x8000 + -(width * 8);
        vertex = (long *)((char *)tag + 0x60);
        y = 0x8200 + -(width * 8);
        bottom_bits = (long)(height * 8 + 0x7FF0) << 16;
        do {
            step = 0x200;
            *vertex++ = x | top_bits;
            *vertex++ = y | bottom_bits;
            y += step;
            x += step;
            i++;
        } while (i < strips);
    }
    front_dma_cursor = front_dma_cursor + (strips * 4 + 20);
}
/* localdecomp:end func_00392868 */
