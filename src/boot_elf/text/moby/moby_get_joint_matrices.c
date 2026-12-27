#include "common.h"
#include "structs/gs_packets.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_get_joint_matrices.h"
#include "structs/boot_elf_records.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_moby.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void patch_moby_gifs(void);
extern void patch_moby_gifs();
extern void moby_get_joint_matrices();
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C3398);

/* localdecomp:start func_003C33A0 */
extern void moby_pose_chain();
extern void vec_scale(f32 *, void *, f32);
extern void mat4_from_mat3();
extern void mat4_multiply();
/* Writes the world-space matrices of count of the moby's joints to out, applying the moby's
   scale, rotation and position. */
void moby_get_joint_matrices(struct Moby *moby, s32 count, s32 joints, u8 *out) {
    f32 buf[16];
    f32 scale;
    u8 *p, *q;
    s32 i;
    JointMatrix *o;
    vu0_q x, y;
    scale = moby->scale * 0.0009765625f;
    mat4_from_mat3(buf, moby->matrix);
    moby_pose_chain(moby, count, joints, out);
    o = (JointMatrix *)out;
    for (i = 0; i < count; i++) {
        mat4_multiply(&o[i], buf, &o[i]);
        vec_scale((f32 *)&o[i].v, &o[i].v, scale);
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(Vec4f *)&o[i].v));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(Vec4f *)&moby->position));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(*(Vec4f *)&o[i].v) : "j"(x));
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
    struct DmaLinkTextureSkipTag *skip_tag;
    u32 *t;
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
    ((u32 *)skip_tag)[0] = next_tag;
    skip_tag->packet_write = packet_write_ptr;
    skip_tag->unk_08 = 0;
    skip_tag->unk_0C = 0;
}
/* localdecomp:end func_003C3478 */

/* localdecomp:start func_003C3568 */
extern s32 moby_tex_patch_classes[];
extern struct MobyClassDefs *moby_class_defs[];
extern struct MobyTexAddressPairs moby_tex_address_pairs[];
/* For each class listed in `moby_tex_patch_classes`, rewrites the low 14 bits of two words in each 0x40-byte
   record of its model data from the `moby_tex_address_pairs` pairs; probably relocating texture addresses. */
void patch_moby_gifs(void) {
    s32 *class_slot;
    MobyMeshEntry *entry;
    u8 *tex_index;
    struct PatchMobyGifsRecord *record;
    struct MobyTexAddressPairs *address;
    for (class_slot = moby_tex_patch_classes; *class_slot >= 0; class_slot++) {
        entry = moby_class_defs[*class_slot]->unk_20;
        for (;;) {
            record = (struct PatchMobyGifsRecord *)(entry->unk_0C & 0x7FFFFFFF);
            tex_index = entry->c;
            if (*tex_index != 0xFF) {
                do {
                    address = &moby_tex_address_pairs[*tex_index];
                    if (address->unk_00 != 0) { record->unk_30 = (record->unk_30 & 0xFFFFC000) | address->unk_00; }
                    if (address->unk_02 != 0) { record->unk_40 = (record->unk_40 & 0xFFFFC000) | address->unk_02; }
                    tex_index++;
                    record = (struct PatchMobyGifsRecord *)&record->unk_40;
                } while (*tex_index != 0xFF);
            }
            if (entry->unk_0C < 0) break;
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
    struct ConfigureGraphicsSetupSkipTag *skip_tag;
    u32 *t;
    u32 next_tag;
    if (D_001DA4E0 == 0) {
        ((u32 *)moby_dma_setup_slot)[0] = 0x10000000;
        ((u32 *)moby_dma_setup_slot)[1] = 0;
        ((u32 *)moby_dma_setup_slot)[2] = 0;
        ((struct DmaPacketStart *) moby_dma_setup_slot)->vif_code_1 = 0;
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
        ((u32 *)skip_tag)[0] = next_tag;
        skip_tag->packet_write = packet_write_ptr;
        skip_tag->unk_08 = 0;
        skip_tag->unk_0C = 0;
    }
}
/* localdecomp:end func_003C3640 */
