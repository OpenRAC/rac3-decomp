#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_get_joint_matrices.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void patch_moby_gifs(void);
extern void patch_moby_gifs();
extern void moby_get_joint_matrices();
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C3398);

/* localdecomp:start func_003C33A0 */
typedef struct { f32 x, y, z, w; } V4_3BDAC8;
typedef struct { f32 m[12]; V4_3BDAC8 v; } JointMatrix;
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
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(V4_3BDAC8 *)&o[i].v));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V4_3BDAC8 *)(moby + 0x10)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_3BDAC8 *)&o[i].v) : "j"(x));
    }

}
/* localdecomp:end func_003C33A0 */

/* localdecomp:start func_003C3478 */
extern int packet_write_ptr;
__asm__(".extern D_001DA050_003C3478, 16");
extern int moby_dma_reserved_tag;
__asm__(".extern D_001DA490_003C3478, 16");
extern s32 vram_alloc_ptr;
__asm__(".extern D_001D4BB0_003C3478, 4");
extern void upload_used_moby_textures();
extern void packet_add_texflush_tex0();
/* Builds a side segment of the DMA chain from `upload_used_moby_textures` and `packet_add_texflush_tex0`, links it in at
   the slot reserved at `moby_dma_reserved_tag` and lets the chain carry on afterwards. */
void dma_link_texture_side_chain(void) {
    u32 *skip_tag, *t;
    u32 next_tag;
    next_tag = 0x20000000;
    t = ((u32 *)packet_write_ptr);
    skip_tag = t;
    t += 4;
    packet_write_ptr = (int)t;
    ((u32 *)moby_dma_reserved_tag)[0] = next_tag;
    ((u32 *)moby_dma_reserved_tag)[1] = packet_write_ptr;
    ((u32 *)moby_dma_reserved_tag)[2] = 0;
    ((u32 *)moby_dma_reserved_tag)[3] = 0;
    upload_used_moby_textures(vram_alloc_ptr);
    packet_add_texflush_tex0();
    ((u32 *)packet_write_ptr)[0] = next_tag;
    ((u32 *)packet_write_ptr)[1] = moby_dma_reserved_tag + 0x10;
    ((u32 *)packet_write_ptr)[2] = 0;
    ((u32 *)packet_write_ptr)[3] = 0;
    packet_write_ptr = (int)(((u32 *)packet_write_ptr) + 4);
    skip_tag[0] = next_tag;
    skip_tag[1] = packet_write_ptr;
    skip_tag[2] = 0;
    skip_tag[3] = 0;
}
/* localdecomp:end func_003C3478 */

/* localdecomp:start func_003C3568 */
typedef struct { s16 a; s16 b; } MobyTexAddressPair;
typedef struct { u8 c[0xC]; s32 fC; } MobyMeshEntry;
typedef struct { u8 p0[0x20]; MobyMeshEntry *f20; } MobyClassMeshes;
extern s32 moby_tex_patch_classes[];
extern MobyClassMeshes *moby_class_defs[];
extern MobyTexAddressPair moby_tex_address_pairs[];
/* For each class listed in `moby_tex_patch_classes`, rewrites the low 14 bits of two words in each 0x40-byte
   record of its model data from the `moby_tex_address_pairs` pairs; probably relocating texture addresses. */
void patch_moby_gifs(void) {
    s32 *class_slot;
    MobyMeshEntry *entry;
    u8 *tex_index;
    u8 *record;
    MobyTexAddressPair *address;
    for (class_slot = moby_tex_patch_classes; *class_slot >= 0; class_slot++) {
        entry = moby_class_defs[*class_slot]->f20;
        for (;;) {
            record = (u8 *)(entry->fC & 0x7FFFFFFF);
            tex_index = entry->c;
            if (*tex_index != 0xFF) {
                do {
                    address = &moby_tex_address_pairs[*tex_index];
                    if (address->a != 0) { *(u32 *)(record + 0x30) = (*(u32 *)(record + 0x30) & 0xFFFFC000) | address->a; }
                    if (address->b != 0) { *(u32 *)(record + 0x40) = (*(u32 *)(record + 0x40) & 0xFFFFC000) | address->b; }
                    tex_index++;
                    record += 0x40;
                } while (*tex_index != 0xFF);
            }
            if (entry->fC < 0) break;
            entry++;
        }
    }
}
/* localdecomp:end func_003C3568 */

/* localdecomp:start func_003C3640 */
extern int moby_dma_setup_slot;
__asm__(".extern D_001DA4E4_003C3640, 16");
extern s32 D_001DA4E0;
__asm__(".extern D_001DA4E0, 16");
extern s32 packet_hard_limit;
__asm__(".extern D_001D9D34_003C3640, 4");
extern s32 packet_hard_reserve;
__asm__(".extern D_001D5BA8_003C3640, 16");
extern void build_moby_shadow_shapes();
extern void draw_shadows();
/* Fills the slot reserved at `moby_dma_setup_slot`: with an empty end tag when D_001DA4E0 is 0, otherwise
   with a side segment built by `build_moby_shadow_shapes` and `draw_shadows` that is linked into the DMA
   chain. */
void configure_graphics_setup_dma_chain(void) {
    u32 *skip_tag, *t;
    u32 next_tag;
    if (D_001DA4E0 == 0) {
        ((u32 *)moby_dma_setup_slot)[0] = 0x10000000;
        ((u32 *)moby_dma_setup_slot)[1] = 0;
        ((u32 *)moby_dma_setup_slot)[2] = 0;
        ((u32 *)moby_dma_setup_slot)[3] = 0;
    } else {
        next_tag = 0x20000000;
        t = ((u32 *)packet_write_ptr);
        skip_tag = t;
        t += 4;
        packet_write_ptr = (int)t;
        ((u32 *)moby_dma_setup_slot)[0] = next_tag;
        ((u32 *)moby_dma_setup_slot)[1] = packet_write_ptr;
        ((u32 *)moby_dma_setup_slot)[2] = 0;
        ((u32 *)moby_dma_setup_slot)[3] = 0;
        build_moby_shadow_shapes(packet_hard_limit, packet_hard_reserve);
        draw_shadows(packet_hard_limit);
        ((u32 *)packet_write_ptr)[0] = next_tag;
        ((u32 *)packet_write_ptr)[1] = moby_dma_setup_slot + 0x10;
        ((u32 *)packet_write_ptr)[2] = 0;
        ((u32 *)packet_write_ptr)[3] = 0;
        packet_write_ptr = (int)(((u32 *)packet_write_ptr) + 4);
        skip_tag[0] = next_tag;
        skip_tag[1] = packet_write_ptr;
        skip_tag[2] = 0;
        skip_tag[3] = 0;
    }
}
/* localdecomp:end func_003C3640 */
