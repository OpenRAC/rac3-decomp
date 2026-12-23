#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_upload_palettes.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3C3280.c's earlier functions (tools/port_from_us.py) */
typedef struct { f32 x, y, z, w; } JointTranslation;
typedef struct { f32 m[12]; JointTranslation v; } JointMatrix;
typedef int Q_3BDAC8 __attribute__((mode(TI)));
extern void moby_pose_chain();
extern void vec_scale(f32 *, void *, f32);
extern void mat4_from_mat3();
extern void mat4_multiply();
extern int packet_write_ptr;
extern int moby_dma_reserved_tag;
extern s32 vram_alloc_ptr;
extern void upload_used_moby_textures();
extern void packet_add_texflush_tex0();
typedef struct { s16 a; s16 b; } MobyTexAddressPair;
typedef struct { u8 c[0xC]; s32 fC; } MobyMeshEntry;
typedef struct { u8 p0[0x20]; MobyMeshEntry *f20; } MobyClassMeshes;
extern s32 moby_tex_patch_classes[];
extern MobyClassMeshes *moby_class_defs[];
extern MobyTexAddressPair moby_tex_address_pairs[];
extern int moby_dma_setup_slot;
extern s32 D_001DA4E0;
extern s32 packet_hard_limit;
extern s32 packet_hard_reserve;
extern void build_moby_shadow_shapes();
extern void draw_shadows();

/* localdecomp:start func_003C3780 */
typedef struct { u8 pB_[0xB]; u8 bB; u8 pC[0x14]; s32 f20; } PaletteUploadClass;
typedef struct { u8 p0[0x24]; PaletteUploadClass *f24; } PaletteUploadMoby;
extern u8 *anim_texture_queue_end;
extern u8 anim_texture_queue[];
extern u8 palette_upload_gif_template[];
extern u8 gs_preset_gif_packet[];
extern void copy_qwords();
/* Writes the DMA packets for every queued object in the list from `anim_texture_queue` to `anim_texture_queue_end`,
   uploading one frame (the low 4 bits of the entry) of each of its class's animated textures;
   probably palettes, at 1 KB a frame. */
void moby_upload_palettes(void) {
    u32 *skip_tag;
    u8 *entry;
    if (anim_texture_queue_end == anim_texture_queue) return;
    skip_tag = (u32 *)packet_write_ptr;
    packet_write_ptr = (int)(skip_tag + 4);
    for (entry = anim_texture_queue; entry < anim_texture_queue_end; entry += 8) {
        u32 *patch = *(u32 **)entry;
        u32 packed = *(u32 *)(entry + 4);
        PaletteUploadMoby *object;
        PaletteUploadClass *class_data;
        s32 frame_count, texture_count, frame;
        s32 base;
        s32 i;
        patch[0] = 0x20000000;
        frame = packed & 0xF;
        object = (PaletteUploadMoby *)(packed & ~0xF);
        patch[1] = packet_write_ptr;
        patch[3] = 0x11000000;
        class_data = object->f24;
        texture_count = class_data->bB >> 4;
        frame_count = class_data->bB & 0xF;
        base = class_data->f20 - ((frame_count * texture_count) << 10) - 0x10;
        for (i = 0; i < texture_count; i++) {
            s16 h = ((s16 *)base)[i];
            copy_qwords(packet_write_ptr, palette_upload_gif_template, 0x70);
            ((s16 *)packet_write_ptr)[0x12] = h;
            ((u32 *)packet_write_ptr)[0x19] = base + (frame << 10) + 0x10 + ((i * frame_count) << 10);
            packet_write_ptr = packet_write_ptr + 0x70;
        }
        ((u32 *)packet_write_ptr)[0] = 0x30000003;
        ((u32 *)packet_write_ptr)[1] = (u32)gs_preset_gif_packet;
        ((u32 *)packet_write_ptr)[2] = 0;
        ((u32 *)packet_write_ptr)[3] = 0x50000003;
        packet_write_ptr = packet_write_ptr + 0x10;
        ((u32 *)packet_write_ptr)[0] = 0x20000000;
        ((u32 *)packet_write_ptr)[1] = (u32)(patch + 4);
        ((u32 *)packet_write_ptr)[2] = 0;
        ((u32 *)packet_write_ptr)[3] = 0;
        packet_write_ptr = packet_write_ptr + 0x10;
    }
    skip_tag[0] = 0x20000000;
    skip_tag[1] = packet_write_ptr;
    skip_tag[2] = 0;
    skip_tag[3] = 0;
}
/* localdecomp:end func_003C3780 */

/* localdecomp:start func_003C39A8 */
extern u8 D_00380250[];
extern s32 packet_soft_limit;
extern s32 packet_early_limit;
extern void flush_cache_syscall(s32);
extern void copy_qwords(u32 *, s32, s32);
extern void moby_anim_proc();
/* Flushes the data cache, copies 0x800 bytes from D_00380250 into scratchpad memory at
   0x70003800 and runs `moby_anim_proc`. */
void moby_anim_proc_run(void) {
    flush_cache_syscall(0);
    copy_qwords((u32 *)0x70003800, (s32)D_00380250, 0x800);
    moby_anim_proc(packet_soft_limit, packet_early_limit);
}
/* localdecomp:end func_003C39A8 */
