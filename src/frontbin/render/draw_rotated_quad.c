#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/draw_rotated_quad.h"
#include "structs/vector.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void quick_select_request_reset_front(void);
extern void rotated_quad_flag_clear(void);
/* --- end of declarations from other files --- */

/* declarations of 3972A0.c's earlier functions */
extern void gs_upload_image(s32, s32, s32, s32, s32, s32);
extern void hud_ammo_widget_update();

/* localdecomp:start func_00397638 */
#include "vu0.h"
extern u32 *front_dma_cursor_00397638;
extern s32 front_screen_offset_x;
extern s32 front_screen_offset_y;
extern s32 front_hud_draw_depth;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
/* Draws the texture given by the TEX0 value tex, texels 0 to (tw, th), as a blended quad
   centered on (x, y) and rotated by ang radians. h is the half-size along the direction of the
   angle and w the half-size across it. */
void draw_rotated_quad(f32 x, f32 y, f32 w, f32 h, f32 angle, s32 tex_width, s32 tex_height, unsigned long tex0) {
    Vec4f half_along, half_across, center, corner0, corner1, corner2, corner3;
    unsigned long *packet;
    center.x = x;
    center.y = y;
    half_along.x = h * fast_sin(angle);
    half_along.y = h * fast_cos(angle);
    half_across.x = -w * fast_cos(angle);
    half_across.y = w * fast_sin(angle);
    vec_add_ba(&corner0, &center, &half_along);
    vec_sub_ba(&corner0, &corner0, &half_across);
    vec_add_ba(&corner1, &center, &half_along);
    vec_add_ba(&corner1, &corner1, &half_across);
    vec_sub_ab(&corner2, &center, &half_along);
    vec_sub_ba(&corner2, &corner2, &half_across);
    vec_sub_ab(&corner3, &center, &half_along);
    vec_add_ab(&corner3, &corner3, &half_across);
    front_dma_cursor_00397638[0] = 0x10000007;
    front_dma_cursor_00397638[1] = 0;
    front_dma_cursor_00397638[2] = 0;
    front_dma_cursor_00397638[3] = 0x50000007;
    packet = (unsigned long *)(front_dma_cursor_00397638 + 4);
    front_dma_cursor_00397638 = (u32 *)packet;
    packet[0] = 0xB400000000008001UL;
    packet[1] = 0x53535353106UL;
    packet[2] = tex0;
    packet[3] = 0x154;
    packet[4] = 0x807F7F7F;
    packet[5] = tex_width << 4;
    packet[6] = (unsigned long)(((s32)corner0.x + front_screen_offset_x - 8) | ((long)((s32)corner0.y + front_screen_offset_y - 8) << 16)) | ((long)front_hud_draw_depth << 32);
    packet[7] = (tex_height << 20) + (tex_width << 4);
    packet[8] = (unsigned long)(((s32)corner1.x + front_screen_offset_x - 8) | ((long)((s32)corner1.y + front_screen_offset_y - 8) << 16)) | ((long)front_hud_draw_depth << 32);
    packet[9] = 0;
    packet[10] = (unsigned long)(((s32)corner2.x + front_screen_offset_x - 8) | ((long)((s32)corner2.y + front_screen_offset_y - 8) << 16)) | ((long)front_hud_draw_depth << 32);
    packet[11] = tex_height << 20;
    packet[12] = (unsigned long)(((s32)corner3.x + front_screen_offset_x - 8) | ((long)((s32)corner3.y + front_screen_offset_y - 8) << 16)) | ((long)front_hud_draw_depth << 32);
    packet[13] = 0;
    front_dma_cursor_00397638 += 0x1C;
}
/* localdecomp:end func_00397638 */

/*
 * The US matched it with `@ps2as`; here the file's own flags (-mno-split-addresses, default
 * assembler) must do it, so the global is reached the way retail reaches it: the reads of the
 * pointer at 0x001DA050 go through an unsized alias (never small data, so `lui`/`lw`), while the
 * writes of the pointer itself stay on the sized declaration ($gp).
 */

/* localdecomp:start func_00397980 */
extern u32 *front_dma_cursor_00397980;
extern u32 front_dma_cursor_00397980_lui[];
extern int sceGsSetDefLoadImage(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern int sceGsExecLoadImage(void *, s32);
/* Uploads a 1<<log2_width by 1<<log2_height image from pixels to GS memory at block vram_block.
   It appends the transfer to the DMA chain, or performs it at once when immediate is nonzero. */
void gs_upload_image(s32 pixels, s32 vram_block, s32 psm, s32 log2_width, s32 log2_height, s32 immediate) {
    u32 local_packet[24];
    u32 *packet;
    s32 buffer_width, qword_count;
    buffer_width = (1 << log2_width) >> 6;
    qword_count = 1 << (log2_width + log2_height - 4);
    if (buffer_width <= 0) buffer_width = 1;
    if (immediate == 0) {
        ((u32 *)front_dma_cursor_00397980_lui[0])[0] = 0x10000006;
        ((u32 *)front_dma_cursor_00397980_lui[0])[1] = 0;
        ((u32 *)front_dma_cursor_00397980_lui[0])[2] = 0;
        ((u32 *)front_dma_cursor_00397980_lui[0])[3] = 0x50000006;
        packet = (u32 *)front_dma_cursor_00397980_lui[0] + 4;
        front_dma_cursor_00397980 = (u32 *)((u8 *)front_dma_cursor_00397980_lui[0] + 0x70);
    } else {
        packet = local_packet;
    }
    sceGsSetDefLoadImage(packet, vram_block, buffer_width, psm, 0, 0, 1 << log2_width, 1 << log2_height);
    if (immediate == 0) {
        front_dma_cursor_00397980[0] = qword_count | 0x30000000;
        ((u32 *)front_dma_cursor_00397980_lui[0])[1] = pixels;
        ((u32 *)front_dma_cursor_00397980_lui[0])[2] = 0;
        ((u32 *)front_dma_cursor_00397980_lui[0])[3] = qword_count | 0x50000000;
        front_dma_cursor_00397980 = (u32 *)front_dma_cursor_00397980_lui[0] + 4;
    } else {
        flush_cache_syscall(0);
        sceGsExecLoadImage(packet, pixels);
    }
}
/* localdecomp:end func_00397980 */

LINKER_REMNANT("asm/remnants", func_00397AF0);


/* localdecomp:start func_00397B10 */
/* Update callback of the ammo counter widget: copies the value, clamped to 0..max, into the
   shown field. While the hold timer is at least 4 (which it caps at 4) it advances two opening
   steps (each up to 8); otherwise it winds them back and then lets the widget hide. */
void hud_ammo_widget_update(HudAmmoCounter *widget) {
    u8 *open_steps = widget->b;
    s32 value = *widget->unk_0C;
    s32 max_value = widget->max;
    widget->max2 = value;
    if (max_value < value) {
        widget->max2 = max_value;
    } else if (value < 0) {
        widget->max2 = 0;
    }
    if (widget->hold_timer >= 4) {
        widget->hold_timer = 4;
        if (open_steps[0] < 8) {
            open_steps[0]++;
        } else if (open_steps[1] < 8) {
            open_steps[1]++;
        }
    } else {
        widget->fade_level = 1;
        if (open_steps[1] != 0) {
            open_steps[1]--;
        } else if (open_steps[0] != 0) {
            open_steps[0]--;
        } else {
            widget->fade_level = -6;
        }
    }
}
/* localdecomp:end func_00397B10 */

LINKER_REMNANT("asm/remnants", func_00397BC0);

/* localdecomp:start func_00397BD0 */
extern u8 front_screen_dim_requested;
/* Asks for the screen to be dimmed this frame. */
void screen_dim_request(void) { front_screen_dim_requested = 1; }
/* localdecomp:end func_00397BD0 */

/* localdecomp:start func_00397BE0 */
__asm__(".extern D_001D5EDC, 1");
__asm__(".extern D_001D5ED8, 4");
extern s32 front_screen_dim_level;
extern void fill_screen_rgba();
/* Moves the screen dimming one step up if it was requested since the last call, else one step
   down (0 to 10), and passes an alpha of up to 48 to `fill_screen_rgba` (with color 0, 0, 0) when it
   is above zero. */
void screen_dim_update(void) {
    s32 alpha;
    f32 level;
    if (front_screen_dim_requested) {
        front_screen_dim_requested = 0;
        front_screen_dim_level = front_screen_dim_level + 1;
        if (front_screen_dim_level > 10) front_screen_dim_level = 10;
    } else {
        front_screen_dim_level = front_screen_dim_level - 1;
        if (front_screen_dim_level < 0) front_screen_dim_level = 0;
    }
    level = (f32)front_screen_dim_level;
    level = level / 10.0f;
    level = level * 48.0f;
    alpha = (s32)level;
    if (alpha) fill_screen_rgba(0, 0, 0, alpha);
}
/* localdecomp:end func_00397BE0 */

LINKER_REMNANT("asm/remnants", func_00397C78);

/* localdecomp:start func_00397C80 */
extern u8 D_001D5EDD;
/* Clears the byte flag D_001D5EDD. */
void rotated_quad_flag_clear(void) {
    D_001D5EDD = 0;
}
/* localdecomp:end func_00397C80 */

/* localdecomp:start func_00397C88 */
extern s32 D_001D5EE0;
/* Resets the state D_001D5EE0 to 0 (idle). */
void quick_select_request_reset_front(void) {
    D_001D5EE0 = 0;
}
/* localdecomp:end func_00397C88 */
