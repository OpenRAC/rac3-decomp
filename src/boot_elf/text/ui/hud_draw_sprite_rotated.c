#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_draw_sprite_rotated.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/ui_types.h"
#include "structs/sprite.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */
extern u32 *packet_write_ptr;
extern u8 gfx_clear_packet_ref[], gfx_clear_packet_copy_ref[];
s32 hud_anim_find(s32);
extern s32 screen_offset_x;
extern s32 screen_offset_y;

/* localdecomp:start func_00397680 */
extern struct HudFrameRefs *hud_frame_refs;
extern struct HudImagePages *hud_image_pages;
extern unsigned long hud_texture_tex0();
extern vu0_q hud_sprite_giftag[];
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
/* Draws a whole HUD texture as a quad centered on (x, y) and rotated by ang radians, with a
   color per corner. h is the half-size along the direction of ang and w the half-size across it. */
void hud_draw_sprite_rotated(s32 texture, f32 x, f32 y, f32 w, f32 h, const SpriteVertexColors *colors, f32 angle) {
    Vec4f half_along, half_across, center, corner0, corner1, corner2, corner3;
    unsigned long *packet;
    struct HudFrameRefs *pair = (struct HudFrameRefs *)((texture << 2) + (s32)hud_frame_refs);
    struct HudImagePages *image = hud_image_pages + pair->hud_image_page_index;
    s32 tex_width = 1 << image->width;
    s32 tex_height = 1 << image->log2_height;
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
        __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(va));
    }
    {
        vu0_q va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner3));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(va));
    }
    {
        vu0_q va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(va));
    }
    {
        vu0_q va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner2));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(va));
    }
    {
        vu0_q va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(va));
    }
    {
        vu0_q va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner1));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(va));
    }
    {
        vu0_q va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(va));
    }
    {
        vu0_q va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner0));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(va));
    }
    packet_write_ptr[0] = 0x10000008;
    packet_write_ptr[1] = 0;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000008;
    {
        u32 *head = packet_write_ptr;
        vu0_q *giftag = hud_sprite_giftag;
        packet_write_ptr = head + 4;
        *(vu0_q *)&head[4] = *giftag;
    }
    packet = (unsigned long *)(packet_write_ptr + 4);
    packet_write_ptr = (u32 *)packet;
    packet[0] = hud_texture_tex0(texture);
    packet[1] = 0x15C;
    packet[2] = (s32)colors->unk_00;
    packet[3] = 0;
    packet[4] = (unsigned long)(((s32)(corner0.x) * 16 + screen_offset_x - 8) | ((long)((s32)(corner0.y) * 16 + screen_offset_y - 8) << 16)) | (0xFFFFF0UL << 32);
    packet[5] = (s32)colors->c1;
    packet[6] = tex_width << 4;
    packet[7] = (unsigned long)(((s32)(corner1.x) * 16 + screen_offset_x - 8) | ((long)((s32)(corner1.y) * 16 + screen_offset_y - 8) << 16)) | (0xFFFFF0UL << 32);
    packet[8] = (s32)colors->c2;
    packet[9] = tex_height << 20;
    packet[10] = (unsigned long)(((s32)(corner2.x) * 16 + screen_offset_x - 8) | ((long)((s32)(corner2.y) * 16 + screen_offset_y - 8) << 16)) | (0xFFFFF0UL << 32);
    packet[11] = (s32)colors->c3;
    packet[12] = (tex_height << 20) + (tex_width << 4);
    packet[13] = (unsigned long)(((s32)(corner3.x) * 16 + screen_offset_x - 8) | ((long)((s32)(corner3.y) * 16 + screen_offset_y - 8) << 16)) | (0xFFFFF0UL << 32);
    packet_write_ptr += 0x1C;
}
/* localdecomp:end func_00397680 */
