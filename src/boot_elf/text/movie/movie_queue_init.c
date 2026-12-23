#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/movie/movie_queue_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011A264(s32, s32, s32);
extern s32 func_0011A264();
extern s32 popup_queue_push();
extern s32 popup_queue_show_next();
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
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
extern void font_string_width();
extern void font_get_line_metrics(void);
extern void font_set_color_codes();
extern void font_set_color_codes();
extern void font_string_width();
extern void font_string_width();
extern void font_string_width();
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
extern void font_string_width();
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
extern void sceGsSetDefDrawEnv(s32, s32, s32, s32, s32, s32);
extern void display_register_update(void);
extern void gfx_build_frame_blit(s32, s32);
extern void copy_memory_aligned();
extern void flush_cache_syscall(s32);
extern unsigned long gfx_screen_fill_colour[];
extern void sce_gs_put_disp_env(s32);
extern s32 gfx_draw_buffers[];
extern u32 *packet_write_ptr;
extern s32 gfx_draw_buffers_00392698;
extern void sceGsPutDrawEnv(s32);
extern u32 *packet_write_ptr;
extern u8 gfx_clear_packet_ref[], gfx_clear_packet_copy_ref[];
extern u32 *packet_write_ptr;
extern s32 gfx_draw_buffers_003927B0;
typedef struct { unsigned long lo : 9; unsigned long hi : 55; } BF_38DC08;
typedef struct { u8 p0[0x160]; s16 h160; s16 h162; s16 h164; s16 h166; u8 p168[4]; u16 h16C; s16 h16E; } S_38DC08;
extern S_38DC08 screen_state_00392820[];
extern s32 packet_write_ptr_00392820;
extern long gfx_render_target_tex0;
extern void zero_qwords();
extern void sceGsSetDefDrawEnv(s32, s32, s32, s32, s32, s32);
extern u32 *packet_write_ptr;
extern u8 gfx_frame_texture_copy_packet[];
extern u32 *packet_write_ptr;
extern u8 gfx_display_copy_preamble[];
extern u8 gfx_display_copy_alt_preamble[];
extern u8 gfx_display_copy_packet[];
extern u8 gfx_display_copy_trailer[];
extern u32 *packet_write_ptr_00392C48;
extern void packet_set_gs_register(s32, unsigned long);

/* localdecomp:start func_00392DF8 */
extern s32 hud_gui;
/* Returns the address 0x7090 bytes into the resident data block (`hud_gui`), or 0 when the
   block is not loaded. */
s32 func_00392DF8(void) { s32 v = hud_gui; if (v != 0) return v + 0x7090; return 0; }
/* localdecomp:end func_00392DF8 */

/* localdecomp:start func_00392E18 */
/* Empties a movie queue: fills its ten entries with 0xCD, resets the head, tail and count,
   clears the busy flag and sets the mode to 1. */
void *popup_queue_reset(queue) u8 *queue; {  /* K&R: a later caller uses an unprototyped call */
    void *result;
    *(s32 *)(queue + 0x58) = 0; *(s32 *)(queue + 0x5C) = 0; *(s32 *)(queue + 0x60) = 0;
    result = ((void *(*)(void *, s32, s32))func_0011A264)(queue + 8, 0xCD, 0x50);
    queue[0x6C] = 0; *(s32 *)(queue + 0x68) = 1;
    return result;
}
/* localdecomp:end func_00392E18 */

typedef struct { s32 a, b; } E_38E;
typedef struct { u8 pad[8]; E_38E e[10]; s32 f58, f5C, f60, f64, f68; u8 f6C; } S_38E;
/* localdecomp:start func_00392E60 */
/* Takes the oldest entry off the queue, returning its id and kind through the pointers. Returns
   0 if the queue is empty, and clears the busy flag when the last entry is taken. */
s32 popup_queue_pop(S_38E *queue, s32 *id_out, s32 *kind_out) {
    s32 next;
    if (queue->f60 == 0) return 0;
    if (--queue->f60 == 0) queue->f6C = 0;
    *id_out = queue->e[queue->f5C].a;
    *kind_out = queue->e[queue->f5C].b;
    queue->e[queue->f5C].a = -1;
    queue->e[queue->f5C].b = -1;
    next = queue->f5C + 1;
    if (next == 10) next = 0;
    queue->f5C = next;
    return 1;
}
/* localdecomp:end func_00392E60 */

/* localdecomp:start func_00392F00 */
/* Adds an id to the queue, with kind 1 for ids of 100 and above. Returns 0 if the queue is full
   (ten entries) or busy, else 1. */
s32 popup_queue_push(S_38E *queue, s32 id) {
    s32 next, new_count;
    if (queue->f60 == 10 || queue->f6C != 0) return 0;
    queue->e[queue->f58].a = id;
    queue->e[queue->f58].b = id >= 100;
    next = queue->f58 + 1;
    new_count = queue->f60 + 1;
    if (next == 10) next = 0;
    queue->f60 = new_count;
    queue->f58 = next;
    return 1;
}
/* localdecomp:end func_00392F00 */

/* localdecomp:start func_00392F78 */
extern void *popup_queue_reset();
 
/* Resets the queue. */
void popup_queue_empty(s32 *queue) {
    popup_queue_reset();
}
/* localdecomp:end func_00392F78 */

extern s32 objectives_refresh_all();
typedef struct { u8 p0[8]; struct { s32 id; s32 x; } e[10]; s32 head; s32 tail; } S_E380;
extern u8 popup_seen_bits[];
/* localdecomp:start func_00392F98 */
/* the copy of func_00392BB8 */
extern s32 objectives_refresh_all();
typedef struct { u8 p0[8]; struct { s32 id; s32 x; } e[10]; s32 head; s32 tail; } S_E380_00392F98;
extern u8 popup_seen_bits[];
/* Sets the bit for every id still queued in the table at `popup_seen_bits` (probably marking those
   movies as seen), without removing them, then calls `objectives_refresh_all`. */
void popup_queue_mark_seen(s32 *queue_data) {
    S_E380_00392F98 *queue = (S_E380_00392F98 *)queue_data;
    s32 i = queue->tail;
    if (i != queue->head) {
        do {
            s32 id = queue->e[i].id;
            if (id >= 0) {
                u32 *flags = (u32 *)(popup_seen_bits + (((u32)id >> 2) << 2));
                *flags |= 1 << (id & 0x1F);
            }
            i = (i + 1 != 10) ? i + 1 : 0;
        } while (i != queue->head);
    }
    objectives_refresh_all();
}
/* localdecomp:end func_00392F98 */

/* localdecomp:start func_00393028 */
extern void popup_queue_mark_seen(s32 *);
extern void popup_queue_empty(s32 *);
/* Discards the queue: marks its remaining ids, clears its first word and resets it. */
void popup_queue_flush(s32 *queue) {
    popup_queue_mark_seen(queue);
    *queue = 0;
    popup_queue_empty(queue);
}
/* localdecomp:end func_00393028 */

typedef struct {
    u8 pad0[0x60];
    s32 active;
    u8 flag64;
    u8 pad65[3];
    s32 mode68;
    u8 flag6C;
} Object_0038E440;
extern s32 game_mode;
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
/* localdecomp:start func_00393058 */
/* Starts the next queued movie: pops one entry and requests its screen (screen 1 for kind 0,
   screen 2 for kind 1). Resets the queue if the request fails. Returns 1 if the request was
   accepted, 0 if it was not or the queue was empty. */
s32 popup_queue_show_next(Object_0038E440 *queue) {
    register s32 result;
    s32 values[2];
    s32 mode;

    if (queue->active == 0) {
        goto inactive;
    }
    queue->flag64 = 0;
    queue->flag6C = 1;
    values[0] = 0;
    result = 0;
    values[1] = 0;
    popup_queue_pop(queue, &values[0], &values[1]);

    mode = 1;
    if ((u32)(game_mode - 1) < 2) {
        mode = 2;
    }
    queue->mode68 = mode;

    if (values[1] == 0) {
        result = game_mode_push(1, mode, 0, values[0], 0);
    } else if (values[1] == 1) {
        result = game_mode_push(2, mode, values[0], 0, 0);
    }
    if (result < 0) {
        popup_queue_empty((s32 *)queue);
    }
    return result == 0;
inactive:
    return 0;
}
/* localdecomp:end func_00393058 */

/* localdecomp:start func_00393120 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern u8 D_001D5587_00393120;
__asm__(".extern D_001D5587_00393120, 16");
extern s32 objectives_refresh_all();

/* Adjusts a requested level number in place: level 13 becomes 23 while D_001D5587 is 0, and
   level 3 becomes 6 when bit 0 of the byte at D_00142762 is set. For any other level that bit is
   cleared (with a call to `objectives_refresh_all`) if the byte at D_001426F4 is nonzero. */
void level_remap(s32 *level_ptr) {
    s32 *level_out = level_ptr;
    register u8 *page_temp __asm__("$2") = (u8 *)0x140000;
    register u8 *page __asm__("$17");
    register u8 *late_base __asm__("$3");
    register s32 output __asm__("$2");
    u8 *base;
    u8 flags;
    s32 level;

    __asm__ volatile("" : "+r"(page_temp));
    base = page_temp + 0x26E0;
    page = page_temp;
    flags = base[0x82];

    if ((flags & 1) == 0) {
        level = *level_out;
    } else {
        if (base[0x14] != 0) {
            level = *level_out;
            if (level == 3) {
                goto evaluate;
            }
            base[0x82] = flags & 0xFE;
            objectives_refresh_all();
        }
        level = *level_out;
    }

evaluate:
    if (level == 0xD && D_001D5587_00393120 == 0) {
        output = 0x17;
    } else {
        if (level != 3) {
            return;
        }
        late_base = page + 0x26E0;
        __asm__ volatile("" : "+r"(late_base));
        if ((late_base[0x82] & 1) == 0) {
            return;
        }
        output = 6;
    }
    *level_out = output;
}
/* localdecomp:end func_00393120 */
