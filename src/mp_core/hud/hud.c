#include "common.h"
#include "structs/mp_core_records.h"
#include "structs/mp_hud.h"
#include "structs/vector.h"
#include "structs/globals_gameplay.h"
#include "structs/sprite.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
typedef unsigned int U128_0038E7E8 __attribute__((mode(TI)));
extern U128_0038E7E8 mp_font_print_tag;
/* --- end of declarations from other files --- */

/* localdecomp:start mp_hud_texture_tex0 */
extern s32 mp_effect_upload_count;
extern s32 mp_texture_cursor;
extern HudFrame *mp_hud_frame_refs_00284D30;
extern struct MpHudImages *mp_hud_images_00284D30;
extern struct MpHudImages *mp_hud_palettes_00284D30;
extern s32 mp_draw_frame_base[];
extern struct MpEffectUploads mp_effect_uploads[];
/*
 * Return TEX0 for a HUD frame index. Allocate missing palette and image blocks and queue their
 * uploads in a single entry.
 */
unsigned long mp_hud_texture_tex0(s32 index) {
    HudFrame *reference = (HudFrame *)((index << 2) + (s32)mp_hud_frame_refs_00284D30);
    struct MpHudImages *clut = &mp_hud_palettes_00284D30[reference->palette];
    struct MpHudImages *image = &mp_hud_images_00284D30[reference->image];
    s32 added = 0;
    s32 bufferWidth;
    s32 format;
    unsigned long tex0, paletteBits;

    if (!clut->address_4 || !image->address_4) {
        struct MpEffectUploads *upload = &mp_effect_uploads[mp_effect_upload_count];
        upload->clut = clut->address;
        upload->zero = 0;
        /* Seed both destinations with the spare block before patching missing pages. */
        upload->clut_address = 0x3FF0;
        mp_effect_uploads[mp_effect_upload_count].image = clut->address;
        upload->width_log2 = 5;
        upload->height_log2 = 5;
        upload->address = 0x3FF0;
    }
    if (!clut->address_4) {
        s32 top = mp_texture_cursor;
        clut->address_4 = top >> 8;
        mp_texture_cursor = top + 0x400;
        if (mp_effect_upload_count < 64) {
            struct MpEffectUploads *upload = &mp_effect_uploads[mp_effect_upload_count];
            upload->clut = clut->address;
            upload->zero = 0;
            upload->clut_address = clut->address_4;
            added = 1;
        }
    }
    if (!image->address_4) {
        s32 top = mp_texture_cursor;
        u8 maxDimensionLog2;
        image->address_4 = top >> 8;
        maxDimensionLog2 = image->height_log2 < image->width_log2 ? image->width_log2 : image->height_log2;
        mp_texture_cursor = top + (1 << (maxDimensionLog2 * 2));
        if (mp_effect_upload_count < 64) {
            struct MpEffectUploads *upload = &mp_effect_uploads[mp_effect_upload_count];
            mp_effect_uploads[mp_effect_upload_count].image = image->address;
            upload->width_log2 = image->width_log2;
            upload->height_log2 = image->height_log2;
            upload->address = image->address_4;
            added = 1;
        }
    }
    if (added) mp_effect_upload_count++;
    bufferWidth = image->width_log2 - 6;
    if (bufferWidth < 0) bufferWidth = 0;
    bufferWidth = 1 << bufferWidth;
    format = image->address_4 < (mp_draw_frame_base[0] >> 8) ? 27 : 19;
    tex0 = image->address_4 | ((unsigned long)bufferWidth << 14) |
        ((unsigned long)format << 20) | ((unsigned long)image->width_log2 << 26) |
        ((unsigned long)image->height_log2 << 30);
    paletteBits = ((unsigned long)clut->address_4 << 37) | (0x8000UL << 19);
    return tex0 | paletteBits | ((unsigned long)-1 << 63);
}
/* localdecomp:end mp_hud_texture_tex0 */

LINKER_REMNANT("asm/mp_core/remnants", func_00284F58);
/* localdecomp:start mp_draw_hud_sprite_shaded */
#include "vu0.h"
/* Port of frontbin's `hud_draw_sprite_rotated` (a rotated, vertex-coloured sprite of texture tex into the
 * GIF packet at D_002446A8). */
extern struct MpScreenWidth mp_screen_width __attribute__((section(".sdata")));
extern HudFrame *mp_hud_frame_refs;
extern struct MpHudImages *mp_hud_images;
extern u32 *mp_packet_cursor;
extern vu0_q mp_shaded_hud_sprite_tag[];
extern unsigned long mp_hud_texture_tex0(s32 index);
extern f32 func_00280498(f32);
extern f32 func_002804B0(f32);

/*
 * Draw texture index with four corner colours. Rotate the half-width and half-height axes by angle
 * about x and y.
 */
void mp_draw_hud_sprite_shaded(s32 index, const SpriteVertexColors *colours, f32 x, f32 y, f32 halfWidth, f32 halfHeight, f32 angle) {
    Vec4f vertical, horizontal, centre, p0, p1, p2, p3;
    unsigned long *packet;
    HudFrame *reference = (HudFrame *)((index << 2) + (s32)mp_hud_frame_refs);
    struct MpHudImages *image = mp_hud_images + reference->image;
    s32 textureWidth = 1 << image->width_log2;
    s32 textureHeight = 1 << image->height_log2;
    centre.x = x;
    centre.y = y;
    vertical.x = halfHeight * func_002804B0(angle);
    vertical.y = halfHeight * func_00280498(angle);
    horizontal.x = -halfWidth * func_00280498(angle);
    horizontal.y = halfWidth * func_002804B0(angle);
    vec_add_ba(&p3, &centre, &vertical);
    vec_sub_ba(&p3, &p3, &horizontal);
    vec_add_ab(&p2, &centre, &vertical);
    vec_add_ba(&p2, &p2, &horizontal);
    vec_sub_ab(&p1, &centre, &vertical);
    vec_sub_ba(&p1, &p1, &horizontal);
    vec_sub_ab(&p0, &centre, &vertical);
    vec_add_ab(&p0, &p0, &horizontal);
    mp_packet_cursor[0] = 0x10000008;
    mp_packet_cursor[1] = 0;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = 0x50000008;
    {
        struct MpPacketCursor *tag = mp_packet_cursor;
        vu0_q *gifTag = mp_shaded_hud_sprite_tag;
        mp_packet_cursor = &tag->mp_font_print_tag;
        *(vu0_q *)&tag->mp_font_print_tag = *gifTag;
    }
    packet = (unsigned long *)(mp_packet_cursor + 4);
    mp_packet_cursor = (u32 *)packet;
    packet[0] = mp_hud_texture_tex0(index);
    packet[1] = 0x15C;
    packet[2] = (s32)colours->unk_00;
    packet[3] = 0;
    packet[4] = (unsigned long)(((s32)(p0.x) * 16 + mp_screen_width.left - 8) | ((long)((s32)(p0.y) * 16 + mp_screen_width.top - 8) << 16)) | (0xFFFFF0UL << 32);
    packet[5] = (s32)colours->c1;
    packet[6] = textureWidth << 4;
    packet[7] = (unsigned long)(((s32)(p1.x) * 16 + mp_screen_width.left - 8) | ((long)((s32)(p1.y) * 16 + mp_screen_width.top - 8) << 16)) | (0xFFFFF0UL << 32);
    packet[8] = (s32)colours->c2;
    packet[9] = textureHeight << 20;
    packet[10] = (unsigned long)(((s32)(p2.x) * 16 + mp_screen_width.left - 8) | ((long)((s32)(p2.y) * 16 + mp_screen_width.top - 8) << 16)) | (0xFFFFF0UL << 32);
    packet[11] = (s32)colours->c3;
    packet[12] = (textureHeight << 20) + (textureWidth << 4);
    packet[13] = (unsigned long)(((s32)(p3.x) * 16 + mp_screen_width.left - 8) | ((long)((s32)(p3.y) * 16 + mp_screen_width.top - 8) << 16)) | (0xFFFFF0UL << 32);
    mp_packet_cursor += 0x1C;
}
/* localdecomp:end mp_draw_hud_sprite_shaded */
/* localdecomp:start mp_draw_hud_quad_turned */
extern s32 mp_hud_depth;

/*
 * Draw the supplied tex0 over the given texture dimensions. Rotate a quad of the given half
 * extents around x and y at the current HUD depth.
 */
void mp_draw_hud_quad_turned(s32 textureWidth, s32 textureHeight, unsigned long tex0, f32 x, f32 y, f32 halfWidth, f32 halfHeight, f32 angle) {
    Vec4f vertical, horizontal, centre, p0, p1, p2, p3;
    unsigned long *packet;
    centre.x = x;
    centre.y = y;
    vertical.x = halfHeight * func_002804B0(angle);
    vertical.y = halfHeight * func_00280498(angle);
    horizontal.x = -halfWidth * func_00280498(angle);
    horizontal.y = halfWidth * func_002804B0(angle);
    vec_add_ba(&p0, &centre, &vertical);
    vec_sub_ba(&p0, &p0, &horizontal);
    vec_add_ba(&p1, &centre, &vertical);
    vec_add_ba(&p1, &p1, &horizontal);
    vec_sub_ab(&p2, &centre, &vertical);
    vec_sub_ba(&p2, &p2, &horizontal);
    vec_sub_ab(&p3, &centre, &vertical);
    vec_add_ab(&p3, &p3, &horizontal);
    mp_packet_cursor[0] = 0x10000007;
    mp_packet_cursor[1] = 0;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = 0x50000007;
    packet = (unsigned long *)(mp_packet_cursor + 4);
    mp_packet_cursor = (u32 *)packet;
    packet[0] = 0xB400000000008001UL;
    packet[1] = 0x53535353106UL;
    packet[2] = tex0;
    packet[3] = 0x154;
    packet[4] = 0x807F7F7F;
    packet[5] = textureWidth << 4;
    packet[6] = (unsigned long)(((s32)p0.x + mp_screen_width.left - 8) | ((long)((s32)p0.y + mp_screen_width.top - 8) << 16)) | ((long)mp_hud_depth << 32);
    packet[7] = (textureHeight << 20) + (textureWidth << 4);
    packet[8] = (unsigned long)(((s32)p1.x + mp_screen_width.left - 8) | ((long)((s32)p1.y + mp_screen_width.top - 8) << 16)) | ((long)mp_hud_depth << 32);
    packet[9] = 0;
    packet[10] = (unsigned long)(((s32)p2.x + mp_screen_width.left - 8) | ((long)((s32)p2.y + mp_screen_width.top - 8) << 16)) | ((long)mp_hud_depth << 32);
    packet[11] = textureHeight << 20;
    packet[12] = (unsigned long)(((s32)p3.x + mp_screen_width.left - 8) | ((long)((s32)p3.y + mp_screen_width.top - 8) << 16)) | ((long)mp_hud_depth << 32);
    packet[13] = 0;
    mp_packet_cursor += 0x1C;
}
/* localdecomp:end mp_draw_hud_quad_turned */
