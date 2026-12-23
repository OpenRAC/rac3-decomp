#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/render/gfx_put_draw_env.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gfx_put_draw_env(void);
extern void queue_clear_packet(s32);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_display_copy(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void render_target_begin(s32, s32, s32, s32);
extern void gfx_draw_center_mask_rect(s32, s32);
extern void gfx_queue_fs_aa_resolve(void);
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */
typedef struct { s16 x; s16 y; } FontPageSize;
typedef struct {
    u8 n0; u8 n1; u8 p2[0x2E];
    u8 k30[0x10];
    u8 k40[0x10];
    FontPageSize pt[0x10];
    s32 o90[0x10];
    s32 oD0[0x10];
} FontHeader;
extern FontHeader *font_headers_0038E2B0[2];
extern s32 frame_counter_total_0038E2B0;
extern s32 font_upload_stamp;
extern u8 *font_active_pages;
extern u8 *font_active_palettes;
extern s32 font_upload_dirty;
extern s32 font_current_index;
extern s32 font_palette_handles_0038E2B0[][16];
extern s32 font_page_handles_0038E2B0[][16];
extern s32 upload_palette(s32 a, s32 b);
extern s32 upload_texture(s32, s32, s32, s32);
extern u8 first_font_texture_header[];
extern u8 first_font_glyph_table[];
extern u8 second_font_texture_header[];
extern u8 second_font_glyph_table[];
extern void font_register(s32, void *, void *);
extern s32 frame_counter_total[];
extern s32 frame_counter_total[];
extern s32 font_upload_stamp;
extern s32 font_headers[];
extern s32 font_glyph_tables[];
extern s32 font_kerning_tables[];
extern s32 font_current_header;
extern s32 font_current_glyphs_0038E530;
extern s32 font_current_kerning;
extern u8 font_page_handles[];
extern u8 font_palette_handles[];
extern u8 *font_active_pages;
extern u8 *font_active_palettes;
extern s32 font_current_index;
extern s32 *font_current_glyphs[];
typedef struct { u32 w0; u32 w4; } E_3899B8;
extern E_3899B8 *font_current_glyphs_0038E5C8;
extern u8 font_colour_codes_enabled;
typedef struct { u32 w0; u32 w4; } E_389B98;
extern s32 font_current_kerning;
extern s32 *font_current_glyphs[];
extern s32 font_decode_char(u8 *p, s32 off, s32 *out);
typedef struct { u32 w0; u32 w4; } FontGlyph;
typedef struct { s16 ch; s8 adj; u8 end; } FontKerningPair;
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; u16 h12; s16 h14, h16; } TextListBox;
typedef struct { u32 w0, w1; } G_38BB50;
extern s32 game_mode;
extern u8 font_preserve_colours;
extern s32 font_text_colors[2];
extern s32 text_box_selected_color[];
extern s32 screen_width[];
extern s32 screen_height[];
extern void packet_set_scissor(s32, s32, s32, s32);
extern s32 font_decode_char(u8 *p, s32 off, s32 *out);
extern s32 font_string_width_00390768(u8 *, s32, f32);
extern void font_draw_string_00390768(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
extern s32 font_string_width();
extern s32 font_get_line_metrics(void);
extern void font_set_color_codes();
extern void font_set_color_codes();
extern s32 font_string_width();
extern s32 font_string_width();
extern s32 font_string_width();
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
extern s32 font_string_width();
extern s32 font_current_index;
extern void font_select(s32);
extern void font_draw_string_00391240(s32, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
extern s32 font_string_width_00391240(s32, s32, f32);
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
extern s32 font_current_index;
extern void font_select(s32);
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
extern s32 font_current_index;
extern void font_select(s32);
extern void text_box_draw_list();
extern f32 font_fit_scale(s32, s32, s32, f32);
extern void font_draw_string_00391620(s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, unsigned long, f32);
extern void font_textures_upload();
extern f32 font_fit_scale();
extern s32 display_is_50hz[];
extern s32 video_wide_buffer;
extern void reset_vif1_gif(void);
extern void sceGsResetGraph(s32, s32, s32, s32);
extern s32 gfx_display_dx[];
extern s32 gfx_display_dy[];
extern s32 gfx_display_magh[];
extern s32 gfx_display_magv[];
extern s32 gfx_display_dw[];
extern s32 gfx_display_dh[];
extern s32 gfx_draw_buffers[];
extern s32 gfx_display_dx_003917E8;
extern s32 gfx_display_dy_003917E8;
extern void display_register_update(void);
typedef struct {
    u8 p0[0x150];
    s16 h150, h152, h154, h156, h158, h15A;
} E_38CC68;
extern unsigned long gfx_frame_blit_packet[];
extern E_38CC68 *gfx_draw_buffers_00391880;
extern u8 option_widescreen[];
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
extern GfxDrawBuffers screen_state_00391A58[];
extern GfxDrawBuffers *gfx_draw_buffers_00391A58;
extern s32 gs_buffer_addresses[];
extern s32 video_wide_buffer;
extern u8 boot_recognised_argument_count;
extern s32 gfx_display_dx_00391A58;
extern s32 gfx_display_dy_00391A58;
extern s32 gfx_display_magh_00391A58;
extern s32 gfx_display_magv_00391A58;
extern s32 gfx_display_dw_00391A58;
extern s32 gfx_display_dh_00391A58;
extern s32 D_001D4D20_00391A58;
extern s32 D_001D4D24_00391A58;
extern s32 D_001D4D28_00391A58;
extern s32 D_001D4D2C_00391A58;
extern s32 D_001D4D30_00391A58;
extern s32 D_001D4D34_00391A58;
extern unsigned long gfx_display_copy_packet_00391A58[];
extern unsigned long gfx_frame_texture_copy_packet_00391A58[];
extern unsigned long gfx_clear_packet_ref_00391A58[];
extern unsigned long gfx_clear_packet_copy_ref_00391A58[];
extern unsigned long screen_cover_packet[];
extern unsigned long fade_frame_packet[];
extern unsigned long screen_copy_256_packet[];
extern unsigned long screen_copy_64_packet[];
extern unsigned long D_001420B0_00391A58[];
extern void sceGsDefDispEnv(void *, s32, s16, s16, s16, s16);
extern int sceGsSetDefDrawEnv(s32, s32, s32, s32, s32, s32);
extern void display_register_update(void);
extern void gfx_build_frame_blit(s32, s32);
extern void copy_memory_aligned();
extern void flush_cache_syscall(s32);
extern unsigned long gfx_screen_fill_colour[];
extern void sce_gs_put_disp_env(s32);
extern s32 gfx_draw_buffers[];

/* localdecomp:start func_00392698 */
extern u32 *packet_write_ptr;
extern s32 gfx_draw_buffers_00392698; 
extern s32 sceGsPutDrawEnv(s32);

/* Applies the first draw environment (+0x30): appends a reference to it to the DMA chain when a
   chain is being built, and otherwise sends it at once. */
void gfx_put_draw_env(void) {
    if (packet_write_ptr != 0) {
        packet_write_ptr[0] = 0x30000009;
        packet_write_ptr[1] = (gfx_draw_buffers_00392698 + 0x30) & 0xFFFFFFF;
        packet_write_ptr[2] = 0;
        packet_write_ptr[3] = 0x50000009;
        packet_write_ptr += 4;
    } else {
        sceGsPutDrawEnv(gfx_draw_buffers_00392698 + 0x30);
    }
}
/* localdecomp:end func_00392698 */

/* localdecomp:start func_00392730 */
extern u32 *packet_write_ptr;
extern u8 gfx_clear_packet_ref[], gfx_clear_packet_copy_ref[];
/* When a DMA chain is being built, appends one of the two full-screen fill packets: `gfx_clear_packet_ref`
   if a is 0, `gfx_clear_packet_copy_ref` otherwise. */
void queue_clear_packet(s32 alternate) {
    if (packet_write_ptr != 0) {
        packet_write_ptr[0] = 0x30000015;
        if (alternate == 0) packet_write_ptr[1] = (u32)gfx_clear_packet_ref;
        else packet_write_ptr[1] = (u32)gfx_clear_packet_copy_ref;
        packet_write_ptr[2] = 0;
        packet_write_ptr[3] = 0x50000015;
        packet_write_ptr += 4;
    }
}
/* localdecomp:end func_00392730 */

/* localdecomp:start func_003927B0 */
extern u32 *packet_write_ptr;
extern s32 gfx_draw_buffers_003927B0;
/* Appends a reference to the second draw environment (+0xC0) to the DMA chain. */
void gfx_queue_second_draw_env(void) {
    packet_write_ptr[0] = 0x30000009;
    packet_write_ptr[1] = (gfx_draw_buffers_003927B0 + 0xC0) & 0xFFFFFFF;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000009;
    packet_write_ptr += 4;
}
/* localdecomp:end func_003927B0 */

/* localdecomp:start func_00392820 */
/* `render_target_begin`: MATCH (try_func.py and try_in_context.py). Flags: S mode + @ps2as, a single-function override
 * (the file's range is N): text_parts line 0x0038DC08 "... @ps2as" plus a restore line at 0x0038DEB0 if needed
 * (0x0038DEB0 already has its own override). Aliases: `screen_state_00392820` = 0x1CFEC0, `packet_write_ptr_00392820` = 0x1DA0D0.
 * Fix over the 4-diff draft: the second packet's stores in plain order (t[0]..t[7]) and the tail's struct pointer as
 * its own variable with an empty register fence (__asm__("" : "+r"(s2)), the documented barrier form) after the
 * t[7] store. The fence insn takes an issue slot in sched1, so the 0x8000 constant is born one insn later and
 * local-alloc gives 0xE and 0x8000 the same $a2, as retail. Without the fence: 7.
 */
typedef struct { unsigned long lo : 9; unsigned long hi : 55; } BF_38DC08;
typedef struct { u8 p0[0x160]; s16 h160; s16 h162; s16 h164; s16 h166; u8 p168[4]; u16 h16C; s16 h16E; } S_38DC08;
extern S_38DC08 screen_state_00392820[];
extern s32 packet_write_ptr_00392820;
extern long gfx_render_target_tex0;
extern void zero_qwords();
extern int sceGsSetDefDrawEnv(s32, s32, s32, s32, s32, s32);
/* Redirects drawing into a texture at texture_address, of size (1 << log2_width) by (1 <<
   log2_height): records its TEX0 value in `gfx_render_target_tex0`, then queues a draw environment for it and
   a clear sprite. With own_zbuffer 0 the usual depth buffer is kept; otherwise a depth buffer is
   placed just below the texture. */
void render_target_begin(s32 log2_width, s32 log2_height, s32 texture_address, s32 own_zbuffer) {
    S_38DC08 *env = screen_state_00392820;
    s32 log2_buffer_width;
    long tex0;
    u8 *packet;
    long *q;
    long v;
    long w;

    log2_buffer_width = log2_width - 6;
    if (log2_buffer_width <= 0) log2_buffer_width = 1;
    env->h166 = texture_address >> 13;
    env->h160 = 1 << log2_width;
    env->h162 = 1 << log2_height;
    tex0 = (texture_address >> 8) | ((long)(1 << log2_buffer_width) << 14) | ((long)log2_width << 26) | ((long)log2_height << 30) | (0x8000UL << 19);
    gfx_render_target_tex0 = tex0;
    zero_qwords(packet_write_ptr_00392820, 0xF0);
    *(u32 *)(packet_write_ptr_00392820 + 0) = 0x1000000E;
    *(u32 *)(packet_write_ptr_00392820 + 4) = 0;
    *(u32 *)(packet_write_ptr_00392820 + 8) = 0;
    *(u32 *)(packet_write_ptr_00392820 + 0xC) = 0x5000000E;
    w = 0x4410;
    v = 0x106;
    {
        long *t = (long *)(packet_write_ptr_00392820 + 0x10);
        packet_write_ptr_00392820 = (s32)t;
        t[0] = 0x1000000000000008UL;
        t[1] = 0xE;
    }
    packet = (u8 *)packet_write_ptr_00392820;
    q = (long *)(packet + 0x10);
    packet_write_ptr_00392820 = (s32)q;
    sceGsSetDefDrawEnv((s32)q, env->h164, env->h160, env->h162, 3, 0);
    ((BF_38DC08 *)(packet + 0x10))->lo = env->h166;
    if (own_zbuffer == 0) {
        q[2] = env->h16E | ((long)(env->h16C & 0xF) << 24);
    } else {
        s32 n = log2_width + log2_height;
        if (n > 16) n = 16;
        q[2] = ((texture_address - (4 << n)) >> 13) | ((long)(env->h16C & 0xF) << 24);
    }
    {
        long *t = (long *)(packet_write_ptr_00392820 + 0x80);
        S_38DC08 *s2 = screen_state_00392820;
        packet_write_ptr_00392820 = (s32)t;
        t[0] = 0x1000000000000001UL;
        t[1] = 0xE;
        t[2] = 0x30003;
        t[3] = 0x47;
        t[4] = 0x4400000000008001UL;
        t[5] = w;
        t[6] = v;
        t[7] = 0;
        __asm__("" : "+r"(s2));
        t[8] = (0x8000 - s2->h160 * 8) | ((long)(0x8000 - s2->h162 * 8) << 16);
        t[9] = (s2->h160 * 8 + 0x8000) | ((long)(s2->h162 * 8 + 0x7FF0) << 16);
    }
    packet_write_ptr_00392820 += 0x50;
}
/* localdecomp:end func_00392820 */

/* localdecomp:start func_00392AC8 */
extern u32 *packet_write_ptr;
extern u8 gfx_frame_texture_copy_packet[];
/* Appends the prebuilt packet at `gfx_frame_texture_copy_packet`, which copies the frame as a texture, to the DMA
   chain. */
void gfx_queue_fs_aa_resolve(void) {
    packet_write_ptr[0] = 0x30000026;
    packet_write_ptr[1] = (u32)gfx_frame_texture_copy_packet;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000026;
    packet_write_ptr += 4;
}
/* localdecomp:end func_00392AC8 */

/* localdecomp:start func_00392B28 */
extern u32 *packet_write_ptr;
extern u8 gfx_display_copy_preamble[];
extern u8 gfx_display_copy_alt_preamble[];
extern u8 gfx_display_copy_packet[];
extern u8 gfx_display_copy_trailer[];
/* Queues three prebuilt packets: one of two short setup packets (`gfx_display_copy_preamble` if a0 is nonzero,
   else `gfx_display_copy_alt_preamble`), then `gfx_display_copy_packet`, then `gfx_display_copy_trailer`. */
void gfx_queue_display_copy(s32 use_first) {
    packet_write_ptr[0] = 0x30000002;
    if (use_first != 0) {
        packet_write_ptr[1] = (u32)gfx_display_copy_preamble;
    } else {
        packet_write_ptr[1] = (u32)gfx_display_copy_alt_preamble;
    }
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000002;
    packet_write_ptr += 4;
    packet_write_ptr[0] = 0x30000029;
    packet_write_ptr[1] = (u32)gfx_display_copy_packet;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000029;
    packet_write_ptr += 4;
    packet_write_ptr[0] = 0x30000003;
    packet_write_ptr[1] = (u32)gfx_display_copy_trailer;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000003;
    packet_write_ptr += 4;
}
/* localdecomp:end func_00392B28 */

/* localdecomp:start func_00392C48 */
extern u32 *packet_write_ptr_00392C48;
extern void packet_set_gs_register(s32, unsigned long);
/* Draws a centered width by height rectangle as 32-pixel strips, with a blend mode that keeps
   the existing color, so it probably only marks depth or alpha. */
void gfx_draw_center_mask_rect(s32 width, s32 height) {
    s32 strip_count = width / 32;
    unsigned long *p, *q, *r;
    s32 i, a, b, lo, hi;
    packet_set_gs_register(0x42, (0x8000UL << 24) | 0x4A);
    packet_write_ptr_00392C48[0] = (strip_count + 5) | 0x10000000;
    packet_write_ptr_00392C48[1] = 0;
    packet_write_ptr_00392C48[2] = 0;
    packet_write_ptr_00392C48[3] = (strip_count + 5) | 0x50000000;
    p = (unsigned long *)packet_write_ptr_00392C48;
    r = p + 2;
    packet_write_ptr_00392C48 = (u32 *)r;
    p[2] = (0x8000UL << 45) | 1;
    r[1] = 0xE;
    r[2] = 0x32003;
    r[3] = 0x47;
    r[4] = (0x9000UL << 46) | 1;
    r[5] = 0x10;
    r[6] = 0x146;
    r[7] = (0x8000UL << 16) | 0x8080;
    r[8] = strip_count | 0x8000 | (0x9000UL << 46);
    r[9] = 0x44;
    i = 0;
    if (strip_count > i) {
        unsigned long t0, t1;
        a = height * 8;
        t0 = (unsigned long)(0x8000 - a) << 16;
        t1 = (unsigned long)(a + 0x7FF0) << 16;
        b = -(width * 8);
        lo = b + 0x8000;
        hi = b + 0x8200;
        q = p + 12;
        do {
            *q++ = lo | t0;
            *q++ = hi | t1;
            hi += 0x200;
            lo += 0x200;
            i++;
        } while (i < strip_count);
    }
    packet_write_ptr_00392C48 += strip_count * 4 + 0x14;
}
/* localdecomp:end func_00392C48 */
