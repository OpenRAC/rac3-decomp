#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_clear_scratch_table.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void moby_draw_setup();
extern void moby_clear_scratch_table();
extern void moby_save_scratch_table(void);
extern void moby_restore_scratch_table(void);
/* --- end of declarations from other files --- */

/* declarations of 3C3280.c's earlier functions (tools/port_from_us.py) */
typedef struct { f32 x, y, z, w; } V4_3BDAC8;
typedef struct { f32 m[12]; V4_3BDAC8 v; } JointMatrix;
typedef int Q_3BDAC8 __attribute__((mode(TI)));
extern void moby_pose_chain();
extern void vec_scale(f32 *, void *, f32);
extern void mat4_from_mat3();
extern void mat4_multiply();
extern int packet_write_ptr_003C3478;
extern int moby_dma_reserved_tag_003C3478;
extern s32 vram_alloc_ptr_003C3478;
extern void upload_used_moby_textures();
extern void packet_add_texflush_tex0();
typedef struct { s16 a; s16 b; } MobyTexAddressPair;
typedef struct { u8 c[0xC]; s32 fC; } MobyMeshEntry;
typedef struct { u8 p0[0x20]; MobyMeshEntry *f20; } MobyClassMeshes;
extern s32 moby_tex_patch_classes[];
extern MobyClassMeshes *moby_class_defs[];
extern MobyTexAddressPair moby_tex_address_pairs[];
extern int moby_dma_setup_slot_003C3640;
extern s32 D_001DA4E0;
extern s32 packet_hard_limit;
extern s32 packet_hard_reserve;
extern void build_moby_shadow_shapes();
extern void draw_shadows();
typedef struct { u8 pB_[0xB]; u8 bB; u8 pC[0x14]; s32 f20; } T_3BDEA8;
typedef struct { u8 p0[0x24]; T_3BDEA8 *f24; } O_3BDEA8;
extern u8 *anim_texture_queue_end;
extern u8 anim_texture_queue[];
extern u8 palette_upload_gif_template[];
extern u8 gs_preset_gif_packet[];
extern void copy_qwords();
extern u8 D_00380250[];
extern s32 packet_soft_limit;
extern s32 packet_early_limit;
extern void flush_cache_syscall(s32);
extern void copy_qwords(u32 *, s32, s32);
extern void moby_anim_proc();

/* localdecomp:start func_003C39F0 */
extern void fill_words();
 
/* Fills 0x3C0 bytes of scratchpad memory at 0x70003A00 with the word 0x40000000 (2.0f). */
void moby_clear_scratch_table(void) {
    fill_words(0x70003A00, 0x40000000, 0x3C0);
}
/* localdecomp:end func_003C39F0 */

/* localdecomp:start func_003C3A18 */
extern void copy_qwords();
extern u8 moby_scratch_table_save[];
 
/* Saves the 0x3C0 bytes of scratchpad memory at 0x70003A00 to `moby_scratch_table_save`. */
void moby_save_scratch_table(void) {
    copy_qwords((s32)moby_scratch_table_save, 0x70003A00, 0x3C0);
}
/* localdecomp:end func_003C3A18 */

/* localdecomp:start func_003C3A48 */
extern void copy_qwords();
 extern u8 moby_scratch_table_save[];

/* Restores the 0x3C0 bytes of scratchpad memory at 0x70003A00 from `moby_scratch_table_save`. */
void moby_restore_scratch_table(void) {
    copy_qwords(0x70003A00, (s32)moby_scratch_table_save, 0x3C0);
}
/* localdecomp:end func_003C3A48 */

extern void vif0_send_chain(void *);
extern u8 anim_texture_queue[];
extern void packet_add_dma_ref();
extern void packet_set_gs_register(s32, unsigned long);
extern u8 D_00110790[];
extern u8 D_00100080[];
extern u16 D_00110780[];
extern s32 vu1_loaded_program_003C3A78;
extern s32 packet_write_ptr_003C3A78;
extern s32 packet_early_limit_003C3A78;
extern s32 packet_soft_limit_003C3A78;
extern s32 moby_dma_reserved_tag_003C3A78;
extern u8 *anim_texture_queue_end_003C3A78;
extern s32 D_001DA054_003C3A78;
extern s32 moby_packet_write_ptr_003C3A78;
extern s32 moby_dma_setup_slot_003C3A78;
/* localdecomp:start func_003C3A78 */
extern void vif0_send_chain_003C3A78(void *);
extern u8 anim_texture_queue_003C3A78[];
extern void packet_add_dma_ref_003C3A78();
extern void packet_set_gs_register_003C3A78(s32, unsigned long);
extern u8 D_00110790_003C3A78[];
extern u8 D_00100080_003C3A78[];
extern u16 D_00110780_003C3A78[];
extern s32 vu1_loaded_program_003C3A78_003C3A78;
extern s32 packet_write_ptr_003C3A78_003C3A78;
extern s32 packet_early_limit_003C3A78_003C3A78;
extern s32 packet_soft_limit_003C3A78_003C3A78;
extern s32 moby_dma_reserved_tag_003C3A78_003C3A78;
extern u8 *anim_texture_queue_end_003C3A78_003C3A78;
extern s32 D_001DA054_003C3A78_003C3A78;
extern s32 moby_packet_write_ptr_003C3A78_003C3A78;
extern s32 moby_dma_setup_slot_003C3A78_003C3A78;
__asm__(".extern D_001D9D1C_003C3A78_003C3A78, 16");
__asm__(".extern D_001DA050_003C3A78_003C3A78, 16");
__asm__(".extern D_001D9D38_003C3A78_003C3A78, 16");
__asm__(".extern D_001D9D30_003C3A78_003C3A78, 16");
__asm__(".extern D_001DA490_003C3A78_003C3A78, 16");
__asm__(".extern D_001DA530_003C3A78_003C3A78, 16");
__asm__(".extern D_001DA054_003C3A78_003C3A78, 16");
__asm__(".extern D_001DA498_003C3A78_003C3A78, 16");
__asm__(".extern D_001DA4E4_003C3A78_003C3A78, 16");
__asm__(".extern D_001D4BB4_003C3A78, 16");
__asm__(".extern D_001D4BB0_003C3A78, 16");
extern s32 vram_alloc_base;
extern s32 vram_alloc_ptr_003C3A78;

/* Starts a frame of moby drawing: sets the GS test register, reserves a slot in the DMA chain,
   empties the animated texture queue and resets the related buffer pointers. */
void moby_draw_setup(void) {
    s32 dma_cursor, buffer_end, texture_state, buffer_start;
    packet_add_dma_ref_003C3A78(D_00110790_003C3A78, D_00110780_003C3A78[0]);
    vu1_loaded_program_003C3A78_003C3A78 = 6;
    vif0_send_chain_003C3A78(D_00100080_003C3A78);
    packet_set_gs_register_003C3A78(0x47, 0x5360B);
    dma_cursor = packet_write_ptr_003C3A78_003C3A78;
    buffer_end = packet_early_limit_003C3A78_003C3A78;
    texture_state = vram_alloc_base;
    moby_dma_reserved_tag_003C3A78_003C3A78 = dma_cursor;
    buffer_start = packet_soft_limit_003C3A78_003C3A78;
    vram_alloc_ptr_003C3A78 = texture_state;
    dma_cursor += 0x10;
    packet_write_ptr_003C3A78_003C3A78 = dma_cursor;
    anim_texture_queue_end_003C3A78_003C3A78 = anim_texture_queue_003C3A78;
    D_001DA054_003C3A78_003C3A78 = buffer_end + 0xFFFF0000;
    moby_packet_write_ptr_003C3A78_003C3A78 = buffer_start;
    moby_dma_setup_slot_003C3A78_003C3A78 = 0;
}
/* localdecomp:end func_003C3A78 */
