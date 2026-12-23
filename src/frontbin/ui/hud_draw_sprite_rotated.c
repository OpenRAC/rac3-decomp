#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_draw_sprite_rotated.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void gs_upload_image(s32, s32, s32, s32, s32, s32);
extern void hud_ammo_widget_update();
typedef struct { s16 a; s16 b; } HudTexPair;


typedef struct { u32 w0; u16 h4; u8 b6; u8 b7; } HudImageEntry;
extern HudTexPair *hud_frame_refs;
extern HudImageEntry *hud_image_pages;
typedef int Q_392A40 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } HudSpriteVector;
extern u32 *front_dma_cursor;
extern unsigned long hud_texture_tex0();
extern s32 front_screen_offset_x;
extern s32 front_screen_offset_y;
extern Q_392A40 front_hud_sprite_giftag[];
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
/* localdecomp:start func_003972A0 */
#include "structs/sprite.h"
/* Draws a whole HUD texture as a quad centered on (x, y) and rotated by ang radians, with a
   color per corner. h is the half-size along the direction of the angle and w the half-size
   across it. */
void hud_draw_sprite_rotated(s32 texture, f32 x, f32 y, f32 w, f32 h, const SpriteVertexColors *colors, f32 angle) {
    HudSpriteVector half_along, half_across, center, corner0, corner1, corner2, corner3;
    unsigned long *packet;
    HudTexPair *pair = (HudTexPair *)((texture << 2) + (s32)hud_frame_refs);
    HudImageEntry *image = hud_image_pages + pair->b;
    s32 tex_width = 1 << image->b6;
    s32 tex_height = 1 << image->b7;
    center.x = x;
    center.y = y;
    half_along.x = h * fast_sin(angle);
    half_along.y = h * fast_cos(angle);
    half_across.x = -w * fast_cos(angle);
    half_across.y = w * fast_sin(angle);
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(va));
    }
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner3));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(va));
    }
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(va));
    }
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner2));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(va));
    }
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(va));
    }
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner1));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(va));
    }
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(va));
    }
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner0));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(va));
    }
    front_dma_cursor[0] = 0x10000008;
    front_dma_cursor[1] = 0;
    front_dma_cursor[2] = 0;
    front_dma_cursor[3] = 0x50000008;
    {
        u32 *head = front_dma_cursor;
        Q_392A40 *giftag = front_hud_sprite_giftag;
        front_dma_cursor = head + 4;
        *(Q_392A40 *)(head + 4) = *giftag;
    }
    packet = (unsigned long *)(front_dma_cursor + 4);
    front_dma_cursor = (u32 *)packet;
    packet[0] = hud_texture_tex0(texture);
    packet[1] = 0x15C;
    packet[2] = (s32)colors->c0;
    packet[3] = 0;
    packet[4] = (unsigned long)(((s32)(corner0.x) * 16 + front_screen_offset_x - 8) | ((long)((s32)(corner0.y) * 16 + front_screen_offset_y - 8) << 16)) | (0xFFFFF0UL << 32);
    packet[5] = (s32)colors->c1;
    packet[6] = tex_width << 4;
    packet[7] = (unsigned long)(((s32)(corner1.x) * 16 + front_screen_offset_x - 8) | ((long)((s32)(corner1.y) * 16 + front_screen_offset_y - 8) << 16)) | (0xFFFFF0UL << 32);
    packet[8] = (s32)colors->c2;
    packet[9] = tex_height << 20;
    packet[10] = (unsigned long)(((s32)(corner2.x) * 16 + front_screen_offset_x - 8) | ((long)((s32)(corner2.y) * 16 + front_screen_offset_y - 8) << 16)) | (0xFFFFF0UL << 32);
    packet[11] = (s32)colors->c3;
    packet[12] = (tex_height << 20) + (tex_width << 4);
    packet[13] = (unsigned long)(((s32)(corner3.x) * 16 + front_screen_offset_x - 8) | ((long)((s32)(corner3.y) * 16 + front_screen_offset_y - 8) << 16)) | (0xFFFFF0UL << 32);
    front_dma_cursor += 0x1C;
}
/* localdecomp:end func_003972A0 */
