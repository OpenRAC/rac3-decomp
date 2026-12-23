#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_get_joint_matrices.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void patch_moby_gifs(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void patch_moby_gifs();
extern void moby_get_joint_matrices();
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003C2FE0);

/* localdecomp:start func_003C2FE8 */
typedef struct { f32 x, y, z, w; } JointTranslation;
typedef struct { f32 m[12]; JointTranslation v; } JointMatrix;
typedef int Q_3BDAC8 __attribute__((mode(TI)));
extern void moby_pose_chain();
extern void vec_scale(f32 *, void *, f32);
extern void mat4_from_mat3();
extern void mat4_multiply();
/* Writes the world-space matrices of count of the moby's joints to out, applying the moby's
   scale, rotation and position. */
void moby_get_joint_matrices(u8 *moby, s32 count, s32 joints, u8 *out) {
    f32 buf[16];
    f32 scale;
    u8 *p, *q;
    s32 i;
    JointMatrix *o;
    Q_3BDAC8 x, y;
    scale = *(f32 *)(moby + 0x2C) * 0.0009765625f;
    mat4_from_mat3(buf, moby + 0xC0);
    moby_pose_chain(moby, count, joints, out);
    o = (JointMatrix *)out;
    for (i = 0; i < count; i++) {
        mat4_multiply(&o[i], buf, &o[i]);
        vec_scale((f32 *)&o[i].v, &o[i].v, scale);
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(JointTranslation *)&o[i].v));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(JointTranslation *)(moby + 0x10)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(*(JointTranslation *)&o[i].v) : "j"(x));
    }

}
/* localdecomp:end func_003C2FE8 */

/* localdecomp:start func_003C30C0 */
extern int front_dma_cursor;
__asm__(".extern D_001DA050_003C30C0, 16");
extern int moby_texture_link_slot;
__asm__(".extern D_001DA490_003C30C0, 16");
extern s32 front_vram_next_free;
__asm__(".extern D_001D4BB0_003C30C0, 4");
extern void upload_used_moby_textures();
extern void packet_add_texflush_tex0();
/* Builds a side segment of the DMA chain from `upload_used_moby_textures` and `packet_add_texflush_tex0`, links it in at
   the slot reserved at `moby_texture_link_slot` and lets the chain carry on afterwards. */
void dma_link_texture_side_chain(void) {
    u32 *skip_tag, *cursor;
    u32 next_tag;
    next_tag = 0x20000000;
    cursor = ((u32 *)front_dma_cursor);
    skip_tag = cursor;
    cursor += 4;
    front_dma_cursor = (int)cursor;
    ((u32 *)moby_texture_link_slot)[0] = next_tag;
    ((u32 *)moby_texture_link_slot)[1] = front_dma_cursor;
    ((u32 *)moby_texture_link_slot)[2] = 0;
    ((u32 *)moby_texture_link_slot)[3] = 0;
    upload_used_moby_textures(front_vram_next_free);
    packet_add_texflush_tex0();
    ((u32 *)front_dma_cursor)[0] = next_tag;
    ((u32 *)front_dma_cursor)[1] = moby_texture_link_slot + 0x10;
    ((u32 *)front_dma_cursor)[2] = 0;
    ((u32 *)front_dma_cursor)[3] = 0;
    front_dma_cursor = (int)(((u32 *)front_dma_cursor) + 4);
    skip_tag[0] = next_tag;
    skip_tag[1] = front_dma_cursor;
    skip_tag[2] = 0;
    skip_tag[3] = 0;
}
/* localdecomp:end func_003C30C0 */

/* localdecomp:start func_003C31B0 */
typedef struct { s16 a; s16 b; } MobyTexAddressPair;
typedef struct { u8 c[0xC]; s32 fC; } MobyMeshEntry;
typedef struct { u8 p0[0x20]; MobyMeshEntry *f20; } MobyClassMeshes;
extern s32 moby_gif_patch_classes[];
extern MobyClassMeshes *moby_class_table[];
extern MobyTexAddressPair moby_texture_address_pairs[];
/* For each class listed in `moby_gif_patch_classes`, rewrites the low 14 bits of two words in each 0x40-byte
   record of its model data from the `moby_texture_address_pairs` pairs; probably relocating texture addresses. */
void patch_moby_gifs(void) {
    s32 *class_slot;
    MobyMeshEntry *entry;
    u8 *tex_index;
    u8 *record;
    MobyTexAddressPair *tex_pair;
    for (class_slot = moby_gif_patch_classes; *class_slot >= 0; class_slot++) {
        entry = moby_class_table[*class_slot]->f20;
        for (;;) {
            record = (u8 *)(entry->fC & 0x7FFFFFFF);
            tex_index = entry->c;
            if (*tex_index != 0xFF) {
                do {
                    tex_pair = &moby_texture_address_pairs[*tex_index];
                    if (tex_pair->a != 0) { *(u32 *)(record + 0x30) = (*(u32 *)(record + 0x30) & 0xFFFFC000) | tex_pair->a; }
                    if (tex_pair->b != 0) { *(u32 *)(record + 0x40) = (*(u32 *)(record + 0x40) & 0xFFFFC000) | tex_pair->b; }
                    tex_index++;
                    record += 0x40;
                } while (*tex_index != 0xFF);
            }
            if (entry->fC < 0) break;
            entry++;
        }
    }
}
/* localdecomp:end func_003C31B0 */

/* localdecomp:start func_003C3288 */
extern int moby_shadow_tag_slot;
__asm__(".extern D_001DA4E4_003C3288, 16");
extern s32 moby_shadow_request_count;
__asm__(".extern D_001DA4E0, 16");
extern s32 packet_hard_limit;
__asm__(".extern D_001D9D34_003C3288, 4");
extern s32 packet_hard_limit_reserve;
__asm__(".extern D_001D5BA8_003C3288, 16");
extern void build_moby_shadow_shapes();
extern void draw_shadows();
/* Fills the slot reserved at `moby_shadow_tag_slot`: with an empty end tag when `moby_shadow_request_count` is 0, otherwise
   with a side segment built by `build_moby_shadow_shapes` and `draw_shadows` that is linked into the DMA
   chain. */
void configure_graphics_setup_dma_chain(void) {
    u32 *skip_tag, *cursor;
    u32 next_tag;
    if (moby_shadow_request_count == 0) {
        ((u32 *)moby_shadow_tag_slot)[0] = 0x10000000;
        ((u32 *)moby_shadow_tag_slot)[1] = 0;
        ((u32 *)moby_shadow_tag_slot)[2] = 0;
        ((u32 *)moby_shadow_tag_slot)[3] = 0;
    } else {
        next_tag = 0x20000000;
        cursor = ((u32 *)front_dma_cursor);
        skip_tag = cursor;
        cursor += 4;
        front_dma_cursor = (int)cursor;
        ((u32 *)moby_shadow_tag_slot)[0] = next_tag;
        ((u32 *)moby_shadow_tag_slot)[1] = front_dma_cursor;
        ((u32 *)moby_shadow_tag_slot)[2] = 0;
        ((u32 *)moby_shadow_tag_slot)[3] = 0;
        build_moby_shadow_shapes(packet_hard_limit, packet_hard_limit_reserve);
        draw_shadows(packet_hard_limit);
        ((u32 *)front_dma_cursor)[0] = next_tag;
        ((u32 *)front_dma_cursor)[1] = moby_shadow_tag_slot + 0x10;
        ((u32 *)front_dma_cursor)[2] = 0;
        ((u32 *)front_dma_cursor)[3] = 0;
        front_dma_cursor = (int)(((u32 *)front_dma_cursor) + 4);
        skip_tag[0] = next_tag;
        skip_tag[1] = front_dma_cursor;
        skip_tag[2] = 0;
        skip_tag[3] = 0;
    }
}
/* localdecomp:end func_003C3288 */
