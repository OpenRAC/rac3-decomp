#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/vehicles/scene_ship_draw_flares.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void scene_ship_draw_flares();
/* --- end of declarations from other files --- */

/* declarations of 3BE710.c's earlier functions (tools/port_from_us.py) */
extern s32 travel_screen_exit_choice;
extern u8 front_end_scene_finished;
extern s32 D_001DA2D8_003BE800;
extern s32 D_001DA2DC_003BE800;
extern s32 travel_screen_exit_scene_first;
extern s32 travel_screen_exit_scene_second;
extern u8 D_001D8D2C_003BE800[8];
extern u8 D_001D8D44_003BE800[8];
extern s32 exhaust_particle_update_slot[];
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load();
extern void scene_pool_set(s32, s32 *, s32);
extern s32 scene_pool_pick_random();
extern void scene_start();
extern void scene_for_each_moby();
extern void scene_moby_setup();
extern void exhaust_particle_update();
extern s32 scene_moby_update_idle();
extern void scene_ship_update();
typedef int Q_3B9098 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9098;
typedef struct { f32 f0, f4, f8, fC, f10; u8 b14, b15; } Sub_3B9098;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    u8 hA[2];
    f32 fC;
    V4_3B9098 v10;
    Sub_3B9098 s20;
} ExhaustParticle;
extern s32 timer_tick_short(void *);
extern void particle_free(s32);
typedef int u128_3B9160 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, fC, f10;
    u8 b14, b15;
    u8 pad16[6];
    void *f1C;
} Q_3B9160;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 x4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    u128_3B9160 v10;
    Q_3B9160 q;
} P_3B9160;
extern void *part_alloc(s32);
extern s32 rand_below(s32);
extern u8 *exhaust_particle_texture_list[];
extern void exhaust_particle_update();
typedef struct { f32 f0, f4, f8, fC, f10; u8 b14, b15; u8 pad16[6]; void *f1C; } ExhaustParticleMotion;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    u16 hA;
    f32 fC;
    Q_3B9160 q10;
    ExhaustParticleMotion s20;
} S_3B9160;
typedef int Q_3B92B8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B92B8;
extern void vec_set_length(s32, s32, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);
extern void vec3_scale_in_place(void *, void *, f32);
extern f32 fast_cos(f32);
extern s32 rand_below();
extern f32 rand_range(f32, f32);
extern S_3B9160 *exhaust_particle_spawn(Q_3B9160 *, f32 *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void front_draw_callback2_add();
extern void scene_ship_emit_exhaust(void *);

/* localdecomp:start func_003BF168 */
typedef struct { u8 b[8]; } FlareJointIds;
typedef struct { u128_t q[4]; } FlareQuadCorners;
extern FlareJointIds scene_ship_flare_joints[];
extern FlareQuadCorners scene_ship_flare_corners[];
__asm__(".extern D_001D8DD0, 1");
extern u8 scene_ship_flare_uvs;
extern s32 frame_blur_request_flags;
extern void moby_get_joint_matrices();
extern void fx_quad_build();
extern void fx_quad_draw();
/* Draw callback that renders one effect sprite at each of two joints of a moby (probably engine
   flares). */
void scene_ship_draw_flares(void *moby) {
    FlareJointIds joints;
    u8 joint_xforms[0x80];
    FlareQuadCorners m;
    u8 packet[0x90];
    s32 i;
    u8 *r;
    u8 *b = joint_xforms;
    joints = scene_ship_flare_joints[0];
    moby_get_joint_matrices(moby, 2, &joints, b);
    r = b;
    m = scene_ship_flare_corners[0];
    for (i = 1; i >= 0; i--) {
        fx_quad_build(packet, 0x16, 0x80808080, &scene_ship_flare_uvs, &m, 1);
        fx_quad_draw(packet, r, 0);
        r += 0x40;
    }
    frame_blur_request_flags = frame_blur_request_flags | 1;
}
/* localdecomp:end func_003BF168 */
