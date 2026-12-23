#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_draw_list.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void moby_draw_finish();
extern void moby_draw_all(void);
extern void moby_draw_list(s32, s32);
extern void moby_draw_all();
extern int moby_array_last_class();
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
extern s32 vram_alloc_ptr;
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
extern void fill_words();
extern void copy_qwords();
extern u8 moby_scratch_table_save[];
extern void copy_qwords();
extern u8 moby_scratch_table_save[];
extern void vif0_send_chain(void *);
extern u8 anim_texture_queue[];
extern void packet_add_dma_ref();
extern void packet_set_gs_register(s32, unsigned long);
extern u8 D_00110790[];
extern u8 D_00100080[];
extern u16 D_00110780[];
extern s32 vu1_loaded_program;
extern s32 packet_write_ptr_003C3A78;
extern s32 packet_early_limit_003C3A78;
extern s32 packet_soft_limit_003C3A78;
extern s32 moby_dma_reserved_tag_003C3A78;
extern u8 *anim_texture_queue_end_003C3A78;
extern s32 D_001DA054_003C3A78;
extern s32 moby_packet_write_ptr_003C3A78;
extern s32 moby_dma_setup_slot_003C3A78;

/* localdecomp:start func_003C3B38 */
extern void *moby_packet_write_ptr_003C3B38;
extern void packet_set_gs_register(s32, unsigned long);
extern void flush_cache_syscall(s32);
extern void moby_restore_scratch_table(void);
extern void *moby_draw_submit(s32, void *, s32, s32);
extern void moby_save_scratch_table(void);
/* Draws count mobys starting at the given one through `moby_draw_submit`, restoring the scratchpad
   block before the call and saving it again afterwards. */
void moby_draw_list(s32 mobys, s32 count) {
    packet_set_gs_register(0x47, 0x5360B);
    flush_cache_syscall(0);
    moby_restore_scratch_table();
    moby_packet_write_ptr_003C3B38 = moby_draw_submit(mobys, moby_packet_write_ptr_003C3B38, count, 0);
    moby_save_scratch_table();
    moby_packet_write_ptr_003C3B38 = (u8 *)moby_packet_write_ptr_003C3B38 - 0x10;
}
/* localdecomp:end func_003C3B38 */

extern void dma_link_texture_side_chain(void);
extern void moby_anim_proc_run(void);
extern void configure_graphics_setup_dma_chain(void);
extern void moby_upload_palettes(void);
extern s32 moby_dma_setup_slot[];
extern u8 *anim_texture_queue_end;
extern u8 anim_texture_queue[];
/* localdecomp:start func_003C3BB8 */
/* Finishes a frame of moby drawing: links in the deferred DMA segments and, if any were queued,
   the animated texture uploads. */
void moby_draw_finish(void) {
    s32 pending;
    dma_link_texture_side_chain();
    moby_anim_proc_run();
    pending = moby_dma_setup_slot[0];
    if (pending != 0) {
        configure_graphics_setup_dma_chain();
    }
    pending = anim_texture_queue_end > anim_texture_queue;
    if (pending) {
        moby_upload_palettes();
    }
}
/* localdecomp:end func_003C3BB8 */

/* localdecomp:start func_003C3C18 */
extern void moby_clear_scratch_table();
extern void moby_draw_setup();
extern void moby_draw_finish();
s32 moby_draw_submit_003C3C18(s32, s32, s32, s32);      /* extern */
extern s32 moby_packet_write_ptr;
extern s32 moby_table_start;
extern s32 moby_draw_mode_request;

/* Draws the whole moby table for this frame: sets up, passes every moby to `moby_draw_submit` and
   finishes. A request flag in `moby_draw_mode_request` changes the draw mode from 1 to 3 for one frame. */
void moby_draw_all(void) {
    s32 mode;

    moby_draw_setup();
    moby_clear_scratch_table();
    mode = 1;
    if (moby_draw_mode_request != 0) {
        moby_draw_mode_request = 0;
        mode = 3;
    }
    moby_packet_write_ptr = moby_draw_submit_003C3C18(moby_table_start, moby_packet_write_ptr, -1, mode);
    moby_draw_finish();
}
/* localdecomp:end func_003C3C18 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C3C78);

/* localdecomp:start func_003C3C98 */
extern int moby_table_start;
extern int D_001DA4A4;
/* Walks the moby table reading each moby's class pointer and has no other effect; probably what
   is left of a debug report. Returns the last value read, or the table end address when the
   table is empty. */
int moby_array_last_class(void) {
    unsigned char *moby = (unsigned char *)(*(volatile int *)&moby_table_start);
    unsigned char *end = (unsigned char *)(*(volatile int *)&D_001DA4A4);
    int last_class = (int)end;

    if (moby != end) {
        do {
            last_class = *(int *)(moby + 0x24);
            moby += 0x100;
        } while (moby != end);
    }
    return last_class;
}
/* localdecomp:end func_003C3C98 */
