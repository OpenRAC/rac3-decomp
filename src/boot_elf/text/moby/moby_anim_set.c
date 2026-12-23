#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_anim_set.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern f32 cosine_ease(f32, f32, f32);
typedef int u128_t __attribute__((mode(TI)));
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

LINKER_REMNANT("asm/boot_elf/remnants", func_003C3CD8);

/* localdecomp:start func_003C3CF0 */
typedef struct { u8 p10[0x10]; u8 n; u8 f11; } MobyAnimSeq;
typedef struct { u8 p0[0x48]; MobyAnimSeq *e[1]; } MobyAnimClass;
typedef struct {
    u8 p0[0x24]; MobyAnimClass *f24; u8 p28[0x18];
    u8 f40; u8 f41; u8 f42; u8 f43; s32 f44; f32 f48; f32 f4C; u8 p50[8]; f32 *f58; u8 p5c[4]; u8 f60; u8 p61[0xB]; u8 f6C;
} MobyAnimState;
extern void moby_anim_keys();
/* Cuts the moby straight to keyframe key of sequence seq, without blending. The key is clamped
   to the sequence's last one, and the following key wraps to 0. */
void moby_anim_cut(MobyAnimState *moby, s32 seq, s32 key) {
    s32 clamped_key;
    s32 last_key;
    clamped_key = key;
    if (!(key < moby->f24->e[seq]->n)) clamped_key = moby->f24->e[seq]->n - 1;
    moby->f42 = seq;
    moby->f40 = clamped_key;
    moby->f41 = clamped_key + 1;
    last_key = moby->f24->e[seq]->n - 1;
    if (last_key < moby->f41) moby->f41 = last_key;
    moby->f43 = seq;
    moby->f44 = 0;
    if (!(moby->f41 < moby->f24->e[seq]->n)) moby->f41 = 0;
    moby_anim_keys(moby);
    moby->f4C = *moby->f58;
    moby->f60 &= 0xFD;
    moby->f6C = moby->f24->e[seq]->f11;
}
/* localdecomp:end func_003C3CF0 */

/* localdecomp:start func_003C3DC8 */
/* the same code as frontbin's func_003C3A10 */
typedef struct {
    u8 p0[0x24]; MobyAnimClass *f24; u8 p28[0x18];
    u8 f40; u8 f41; u8 f42; u8 f43; f32 f44; f32 f48; f32 f4C; void *f50; void *f54; u8 p58[8]; u8 f60; u8 p61[0xB]; u8 f6C;
    u8 p6D[0x13]; u128_t f80; u8 p90[0x19]; u8 fA9;
} MobyBlendState;
extern u128_t anim_pose_slot_data[];
extern void moby_play_triggers_until_003C3DC8(void *, s32, u16);
extern s32 anim_pose_slot_claim();
extern void capture_moby_blend_pose();
/* Blends the moby from its current pose to keyframe key of sequence seq over the given ticks,
   saving the current pose in a slot if a blend or joint layer is in progress. With no ticks it
   cuts straight there. */
void moby_anim_blend(MobyBlendState *moby, s32 seq, s32 key, s32 ticks) {
    s32 pose_slot;
    if (key >= moby->f24->e[seq]->n) key = moby->f24->e[seq]->n - 1;
    if (ticks <= 0) {
        moby_anim_cut((MobyAnimState *)moby, seq, key);
        return;
    }
    if (moby->f42 == moby->f43) {
        if (moby->f60 & 2) moby->f44 = 0.0f;
    }
    if (key >= 1 && key <= 11) moby_play_triggers_until_003C3DC8(moby, seq, key);
    if (moby->f44 > 0.025f || moby->f50 != 0 || moby->f54 != 0) {
        pose_slot = anim_pose_slot_claim(moby);
        if (pose_slot >= 0) {
            capture_moby_blend_pose(moby, pose_slot | 0x300);
            anim_pose_slot_data[pose_slot] = moby->f80;
            if (moby->f42 != 0xFF) moby->fA9 = moby->f42;
            moby->f42 = 0xFF;
            moby->f40 = pose_slot;
        }
    }
    moby->f41 = key;
    moby->f43 = seq;
    moby_anim_keys(moby);
    moby->f48 = 1.0f;
    moby->f44 = 0.0f;
    moby->f4C = 1.0f / (f32)ticks;
    moby->f60 &= 0xFD;
    moby->f6C = moby->f24->e[seq]->f11;
}
/* localdecomp:end func_003C3DC8 */
TEXT_PADDING(4);

typedef struct {
    u8 p0[0x24]; MobyAnimClass *f24; u8 p28[0x18];
    u8 f40; u8 f41; u8 f42; u8 f43; f32 f44; f32 f48; f32 f4C; void *f50; void *f54; u8 p58[8]; u8 f60; u8 p61[0xB]; u8 f6C;
    u8 p6D[0x13]; u128_t f80; u8 p90[0x19]; u8 fA9;
} S_3BE4F0;
extern u128_t anim_pose_slot_data[];
extern void moby_play_triggers_until_003C3CB0();
extern s32 anim_pose_slot_claim();
extern void capture_moby_blend_pose();

LINKER_REMNANT("asm/boot_elf/remnants", func_003C3F80);

extern f32 fast_cos(f32);
/* localdecomp:start func_003C3FA0 */
extern f32 fast_cos (f32);

/* Interpolates from a to b by t along a half cosine wave, easing in and out. Returns the exact
   end values when t is 0 or 1. */
f32 cosine_ease (f32 a, f32 b, f32 t)
{
  f32 weight;
  if (t == 0.0f)
    return a;
  if (t == 1.0f)
    return b;
  weight = (1.0f - fast_cos (t * 3.1415927f)) * 0.5f;
  return a + (b - a) * weight;
}
/* localdecomp:end func_003C3FA0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C4038);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BE7F0;
extern V_3BE7F0 collision_hit_position;
s32 coll_line(V_3BE7F0 *, V_3BE7F0 *, s32, s32, s32);
/* localdecomp:start func_003C40E8 */
s32 coll_line(V_3BE7F0 *, V_3BE7F0 *, s32, s32, s32);
/* Casts a ray straight down from dz above pos to height 0.01 and returns the height of the hit,
   or 0 when nothing is hit. */
f32 raycast_down_height_front(V_3BE7F0 *pos, s32 flags, s32 ignore, f32 dz) {
    V_3BE7F0 bottom = *pos;
    V_3BE7F0 top = *pos;
    bottom.z = 0.01f;
    top.z += dz;
    if (coll_line(&top, &bottom, flags | 2, ignore, 0)) return collision_hit_position.z;
    return 0.0f;
}
/* localdecomp:end func_003C40E8 */

/* localdecomp:start func_003C4158 */
typedef int Q_3BE860 __attribute__((mode(TI)));
extern V_3BE7F0 hero_gravity_center;
extern void gravity_direction();
/* Casts a ray from scale units above pos, along the local up direction, towards the point in
   `hero_gravity_center`. Writes the hit point to out and returns 1, or writes that point and returns 0. */
s32 raycast_to_gravity_center_front(V_3BE7F0 *out, void *pos, s32 flags, s32 ignore, f32 scale) {
    V_3BE7F0 center, start, up;
    Q_3BE860 x, y;
    gravity_direction(pos, &up, 1);
    center = hero_gravity_center;
    vec_scale((f32 *)&start, &up, scale);

    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V_3BE7F0 *)pos));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(start));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(start) : "j"(x));
    if (coll_line(&start, &center, flags | 2, ignore, 0)) {
        *out = collision_hit_position;
        return 1;
    }
    *out = center;
    return 0;
}
/* localdecomp:end func_003C4158 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C4240);
