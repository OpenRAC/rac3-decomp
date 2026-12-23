#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/math/matrix_to_euler.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void matrix_to_angles();
extern void matrix_to_angles(f32 *, f32 *);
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
extern void *moby_packet_write_ptr_003C3B38;
extern void packet_set_gs_register(s32, unsigned long);
extern void flush_cache_syscall(s32);
extern void moby_restore_scratch_table(void);
extern void *moby_draw_submit(s32, void *, s32, s32);
extern void moby_save_scratch_table(void);
extern void dma_link_texture_side_chain(void);
extern void moby_anim_proc_run(void);
extern void configure_graphics_setup_dma_chain(void);
extern void moby_upload_palettes(void);
extern s32 moby_dma_setup_slot[];
extern u8 *anim_texture_queue_end;
extern u8 anim_texture_queue[];
extern void moby_clear_scratch_table();
extern void moby_draw_setup();
extern void moby_draw_finish();
s32 moby_draw_submit_003C3C18(s32, s32, s32, s32);
extern s32 moby_packet_write_ptr;
extern s32 moby_table_start;
extern s32 moby_draw_mode_request;
extern int moby_table_start;
extern int D_001DA4A4;
typedef struct { u8 p10[0x10]; u8 n; u8 f11; } MobyAnimSeq;
typedef struct { u8 p0[0x48]; MobyAnimSeq *e[1]; } MobyAnimClass;
typedef struct {
    u8 p0[0x24]; MobyAnimClass *f24; u8 p28[0x18];
    u8 f40; u8 f41; u8 f42; u8 f43; s32 f44; f32 f48; f32 f4C; u8 p50[8]; f32 *f58; u8 p5c[4]; u8 f60; u8 p61[0xB]; u8 f6C;
} MobyAnimState;
extern void moby_anim_keys();
extern f32 fast_cos(f32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BE7F0;
extern V_3BE7F0 collision_hit_position;
s32 coll_line(V_3BE7F0 *, V_3BE7F0 *, s32, s32, s32);
typedef int Q_3BE860 __attribute__((mode(TI)));
extern V_3BE7F0 hero_gravity_center;
extern void gravity_direction();
extern s32 surface_height_hook_active;
extern s32 flat_surface_enabled;
extern f32 flat_surface_height;
extern f32 flat_surface_radius;
extern f32 flat_surface_center[];
extern s32 func_00381C60();
extern f32 vec_distance_xy();
extern void quat_multiply();
extern void quat_from_axis_rotation(void *, s32, f32);
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vector_003BEB58;
extern f32 lerp(f32, f32, f32);
typedef struct { s32 v[3]; } AxisTriple;
extern AxisTriple quat_next_axis_table;
extern void mat4_from_mat3(void *, void *);
extern void matrix_to_quaternion(void *, void *);
extern void copy_matrix_rows3(void *, void *);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void vec_scale(f32 *, void *, f32);

/* localdecomp:start func_003C4C60 */
#include "vu0.h"
extern f32 vec_length_xy(f32 *);
extern f32 fast_atan2(f32, f32);
/* Extracts the three Euler angles of the matrix p into out: yaw and pitch from the first row,
   then roll from the second row with the other two removed. */
void matrix_to_angles(f32 *matrix, f32 *angles) {
    f32 a, b, c, s, x, y, z, r;
    angles[1] = fast_atan2(vec_length_xy(matrix), -matrix[2]);
    angles[2] = fast_atan2(matrix[0], matrix[1]);
    if (__builtin_fabsf(angles[2]) > 1e-5f) {
        c = fast_cos(-angles[2]);
        s = fast_sin(-angles[2]);
        x = c * matrix[4] - s * matrix[5];
        y = s * matrix[4] + c * matrix[5];
    } else {
        x = matrix[4];
        y = matrix[5];
    }
    if (__builtin_fabsf(angles[1]) > 1e-5f) {
        c = fast_cos(-angles[1]);
        s = fast_sin(-angles[1]);
        z = -s * x + c * matrix[6];
        x = c * x + s * matrix[6];
    } else {
        z = matrix[6];
    }
    {
        f32 q;
        q = sqrt_asm(x * x + y * y);
        r = fast_atan2(q, z);
    }
    angles[0] = r;
    if (y < 0.0f) {
        if (r < 0.0f) angles[0] = -3.14159274f - r;
        else angles[0] = 3.14159274f - r;
    }
}
/* localdecomp:end func_003C4C60 */

/* localdecomp:start func_003C4DF8 */
typedef struct MobyHitFlash {
    s16 count, pending;
    u8 r,g,b,pad[5];
    s16 duration, previous;
} MobyHitFlash;
/* Starts or retimes the flash recorded at st, converting its duration from 60 to 50 ticks a
   second. A new flash first saves the object's color; a running one keeps the same fraction of
   its time left. */
void moby_hit_flash_start_front(void *moby, MobyHitFlash *flash) {
    extern void get_moby_color(void *, s32 *, s32 *, s32 *);
    s32 r,g,b;
    s32 old_count=flash->count;
    if (old_count && !flash->pending) return;
    flash->pending=0;
    flash->count=(flash->duration*5+2)/6;
    if (old_count) {
        flash->count=(s16)((f32)((flash->duration*5+2)/6)*((f32)old_count/(f32)((flash->previous*5+2)/6)));
        if (flash->count<=0) flash->count=1;
    } else {
        get_moby_color(moby,&r,&g,&b);
        flash->r=r;
        flash->g=g;
        flash->b=b;
    }
}
/* localdecomp:end func_003C4DF8 */
