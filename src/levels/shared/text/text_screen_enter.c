#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001df950.h"
#include "names/variants/levels/shared/text/text_screen_enter.h"

typedef struct {
    s32 v[10];
} TextPage;

typedef struct HelpDeathWeight {
    u8 row;
    u8 col;
    s16 weight;
} HelpDeathWeight;

typedef struct {
    char pad00[0x22];
    s16 f22;
    char pad24[0x8];
    s32 f2C;
    char pad30[0x340];
    s32 f370;
    s32 f374;
} S_004001E8;

ASM_FUNC("asm/levels", func_L01_003FE908);

/* localdecomp:start func_L01_003FE938 */
extern s32 text_screen_state[];
extern s32 level_load_context[];
extern s32 frame_flip_count;
extern s32 dma_packet_buffer_size_veldin;
extern s32 D_L01_001D66A4;
extern s32 vram_alloc_base;
extern f32 screen_fade_level;
extern void packet_wait_flags(s32);
extern s32 sce_gs_sync_v(s32);
extern void packet_buffers_reset(void);
extern void sound_reset(void);

/* from rac2-decomp's func_00278EB0 */
void text_screen_enter(void) {
    s32 *screen;
    s32 x, y, old_packet_size;
    packet_wait_flags(1);
    sce_gs_sync_v(0);
    frame_flip_count++;
    y = level_load_context[4];
    x = level_load_context[3];
    old_packet_size = dma_packet_buffer_size_veldin;
    screen = text_screen_state;
    screen[5] = old_packet_size - 0x60000;
    dma_packet_buffer_size_veldin = 0x60000;
    screen[0] = x + 0x60000;
    screen[1] = y + 0x60000;
    screen[2] = screen[0] + 0xD0800;
    D_L01_001D66A4 = 0x2000;
    packet_buffers_reset();
    sound_reset();
    screen[6] = vram_alloc_base;
    screen_fade_level = 1.0f;
}
/* localdecomp:end func_L01_003FE938 */

/* localdecomp:start func_L01_003FEA00 */
extern s32 text_screen_state[];
extern s32 vram_alloc_base;
extern s32 D_001D4CEC_sda;
__asm__(".extern D_L01_001D4BB4, 4");
__asm__(".extern D_001D4CEC_sda, 4");
/* Leaves the text screen: restores the saved value of `vram_alloc_base` and fades to black; under a
   debug-like condition (`save_screen_flags` bit 0) it also resets the screen's state. */
void text_screen_leave(void) {
    extern void packet_wait_flags(s32);
    extern void packet_buffers_set_size(void);
    extern void packet_buffers_reset(void);
    extern void fade_to_black(s32);
    extern s32 screen_is_pending(s32);
    u8 *screen;
    packet_wait_flags(1);
    packet_buffers_set_size();
    packet_buffers_reset();
    screen=(u8 *)text_screen_state;
    vram_alloc_base=*(s32 *)(screen+0x18);
    fade_to_black(30);
    if(screen_is_pending(4) && (D_001D4CEC_sda&1)) *(s16 *)(screen+0x28)=0;
}
/* localdecomp:end func_L01_003FEA00 */

/* localdecomp:start func_L01_003FEA68 */
typedef struct {
    s32 buffers[7];     /* 0x00 */
    s16 buffer;         /* 0x1C */
    s16 frame;          /* 0x1E */
    s16 tries;          /* 0x20 */
    s16 row;            /* 0x22 */
    s16 subrow;         /* 0x24 */
    s16 ready;          /* 0x26 */
    s16 state;          /* 0x28 */
    s32 timer;          /* 0x2C */
    u8 pad30[0x370 - 0x30];
    s32 step;           /* 0x370 */
    s32 base;           /* 0x374 */
    f32 duration;       /* 0x378 */
    f32 rate;           /* 0x37C */
    s32 repeats;        /* 0x380 */
    f32 speed;          /* 0x384 */
    s32 limit;          /* 0x388 */
} TextScreen;

typedef struct { s32 offset, size; } DiscFileEntry;
typedef struct {
    u8 pad0[0x694];
    s32 base;                       /* 0x694 */
    u8 pad698[0xC50 - 0x698];
    DiscFileEntry intro[6];      /* 0xC50 */
    DiscFileEntry frames[13];    /* 0xC80 */
} DiscToc;

extern DiscToc disc_toc;
extern u8 movie_language[];
extern s16 disc_read_state[];
extern u32 D_00142BBC __attribute__((section(".data")));
extern s32 save_screen_flags;
extern u8 *hero_pad;
extern s32 screen_width;
extern u8 D_L01_001D60C4;
__asm__(".extern D_L01_001D60C4, 1");
extern TextPage text_screen_pages[];
extern u8 popup_queue[];

extern s32 game_mode_push(s32, s32, s32, s32, s32);
extern void text_screen_set_page(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u32);
extern s32 game_mode_stacked(void);
extern s32 disc_read_start(s32, s32, s32);
extern void text_screen_fix_table(void);
void timer_tick(void *);
extern f32 approach_float(f32 *, f32, f32);
extern void text_screen_timer_tick(void);
extern void text_screen_next(void);
extern s32 game_mode_pop(s32, s32);
extern s32 popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
extern s32 game_mode_in_cutscene(void);
extern void front_sound_update(void);

/* from rac2-decomp's func_00278FC0 */
void text_screen_update(void)
{
    s32 lang;
    s32 page_count;

    D_L01_001D60C4 = 0;
    if (save_screen_flags & 1) {
        D_L01_001D60C4 = 1;
        game_mode_push(4, 1, 1, 0, 0);
        return;
    }

    if (((TextScreen *)text_screen_state)->state >= 1 && ((TextScreen *)text_screen_state)->state <= 4 && (*(unsigned long *)(hero_pad + 0x1A0) & 0xF000000000UL)) {
        ((TextScreen *)text_screen_state)->state = 5;
    }
    switch (((TextScreen *)text_screen_state)->state) {
    case 0:
        if (disc_read_state[0])
            break;
        page_count = 0;
        /* each page: title, first and last line text ids, number, title y, first line y, style,
           lines on screen, line height, hold time, index */
        text_screen_set_page(0x1FDC, 0x1FDD, 0x2056, 1, 40, 80, 1, 10, 32, 0, page_count++);
        text_screen_set_page(0x20B9, 0x20BA, 0x20BB, 2, 40, 80, 0, 2, 130, 2, page_count++);
        text_screen_set_page(0x2090, 0x2091, 0x2096, 3, 40, 80, 0, 6, 56, 6, page_count++);
        text_screen_set_page(0x2097, 0x2098, 0x2099, 4, 40, 80, 0, 2, 80, 2, page_count++);
        text_screen_set_page(0x209A, 0x209B, 0x20A4, 5, 40, 80, 0, 10, 32, 10, page_count++);
        text_screen_set_page(0x2090, 0x20A5, 0x20B4, 6, 40, 80, 0, 2, 160, 6, page_count++);
        text_screen_set_page(0x20B5, 0x20B6, 0x20B8, 7, 40, 80, 0, 2, 160, 6, page_count++);
        text_screen_set_page(0x20C2, 0x20C3, 0x20D0, 8, 40, 80, 0, 2, 150, 5, page_count++);
        text_screen_set_page(0x20BC, 0x20BD, 0x20C1, 9, 40, 80, 0, 5, 56, 5, page_count++);
        text_screen_set_page(0, 0x208B, 0x208B, 10, 0, 160, 0, 1, 100, 1, page_count++);
        text_screen_set_page(0, 0x20E8, 0x20E8, 11, 0, 160, 0, 1, 100, 1, page_count++);
        text_screen_set_page(0, 0x208A, 0x208A, 12, 0, 160, 0, 1, 100, 1, page_count++);
        text_screen_set_page(0, 0x20D2, 0x20D2, 13, 0, 160, 0, 1, 100, 1, page_count++);
        text_screen_set_page(0, 0x20D4, 0x20D4, 14, 0, 80, 0, 1, 200, 6, page_count++);
        text_screen_set_page(0x20D5, 0x20D6, 0x20E5, 15, 40, 80, 0, 5, 56, 5, page_count++);
        text_screen_set_page(0x20D5, 0x20E6, 0x20E7, 16, 40, 80, 0, 2, 150, 9, page_count++);
        text_screen_set_page(0, 0x20E9, 0x20E9, 17, 0, 80, 0, 1, 200, 6, page_count++);
        text_screen_pages[32].v[0] = page_count;
        ((TextScreen *)text_screen_state)->frame = 0;
        ((TextScreen *)text_screen_state)->buffer = 0;
        ((TextScreen *)text_screen_state)->ready = 0;
        if (game_mode_stacked() == 3)
            ((TextScreen *)text_screen_state)->timer = 0;
        else
            ((TextScreen *)text_screen_state)->timer = 100;
        ((TextScreen *)text_screen_state)->row = -1;
        ((TextScreen *)text_screen_state)->subrow = -1;
        ((TextScreen *)text_screen_state)->step = 8;
        ((TextScreen *)text_screen_state)->base = 383;
        ((TextScreen *)text_screen_state)->duration = (f32)screen_width * 2.2f * 1.2f;
        ((TextScreen *)text_screen_state)->rate = 0.1305483f;
        ((TextScreen *)text_screen_state)->repeats = 5;
        ((TextScreen *)text_screen_state)->speed = 0.03f;
        ((TextScreen *)text_screen_state)->limit = 18;
        lang = movie_language[0];
        disc_read_start(((TextScreen *)text_screen_state)->buffers[2], disc_toc.intro[lang].offset + disc_toc.base,
                      disc_toc.intro[lang].size);
        ((TextScreen *)text_screen_state)->state = 1;
        break;
    case 1:
        if (disc_read_state[0])
            break;
        text_screen_fix_table();
        ((TextScreen *)text_screen_state)->state = 2;
        break;
    case 2:
        disc_read_start(((TextScreen *)text_screen_state)->buffers[((TextScreen *)text_screen_state)->buffer], disc_toc.frames[((TextScreen *)text_screen_state)->frame].offset + disc_toc.base,
                      disc_toc.frames[((TextScreen *)text_screen_state)->frame].size);
        ((TextScreen *)text_screen_state)->state = 3;
        break;
    case 3:
        if (disc_read_state[0])
            break;
        if (((s32 (*)(void *))timer_tick)(&((TextScreen *)text_screen_state)->timer)) {
            ((TextScreen *)text_screen_state)->ready = 1;
            ((TextScreen *)text_screen_state)->buffer ^= 1;
            ((TextScreen *)text_screen_state)->frame++;
            if (((TextScreen *)text_screen_state)->frame >= 13)
                ((TextScreen *)text_screen_state)->frame -= 13;
            disc_read_start(((TextScreen *)text_screen_state)->buffers[((TextScreen *)text_screen_state)->buffer], disc_toc.frames[((TextScreen *)text_screen_state)->frame].offset + disc_toc.base,
                          disc_toc.frames[((TextScreen *)text_screen_state)->frame].size);
            ((TextScreen *)text_screen_state)->state = 4;
        }
        break;
    case 4:
        approach_float(&screen_fade_level, 0.0f, 0.080000006f);
        if (((s32 (*)(void))text_screen_timer_tick)()) {
            text_screen_next();
            if (((TextScreen *)text_screen_state)->state != 5) {
                if (++((TextScreen *)text_screen_state)->tries >= 5) {
                    ((TextScreen *)text_screen_state)->tries = 0;
                    ((TextScreen *)text_screen_state)->state = 3;
                }
            }
        }
        break;
    case 5:
        if (game_mode_stacked() == 3) {
            game_mode_pop(0, 0);
            ((TextScreen *)text_screen_state)->state = 0;
        } else if (popup_queue_push(popup_queue, 0x1C)) {
            popup_queue_show_next(popup_queue);
            ((TextScreen *)text_screen_state)->state = 6;
        }
        break;
    case 6:
        if (D_00142BBC & 0x10000000) {
            if (!game_mode_in_cutscene()) {
                game_mode_push(3, 1, 7, 0, 0);
                ((TextScreen *)text_screen_state)->state = 0;
            }
        }
        break;
    }
    front_sound_update();
}
/* localdecomp:end func_L01_003FEA68 */

/* localdecomp:start func_L01_003FF240 */
typedef struct {
    s32 buffers[7];     /* 0x00 */
    u16 buffer;         /* 0x1C: the buffer drawn last */
    u8 pad1E[0x22 - 0x1E];
    s16 layout;         /* 0x22: index into `text_screen_pages` */
    u8 pad24[0x26 - 0x24];
    s16 active;         /* 0x26 */
    u8 pad28[0x2C - 0x28];
    s32 timer;          /* 0x2C */
    u8 pad30[0x370 - 0x30];
    s32 delay;          /* 0x370 */
    s32 fade;           /* 0x374 */
} TextScreen_003FF240;
extern TextPage text_screen_pages[];
extern s32 gs_frame_buffer_address[];
extern s32 D_L01_001D60C0;
__asm__(".extern D_L01_001D60C0, 4");
extern void begin_dma_section(s32);
extern long packet_upload_texture(s32, s32, s32, s32);
extern void text_screen_draw_title(void);
extern void text_screen_draw_fading_line(s32, f32);
extern void text_screen_draw_sliding_line(s32, f32);
extern void dma_close_draw_section(void);
extern void fill_screen_rgba(s32, s32, s32, s32);

/* Draws the text screen: the background picture, the page title and the lines, each fading
   (style 0) or sliding (styles 1 and 2) by the page timer, then the black fade over it. */
void text_screen_draw(void)
{
    TextScreen_003FF240 *screen = (TextScreen_003FF240 *)text_screen_state;
    s32 i, fade;
    f32 t;

    if (screen->active) {
        begin_dma_section(0);
        packet_upload_texture(screen->buffers[(s16)(screen->buffer ^ 1)] + 16, gs_frame_buffer_address[0], 512, 416);
        text_screen_draw_title();
        switch (text_screen_pages[screen->layout].v[6]) {
        case 0:
            for (i = 0; i < text_screen_pages[screen->layout].v[7]; i++) {
                fade = (D_L01_001D60C0 * 5 + 2) / 6;
                if (screen->timer < fade)
                    t = (f32)screen->timer / (f32)fade;
                else if (text_screen_pages[screen->layout].v[9] - fade < screen->timer)
                    t = (f32)(text_screen_pages[screen->layout].v[9] - screen->timer) / (f32)fade;
                else
                    t = 1.0f;
                text_screen_draw_fading_line(i, t);
            }
            break;
        case 1:
        case 2: {
            TextScreen_003FF240 *current;
            s32 j, n;
            for (j = 0; j < text_screen_pages[((TextScreen_003FF240 *)text_screen_state)->layout].v[7]; j = n) {
                n = j + 1;
                current = (TextScreen_003FF240 *)text_screen_state;
                text_screen_draw_sliding_line(j, 1.0f - ((f32)current->timer - (f32)(text_screen_pages[current->layout].v[7] - n) * (f32)current->delay) / (f32)current->fade);
            }
            break;
        }
        }
        dma_close_draw_section();
    }
    fill_screen_rgba(0, 0, 0, (s32)(screen_fade_level * 128.0f));
}
/* localdecomp:end func_L01_003FF240 */

/* localdecomp:start func_L01_003FF4E8 */
extern TextPage text_screen_pages[];

/* Fills entry page (0-31) of the text page table: title, first and last line text ids, page
   number, title y, first line y, style, lines on screen, line height, and a duration of hold *
   37 + 200 frames. */
void text_screen_set_page(s32 title_text, s32 first_text, s32 last_text, s32 number, s32 title_y, s32 lines_y,
                       s32 style, s32 line_count, s32 line_height, s32 hold, u32 page)
{
    if (page >= 32u)
        return;
    text_screen_pages[page].v[0] = title_text;
    text_screen_pages[page].v[1] = first_text;
    text_screen_pages[page].v[2] = last_text;
    text_screen_pages[page].v[3] = number;
    text_screen_pages[page].v[4] = title_y;
    text_screen_pages[page].v[5] = lines_y;
    text_screen_pages[page].v[6] = style;
    text_screen_pages[page].v[7] = line_count;
    text_screen_pages[page].v[8] = line_height;
    text_screen_pages[page].v[9] = hold * 37 + 200;
}
/* localdecomp:end func_L01_003FF4E8 */

/* localdecomp:start func_L01_003FF570 */
typedef struct {
    u8 pad0[0x22]; s16 current; u8 pad24[0x358];
    f32 duration; s32 copies; f32 spacing;
} Vars_003FF570;
extern s32 text_screen_state[];
extern TextPage text_screen_pages[];
extern u32 text_screen_text_color_003FF570;
extern f32 D_L01_001D60BC_003FF570;
__asm__(".extern D_L01_001D60B8_003FF570, 4");
__asm__(".extern D_L01_001D60BC_003FF570, 4");
/* Draws one line of the current page at a point in its life, progress running from 0 to 1: it
   slides in with fading trail copies, stays with a dark outline, then slides out. */
void text_screen_draw_sliding_line(s32 line, f32 progress) {
    extern s32 text_screen_row_line(s32, s32 *, s32 *);
    extern s32 text_screen_find_string(s32);
    extern void text_draw_sliding_line_003FF570(u8 *text, f32 t, s32 mode, s32 color, s32 x, s32 style);
    s32 page, first_line, string, y, i;
    f32 alpha, ratio;
    u32 color;
    if (!text_screen_row_line(line, &page, &first_line)) return;
    string = text_screen_find_string(text_screen_pages[page].v[1] + first_line);
    if (string == 0) return;
    y = text_screen_pages[((Vars_003FF570 *)text_screen_state)->current].v[5] + line * text_screen_pages[((Vars_003FF570 *)text_screen_state)->current].v[8];
    if (progress > 1.0f - ((Vars_003FF570 *)text_screen_state)->duration) {
        alpha = (progress - 1.0f + ((Vars_003FF570 *)text_screen_state)->duration) / ((Vars_003FF570 *)text_screen_state)->duration;
        if (alpha > 1.0f) alpha = 1.0f;
        else if (alpha < 0.0f) alpha = 0.0f;
        text_draw_sliding_line_003FF570((u8 *)string, alpha, 3, text_screen_text_color_003FF570, y, 1);
        for (i = ((Vars_003FF570 *)text_screen_state)->copies; i >= 0; i--) {
            f32 trail_progress = (progress - 1.0f + ((Vars_003FF570 *)text_screen_state)->duration) / ((Vars_003FF570 *)text_screen_state)->duration + (f32)i * ((Vars_003FF570 *)text_screen_state)->spacing;
            s32 grey;
            ratio = (f32)(((Vars_003FF570 *)text_screen_state)->copies - i) / (f32)((Vars_003FF570 *)text_screen_state)->copies;
            grey = (s32)(D_L01_001D60BC_003FF570 * ratio);
            color = ((grey << 16) | 0x80000000) | (grey << 8) | grey;
            if (trail_progress > 1.0f) trail_progress = 1.0f;
            else if (trail_progress < 0.0f) trail_progress = 0.0f;
            text_draw_sliding_line_003FF570((u8 *)string, trail_progress, 3, color, y, 0);
        }
    } else if (progress < ((Vars_003FF570 *)text_screen_state)->duration) {
        alpha = progress / ((Vars_003FF570 *)text_screen_state)->duration;
        if (alpha > 1.0f) alpha = 1.0f;
        else if (alpha < 0.0f) alpha = 0.0f;
        text_draw_sliding_line_003FF570((u8 *)string, alpha, 2, text_screen_text_color_003FF570, y, 1);
        for (i = ((Vars_003FF570 *)text_screen_state)->copies; i >= 0; i--) {
            f32 trail_progress = progress / ((Vars_003FF570 *)text_screen_state)->duration - (f32)i * ((Vars_003FF570 *)text_screen_state)->spacing;
            s32 grey;
            ratio = (f32)(((Vars_003FF570 *)text_screen_state)->copies - i) / (f32)((Vars_003FF570 *)text_screen_state)->copies;
            grey = (s32)(D_L01_001D60BC_003FF570 * ratio);
            color = ((grey << 16) | 0x80000000) | (grey << 8) | grey;
            if (trail_progress > 1.0f) trail_progress = 1.0f;
            else if (trail_progress < 0.0f) trail_progress = 0.0f;
            text_draw_sliding_line_003FF570((u8 *)string, trail_progress, 2, color, y, 0);
        }
    } else {
        text_draw_sliding_line_003FF570((u8 *)string, 1.0f, 0, text_screen_text_color_003FF570, y, 1);
        text_draw_sliding_line_003FF570((u8 *)string, -2.2f, 1, 0x80000000, y - 2, 0);
        text_draw_sliding_line_003FF570((u8 *)string, 0.0f, 1, 0x80000000, y - 2, 0);
        text_draw_sliding_line_003FF570((u8 *)string, 2.2f, 1, 0x80000000, y - 2, 0);
        text_draw_sliding_line_003FF570((u8 *)string, -2.2f, 1, 0x80000000, y + 2, 0);
        text_draw_sliding_line_003FF570((u8 *)string, 0.0f, 1, 0x80000000, y + 2, 0);
        text_draw_sliding_line_003FF570((u8 *)string, 2.2f, 1, 0x80000000, y + 2, 0);
        text_draw_sliding_line_003FF570((u8 *)string, 1.0f, 0, text_screen_text_color_003FF570, y, 0);
    }
}
/* localdecomp:end func_L01_003FF570 */

/* localdecomp:start func_L01_003FF9F0 */
extern s32 screen_width;
extern f32 text_screen_slide_start[];
typedef struct { u8 pad0[0x22]; s16 index; u8 pad24[0x364]; s32 value; } State_003FF9F0;
extern s32 text_screen_state[];
extern TextPage text_screen_pages[];
/* Draws a text line at height y, or with style 1 the faint bar behind it. Mode 0 centers it, 1
   offsets the center by t pixels, and 2 and 3 slide it in and out as t goes from 0 to 1. */
void text_draw_sliding_line(u8 *text,s32 mode,s32 color,s32 y,s32 style,f32 t) {
    extern s32 libc_strlen_003FF9F0(u8 *) __asm__("func_0011B868");
    extern s32 font_string_width_unscaled(u8 *,s32);
    extern s32 text_screen_slide_ease(f32,f32,f32);
    extern void font_set_window_forward(void *,s32,s32,s32,s32,s32,s32,s32,s32);
    extern void text_box_draw(void *,s32,s32,s32,long,f32,f32);
    extern void fx_screen_rect_003FF9F0(s32,s32,s32,s32,unsigned long);
    u8 rect[32] __attribute__((aligned(16)));
    s32 center_x=0;
    s32 width;
    f32 alpha=0.0f;
    width=font_string_width_unscaled(text,libc_strlen_003FF9F0(text));
    switch(mode) {
    case 1: center_x=(s32)t;
    case 0: center_x+=screen_width/2; alpha=1.0f; break;
    case 2: center_x=text_screen_slide_ease(text_screen_slide_start[0],(f32)(screen_width/2)+(f32)width,t)-width; alpha=t; break;
    case 3: { f32 u=1.0f-t; center_x=width+screen_width-text_screen_slide_ease(text_screen_slide_start[0],(f32)(screen_width/2)+(f32)width,u); alpha=u; break; }
    }
    if(style==0) {
        State_003FF9F0 *screen=(State_003FF9F0 *)text_screen_state;
        s32 line_height=text_screen_pages[((State_003FF9F0 *)text_screen_state)->index].v[8];
        font_set_window_forward(rect,y,y+line_height,-screen_width,screen_width*2,center_x,y+line_height/2,screen->value,3);
        text_box_draw(rect,color,(s32)text,-1,0x80000000L,1.0f,1.0f);
    } else if(style==1) {
        s16 index = ((State_003FF9F0 *)text_screen_state)->index;
        f32 intensity = alpha * 96.0f;
        s32 center = screen_width;
        fx_screen_rect_003FF9F0(y + 2, y + text_screen_pages[index].v[8] - 2, -center, center * 2, (s32)intensity << 24);
    }
}
/* localdecomp:end func_L01_003FF9F0 */

/* localdecomp:start func_L01_003FFC88 */
typedef struct {
    char pad00[0x22];
    s16 f22;
    char pad24[0x364];
    s32 f388;
} S_003FFC88;
extern s32 text_screen_state[];
extern s32 view_rect;
extern s32 text_screen_text_color;
__asm__(".extern D_L01_001D60B8, 4");
extern s32 text_screen_row_line(s32 a0, s32 *a1, s32 *a2);
extern s32 text_screen_find_string(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_screen_rect_003FFC88(s32, s32, s32, s32, unsigned long);
extern void font_set_window_forward(void *,s32,s32,s32,s32,s32,s32,s32,s32);
extern s32 colour_lerp(s32, s32, f32);
extern void text_box_draw(void *,s32,s32,s32,long,f32,f32);

/* Draws line row of the current page with a shadow and a backing bar, all faded by t (0 to 1). */
void text_screen_draw_fading_line(s32 row, f32 t) {
    s32 rect[8];
    s32 page, first_line;
    s32 text;
    s32 y;
    S_003FFC88 *screen;
    if (text_screen_row_line(row, &page, &first_line)) {
        text = text_screen_find_string(text_screen_pages[page].v[1] + first_line);
        if (text) {
            packet_set_gs_register(0x47, 0x33001);
            screen = (S_003FFC88 *)text_screen_state;
            y = text_screen_pages[screen->f22].v[5] + row * text_screen_pages[screen->f22].v[8];
            fx_screen_rect_003FFC88(y + 2, y + text_screen_pages[screen->f22].v[8] - 2,
                                   0, view_rect, (s32)(t * 96.0f) << 24);
            font_set_window_forward(rect, y, y + text_screen_pages[screen->f22].v[8], 0, view_rect, view_rect / 2 + 2,
                          y + text_screen_pages[screen->f22].v[8] / 2 + 1, screen->f388, 3);
            text_box_draw(rect, colour_lerp(0, 0x80000000, t), text, -1, 0x80000000L, 1.0f, 1.0f);
            font_set_window_forward(rect, y, y + text_screen_pages[screen->f22].v[8], 0, view_rect, view_rect / 2,
                          y + text_screen_pages[screen->f22].v[8] / 2, screen->f388, 3);
            text_box_draw(rect, colour_lerp(text_screen_text_color & 0xFFFFFF, text_screen_text_color, t), text, -1, 0x80000000L, 1.0f, 1.0f);
        }
    }
}
/* localdecomp:end func_L01_003FFC88 */

/* localdecomp:start func_L01_003FFED0 */
extern s32 text_screen_state[];
extern s32 view_rect;
extern s32 text_screen_text_color;
__asm__(".extern D_L01_001D60B8, 4");
/* Draws the current page's title, with six translucent bands of shrinking height above the first
   line's position. */
void text_screen_draw_title(void) {
    extern s32 text_screen_find_string(s32);
    extern void font_set_window_forward(void *,s32,s32,s32,s32,s32,s32,s32,s32);
    extern void text_box_draw(void *,s32,s32,s32,long,f32,f32);
    extern void fx_screen_rect(s32,s32,s32,s32,u32);
    s32 rect[8];
    s32 text;
    s32 bottom,height,i,divisor;
    text=text_screen_find_string(text_screen_pages[((S_004001E8 *)text_screen_state)->f22].v[0]);
    if(text) {
        { S_004001E8 *screen=(S_004001E8 *)text_screen_state;
        font_set_window_forward(rect,0,text_screen_pages[((S_004001E8 *)text_screen_state)->f22].v[5],0,view_rect,view_rect/2,text_screen_pages[((S_004001E8 *)text_screen_state)->f22].v[4],18,1);
        text_box_draw(rect,text_screen_text_color,text,-1,0x80000000L,1.0f,1.0f);
        }
        bottom=text_screen_pages[((S_004001E8 *)text_screen_state)->f22].v[5]-2;
        height=text_screen_pages[((S_004001E8 *)text_screen_state)->f22].v[5]-4;
        divisor=6;
        for(i=5;i>=0;i--) {
            fx_screen_rect(bottom-height,bottom,-view_rect,view_rect*2,0x18000000);
            height=height*5/divisor;
        }
        { S_004001E8 *screen=(S_004001E8 *)text_screen_state;
        font_set_window_forward(rect,0,text_screen_pages[screen->f22].v[5],0,view_rect,view_rect/2,text_screen_pages[screen->f22].v[4],18,1);
        text_box_draw(rect,text_screen_text_color,text,-1,0x80000000L,1.0f,1.0f);
        }
    }
}
/* localdecomp:end func_L01_003FFED0 */

/* localdecomp:start func_L01_004000C0 */
typedef struct {
    s32 value;          
    s32 key;            
    char pad08[8];
} TextEntry;
extern s32 text_screen_state[];

/* from rac2-decomp's func_L00_002E36F8, renamed */
s32 text_screen_find_string(s32 text_id)
{
    TextEntry *entry;
    s32 count = text_screen_state[4];
    s32 i;
    if (count > 0) {
        i = 0;
        entry = (TextEntry *)text_screen_state[3];
        do {
            if (entry->key == text_id)
                return entry->value;
            entry++;
            i++;
        } while (i < count);
    }
    return 0;
}
/* localdecomp:end func_L01_004000C0 */

/* localdecomp:start func_L01_00400100 */
/* Sets up the loaded text table: the entry count is its first word over 16, and each entry's
   string offset becomes a pointer. */
void text_screen_fix_table(void) {
    s32 i;

    text_screen_state[3] = text_screen_state[2];
    text_screen_state[4] = *(u32 *)text_screen_state[3] >> 4;
    for (i = 0; i < text_screen_state[4]; i++) {
        ((TextEntry *)text_screen_state[3])[i].value += text_screen_state[3];
    }
}
/* localdecomp:end func_L01_00400100 */

/* localdecomp:start func_L01_00400160 */
/* Writes the current page to page and the text offset of screen row row to line; returns 1 if
   the page is valid and has a line there. */
s32 text_screen_row_line(s32 row, s32 *page, s32 *line) {
    u8 *screen = (u8 *)text_screen_state;

    *page = *(s16 *)(screen + 0x22);
    *line = *(s16 *)(screen + 0x24) + row;
    if (*page >= 0 && *page < text_screen_pages[32].v[0]) {
        return !(text_screen_pages[*page].v[2] < text_screen_pages[*page].v[1] + *line);
    }
    return 0;
}
/* localdecomp:end func_L01_00400160 */

/* localdecomp:start func_L01_004001C8 */
void timer_tick(void *);
extern u8 text_screen_timer[];

/* Ticks the text screen's frame timer (+0x2C) with timer_tick, leaving its result for the
   caller. */
void text_screen_timer_tick(void) {
    timer_tick(text_screen_timer);
}
/* localdecomp:end func_L01_004001C8 */

/* localdecomp:start func_L01_004001E8 */
extern s32 text_screen_state[];
extern s16 text_screen_mode[];
extern s32 text_screen_advance(void);

/* Moves the text screen on to the next lines and sets the timer to how long they stay; after the
   last page, sets the screen's state to 5 (leave). */
void text_screen_next(void)
{
    S_004001E8 *screen;
    s32 style;
    if (text_screen_advance() != 0) {
        screen = (S_004001E8 *)text_screen_state;
        style = text_screen_pages[screen->f22].v[6];
        if (style == 0) {
            screen->f2C = text_screen_pages[screen->f22].v[9];
        } else if (style >= 0) {
            if (style < 3) {
                screen->f2C = screen->f374 + screen->f370 * (text_screen_pages[screen->f22].v[7] - 1);
            }
        }
    } else {
        text_screen_mode[0] = 5;
    }
}
/* localdecomp:end func_L01_004001E8 */

/* localdecomp:start func_L01_00400280 */
/* Advances to the next screenful of the current page, or to the next page. Returns 0 when there
   are no pages left. */
s32 text_screen_advance(void) {
    extern s32 text_screen_row_line(s32 a0, s32 *a1, s32 *a2);
    s32 page, line;
    S_004001E8 *screen = (S_004001E8 *)text_screen_state;
    if (screen->f22 == -1) {
        screen->f22 = 0;
        ((s16 *)screen)[18] = 0;
        return 1;
    }
    if (text_screen_row_line(text_screen_pages[screen->f22].v[7], &page, &line)) {
        if (text_screen_pages[screen->f22].v[7] != 0) {
            screen->f22 = page;
            ((s16 *)screen)[18] = line;
            return 1;
        }
    }
    ((S_004001E8 *)text_screen_state)->f22++;
    ((s16 *)text_screen_state)[18] = 0;
    return ((S_004001E8 *)text_screen_state)->f22 < text_screen_pages[32].v[0];
}
/* localdecomp:end func_L01_00400280 */

/* localdecomp:start func_L01_00400368 */
/* from rac2-decomp's func_L00_002E3A68, renamed */
s32 text_screen_slide_ease(f32 a,f32 b,f32 t) {
 f32 difference=b-a;
 f32 squared=t*t;
 a=a*t;
 difference=difference*squared;
 a=a+difference;
 return (s32)a;
}
/* localdecomp:end func_L01_00400368 */

/* localdecomp:start func_L01_00400390 */
extern u8 challenge_mode[];
extern HelpDeathWeight help_death_weights[][16][10];
extern s32 area_deaths[][16];

/* Returns the help measure for a level and area: the sum over 10 weighted records of weight
   times the area's death count. It is 0 in challenge mode or out of range. */
s32 help_measure(s32 level, s32 area) {
    HelpDeathWeight *entry;
    s32 sum;
    s32 i;

    if (challenge_mode[0] != 0) {
        return 0;
    }
    if (level >= 30) {
        return 0;
    }
    if (area >= 16) {
        return 0;
    }
    entry = help_death_weights[level][area];
    sum = 0;
    for (i = 9; i >= 0; i--) {
        sum += entry->weight * area_deaths[entry->row][entry->col];
        entry++;
    }
    return sum;
}
/* localdecomp:end func_L01_00400390 */

/* localdecomp:start func_L01_00400430 */
extern u8 challenge_mode[];
extern s32 level_current;
extern s32 help_measure(s32 a0, s32 a1);
/* Returns 3 in challenge mode; otherwise 3 minus the current level's help measure for the area
   over 100, but at least 1. */
s32 nanotech_amount_pick(s32 area) {
    u8 challenge = challenge_mode[0];
    s32 amount;
    if (challenge != 0) {
        return 3;
    }
    amount = 3 - help_measure(level_current, area) / 100;
    if (challenge < amount) {
        return amount;
    }
    return 1;
}
/* localdecomp:end func_L01_00400430 */

/* localdecomp:start func_L01_00400490 */
extern u8 challenge_mode[];
extern s32 level_current;          /* the level number: no size hint, so Ps2EeAs reads it with `lui` here */
extern HelpDeathWeight help_death_weights[][16][10];

/* help_checkpoint_refund: 100 / the area's first help weight, rounded up; 0 in challenge mode. */
s32 help_checkpoint_refund(s32 area) {
    HelpDeathWeight *tap;
    s32 refund;

    if (challenge_mode[0] != 0) {
        return 0;
    }
    tap = help_death_weights[level_current][area];
    refund = 100 / tap->weight;
    if (100 % tap->weight != 0) {
        return refund + 1;
    }
    return refund;
}
/* localdecomp:end func_L01_00400490 */

/* localdecomp:start func_L01_004004F8 */
typedef struct { u8 pad[0x46]; u8 kind; } MobyClassInfo;
typedef struct {
    u8 pad[0x24]; MobyClassInfo *parent;
    u8 pad28[0x82]; s16 kind;
} ChallengeScaledMoby;
typedef struct {
    f32 value; s16 amount; u8 pad06[0xE]; u8 color[3];
} MobyDamageRecord;
extern u8 challenge_mode[];
extern u8 annihilation_alt_scale_flag[];
extern s32 level_current;
extern f32 challenge_damage_scales[];
extern f32 challenge_health_scales[];
extern f32 challenge_damage_scale_alt;
extern f32 challenge_health_scale_alt;
__asm__(".extern D_L01_001DAA38, 4");
__asm__(".extern D_L01_001DAA30, 4");
/* In challenge mode, scales a new moby's damage record by per-level factors: the amount at +4
   (also copied as a float to +0) and the three bytes at +0x14, capped at 255. Mobys of class
   category 13 use the two tables the other way round. */
void moby_challenge_scale(ChallengeScaledMoby *moby) {
    extern MobyDamageRecord *moby_damage_record(void);
    MobyDamageRecord *record;
    f32 amount_scale, color_scale;
    s32 byte_ptr, end;
    s32 scaled;
    s32 limit;
    if (challenge_mode[0] == 0) return;
    if (moby->kind == 500 || moby->kind == 502 || moby->kind == 505 || moby->kind == 512) return;
    if (level_current >= 60) return;
    record = moby_damage_record();
    if (record == 0) return;
    if (moby->parent != 0 && moby->parent->kind == 13) {
        amount_scale = level_current == 7 && annihilation_alt_scale_flag[0] ? challenge_damage_scale_alt : challenge_damage_scales[level_current];
        color_scale = level_current == 7 && annihilation_alt_scale_flag[0] ? challenge_health_scale_alt : challenge_health_scales[level_current];
    } else {
        amount_scale = level_current == 7 && annihilation_alt_scale_flag[0] ? challenge_health_scale_alt : challenge_health_scales[level_current];
        color_scale = level_current == 7 && annihilation_alt_scale_flag[0] ? challenge_damage_scale_alt : challenge_damage_scales[level_current];
    }
    limit = 255;
    byte_ptr = (s32)record->color;
    record->amount = (s32)(record->amount * amount_scale);
    record->value = record->amount;
    end = byte_ptr + 3;
    do {
        scaled = (s32)(*(u8 *)byte_ptr * color_scale);
        if (scaled >= 256) scaled = limit;
        *(u8 *)byte_ptr = scaled;
        byte_ptr++;
    } while (byte_ptr < end);
}
/* localdecomp:end func_L01_004004F8 */

/* localdecomp:start func_L01_004006C8 */
extern u8 moby_kill_counts[][1024];

/* Returns value times the percentage the table gives for how often the moby with this UID has
   been killed (0 to 7), divided by 100. */
s32 moby_bolt_pct(u8 *table, s32 value, s32 uid) {
    s32 kill_counts = moby_kill_counts[*(s32 *)0x1D545C][uid >> 1];

    return (table[(uid & 1) ? ((kill_counts >> 4) & 7) : (kill_counts & 7)] * value) / 100;
}
/* localdecomp:end func_L01_004006C8 */
