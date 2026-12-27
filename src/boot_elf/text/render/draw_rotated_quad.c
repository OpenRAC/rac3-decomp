#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/draw_rotated_quad.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"
#include "structs/text_types.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gs_upload_image(s32, s32, s32, s32, s32, s32);
extern void quick_select_request_reset_front(void);
extern void rotated_quad_flag_clear(void);
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */
extern void flush_cache_syscall(s32);
extern u32 *packet_write_ptr;
extern u8 gfx_clear_packet_ref[], gfx_clear_packet_copy_ref[];
s32 hud_anim_find(s32);
extern void hud_ammo_widget_update();
extern s32 hud_draw_depth;
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* localdecomp:start func_00397A18 */
/* Draws the texture described by the TEX0 value tex, texels 0 to (tw, th), as a half-transparent
   quad centered on (x, y) and rotated by ang radians. h is the half-size along the direction of
   ang and w the half-size across it. */
void draw_rotated_quad(f32 x, f32 y, f32 w, f32 h, f32 angle, s32 tex_width, s32 tex_height, unsigned long tex0) {
    Vec4f half_along, half_across, center, corner0, corner1, corner2, corner3;
    unsigned long *packet;
    center.x = x;
    center.y = y;
    half_along.x = h * fast_sin(angle);
    half_along.y = h * fast_cos(angle);
    half_across.x = -w * fast_cos(angle);
    half_across.y = w * fast_sin(angle);
    {
        vu0_q va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(va));
    }
    {
        vu0_q va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner0));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(va));
    }
    {
        vu0_q va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(va));
    }
    {
        vu0_q va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner1));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(va));
    }
    {
        vu0_q va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(va));
    }
    {
        vu0_q va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner2));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(va));
    }
    {
        vu0_q va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(va));
    }
    {
        vu0_q va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner3));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(va));
    }
    packet_write_ptr[0] = 0x10000007;
    packet_write_ptr[1] = 0;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000007;
    packet = (unsigned long *)(packet_write_ptr + 4);
    packet_write_ptr = (u32 *)packet;
    packet[0] = 0xB400000000008001UL;
    packet[1] = 0x53535353106UL;
    packet[2] = tex0;
    packet[3] = 0x154;
    packet[4] = 0x807F7F7F;
    packet[5] = tex_width << 4;
    packet[6] = (unsigned long)(((s32)corner0.x + screen_offset_x - 8) | ((long)((s32)corner0.y + screen_offset_y - 8) << 16)) | ((long)hud_draw_depth << 32);
    packet[7] = (tex_height << 20) + (tex_width << 4);
    packet[8] = (unsigned long)(((s32)corner1.x + screen_offset_x - 8) | ((long)((s32)corner1.y + screen_offset_y - 8) << 16)) | ((long)hud_draw_depth << 32);
    packet[9] = 0;
    packet[10] = (unsigned long)(((s32)corner2.x + screen_offset_x - 8) | ((long)((s32)corner2.y + screen_offset_y - 8) << 16)) | ((long)hud_draw_depth << 32);
    packet[11] = tex_height << 20;
    packet[12] = (unsigned long)(((s32)corner3.x + screen_offset_x - 8) | ((long)((s32)corner3.y + screen_offset_y - 8) << 16)) | ((long)hud_draw_depth << 32);
    packet[13] = 0;
    packet_write_ptr += 0x1C;
}
/* localdecomp:end func_00397A18 */

/* localdecomp:start func_00397D60 */
extern u32 *packet_write_ptr_00397D60;
extern int sceGsSetDefLoadImage(void *, s16, s16, s16, s32, s32, s16, s16);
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
        packet_write_ptr_00397D60[0] = 0x10000006;
        packet_write_ptr_00397D60[1] = 0;
        packet_write_ptr_00397D60[2] = 0;
        packet_write_ptr_00397D60[3] = 0x50000006;
        packet = packet_write_ptr_00397D60 + 4;
        packet_write_ptr_00397D60 = (u32 *)((u8 *)packet_write_ptr_00397D60 + 0x70);
    } else {
        packet = local_packet;
    }
    sceGsSetDefLoadImage(packet, vram_block, buffer_width, psm, 0, 0, 1 << log2_width, 1 << log2_height);
    if (immediate == 0) {
        packet_write_ptr_00397D60[0] = qword_count | 0x30000000;
        packet_write_ptr_00397D60[1] = pixels;
        packet_write_ptr_00397D60[2] = 0;
        packet_write_ptr_00397D60[3] = qword_count | 0x50000000;
        packet_write_ptr_00397D60 += 4;
    } else {
        flush_cache_syscall(0);
        sceGsExecLoadImage(packet, pixels);
    }
}
/* localdecomp:end func_00397D60 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00397ED0);

/* localdecomp:start func_00397EF0 */
typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ s32 max_value;
    /* 0x0C */ s32 *value_ptr;
    /* 0x10 */ u8 pad10[0x5C];
    /* 0x6C */ s32 fade_level;
    /* 0x70 */ u8 b[2];
    /* 0x72 */ u8 pad72[2];
    /* 0x74 */ s32 shown_value;
    /* 0x78 */ u8 pad78[4];
    /* 0x7C */ s32 hold_timer;
} HudAmmoCounter;
/* Update handler of the ammo counter widget: copies the value, clamped to 0..max, into the shown
   field. While the hold timer is at least 4 it advances two opening steps (each up to 8),
   otherwise it winds them back and then lets the widget hide. */
void hud_ammo_widget_update(HudAmmoCounter *widget) {
    u8 *open_steps = widget->b;
    s32 value = *widget->value_ptr;
    s32 max_value = widget->max_value;
    widget->shown_value = value;
    if (max_value < value) {
        widget->shown_value = max_value;
    } else if (value < 0) {
        widget->shown_value = 0;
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
/* localdecomp:end func_00397EF0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00397FA0);

/* localdecomp:start func_00397FB0 */
extern u8 screen_dim_requested;
/* Asks for the screen to be dimmed this frame. */
void screen_dim_request(void) { screen_dim_requested = 1; }
/* localdecomp:end func_00397FB0 */

/* localdecomp:start func_00397FC0 */
__asm__(".extern D_001D5EDC, 1");
__asm__(".extern D_001D5ED8, 4");
extern s32 screen_dim_level;
extern void fill_screen_rgba();
/* Moves the screen dimming one step up if it was requested since the last call, else one step
   down (0 to 10), and draws a black full-screen layer with alpha up to 48 when the level is
   above zero. */
void screen_dim_update(void) {
    s32 alpha;
    f32 level;
    if (screen_dim_requested) {
        screen_dim_requested = 0;
        screen_dim_level = screen_dim_level + 1;
        if (screen_dim_level > 10) screen_dim_level = 10;
    } else {
        screen_dim_level = screen_dim_level - 1;
        if (screen_dim_level < 0) screen_dim_level = 0;
    }
    level = (f32)screen_dim_level;
    level = level / 10.0f;
    level = level * 48.0f;
    alpha = (s32)level;
    if (alpha) fill_screen_rgba(0, 0, 0, alpha);
}
/* localdecomp:end func_00397FC0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00398058);

/* localdecomp:start func_00398060 */
extern u8 D_001D5EDD;
/* Clears the byte flag D_001D5EDD. */
void rotated_quad_flag_clear(void) {
    D_001D5EDD = 0;
}
/* localdecomp:end func_00398060 */

/* localdecomp:start func_00398068 */
extern s32 D_001D5EE0;
/* Resets the state D_001D5EE0 to 0 (idle). */
void quick_select_request_reset_front(void) {
    D_001D5EE0 = 0;
}
/* localdecomp:end func_00398068 */
