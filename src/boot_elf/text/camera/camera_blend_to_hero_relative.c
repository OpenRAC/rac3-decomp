#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/camera_blend_to_hero_relative.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 382780.c's earlier functions (tools/port_from_us.py) */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_37E0F0;
typedef int Q_37E0F0 __attribute__((mode(TI)));
extern u8 *level_cuboids;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 func_0013D3E0(void);
extern s32 func_0013D3E0(void);
extern s32 func_13D3E0(void);
extern s32 func_0013D3E0(void);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; u16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } CameraViewFov;
extern CameraViewFov camera_views_00382BF0[];
typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; s16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } CameraFovView;
extern CameraFovView camera_views_00382CB8[];
extern f32 render_view_fov_tangent[];
extern void camera_angle_spring(f32 *, f32, f32, f32, f32, f32);
extern s32 timer_tick_short(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 cosine_ease(f32, f32, f32);
extern void view_projection_setup();
void copy_qwords(void *, void *, s32);
typedef struct { u8 pad0[0x50]; void *f50; u8 pad54[0x460 - 0x54]; } CameraViewSlot;
extern CameraViewSlot camera_views[];
extern u8 camera_snapshots[];
extern u8 camera_snapshot_pvars[];
extern s32 camera_callback_counts[2];
extern void (*camera_view_callbacks[2])(s32);
extern void angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
s32 func_00381C88(void *, s32, s32, s32);
extern void moby_remove(s32 p);
extern u8 camera_view_hero_tracks[];
typedef struct { s32 a, b, c, d, e; } CameraClassHandlers;
extern CameraClassHandlers camera_type_table[];
typedef int u128_37EB68 __attribute__((mode(TI)));
typedef struct { u8 p0[0x2B8]; f32 f2B8; u8 p2BC[0xC]; f32 f2C8; u8 p2CC[0x58]; s32 f324; u8 p328[0x138]; } CameraBlendSpeedView;
extern CameraBlendSpeedView camera_views_003831F0[];
extern u8 *level_cameras;
extern u8 camera_pvar_buffers[];
extern void snapshot_camera(s32);
extern void front_camera_class_init(u8 *);
typedef struct { u8 p0[0xC]; s32 fC; u8 p10[0x24 - 0x10]; s32 f24; } CameraActivationVars;
typedef struct { u8 p0[0x1C]; CameraActivationVars *f1C; } LevelCameraRecord;
typedef struct { u8 p0[0x5D0]; s32 f5D0; u8 p5D4[0x5E0 - 0x5D4]; s32 f5E0; u8 p5E4[0x690 - 0x5E4]; s32 f690; u8 p694[0x6A0 - 0x694]; s32 f6A0; u8 p6A4[0x25CC - 0x6A4]; s32 f25CC; } CameraRuleHeroView;
typedef struct { u8 p0[0x24C]; s32 f24C; u8 p250[0x460 - 0x250]; } CameraRuleViewSlot;
extern u8 *level_cameras_00383508;
typedef struct { u8 p0[0x10]; s32 f10; u8 p14[0xC]; } G2_37EE80;
extern G2_37EE80 *D_001D9E50;
extern CameraRuleHeroView hero;
extern CameraRuleViewSlot camera_views_00383508[];
extern u8 camera_view_hero_infos[];
extern s32 point_in_cuboid(void *, s32, s32);
extern CameraClassHandlers camera_type_table[];
extern u8 D_00222A10_00383760[];
extern u8 D_001D9B10_00383760[8];
extern void front_camera_class_pre_update(u8 *);
extern s32 camera_mode_eligible(s32, u8 *, u8 *);
extern void camera_switch(u8 *, s32);
extern void func_00383128(s32, void *);
extern void run_camera_callbacks(s32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_37F228;
typedef int Q_37F228 __attribute__((mode(TI)));
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(s32 a, s32 b, f32 x);

/* localdecomp:start func_00383AA8 */
typedef int u128_37F420 __attribute__((mode(TI)));
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void camera_blend_orbit_setup();
extern u8 camera_views_00383AA8[];
/* Re-expresses a player's blend target position (camera+0x360) relative to the hero: takes the
   hero object's three rotation axes, stores its forward and up, and turns the position into yaw,
   pitch and distance around the hero (camera+0x310). */
void camera_blend_to_hero_relative(s32 player) {
    u128_37F420 axes[3];
    u8 *camera = camera_views_00383AA8 + player * 0x460;
    u8 *hero_info = camera + 0x150;
    vec_set_length((s32)&axes[0], *(s32 *)(hero_info + 0xF0) + 0xC0, 1.0f);
    vec_set_length((s32)&axes[1], *(s32 *)(hero_info + 0xF0) + 0xD0, 1.0f);
    vec_set_length((s32)&axes[2], *(s32 *)(hero_info + 0xF0) + 0xE0, 1.0f);
    *(u128_37F420 *)(camera + 0x330) = axes[0];
    *(u128_37F420 *)(camera + 0x340) = axes[2];
    camera_blend_orbit_setup(camera + 0x310, camera + 0x360, camera + 0x190, &axes[0], &axes[1], &axes[2]);
    *(u128_37F420 *)(camera + 0x350) = *(u128_37F420 *)(camera + 0x370);
}
/* localdecomp:end func_00383AA8 */

/* localdecomp:start func_00383B80 */
typedef int u128_37F4F8 __attribute__((mode(TI)));
typedef struct { u8 p0[2]; u8 b2; u8 b3; u8 p4[0x50 - 4]; u128_37F4F8 q50; u128_37F4F8 q60; u8 p70[0xC0 - 0x70]; u128_37F4F8 qC0; u128_37F4F8 qD0; u8 pE0[0x460 - 0xE0]; } CameraBlendState;
extern CameraBlendState camera_blend_states_00383B80[];
/* When the previous blend mode was 0, copies the stored world-space position and rotation into
   the target slots used by the other modes. If the current mode is 2, the hero's per-frame
   movement (camera+0x1C0, probably) is added to the position. */
void camera_blend_pose_from_world(s32 player) {
    s32 offset = player * 0x460;
    CameraBlendState *blend = (CameraBlendState *)((u8 *)camera_blend_states_00383B80 + offset);
    u8 *player_base;
    if (blend->b2 == 0) {
        blend->qC0 = blend->q50;
        if (blend->b3 == 2) {
            player_base = (u8 *)camera_blend_states_00383B80 - 0xE0;
            __asm__ __volatile__("lqc2 $vf2, 0xC0(%0)" : : "r"(blend));
            __asm__ __volatile__("lqc2 $vf1, 0(%0)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0xC0(%1)" : : "r"((u8 *)(offset + (s32)player_base)), "r"(blend) : "memory");
        }
        blend->qD0 = blend->q60;
    }
}
/* localdecomp:end func_00383B80 */

/* localdecomp:start func_00383BD8 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 camera_blend_states[];
/* The reverse of `camera_blend_pose_from_world`: when the previous blend mode was not 0, copies the position and
   rotation from the relative-mode slots back into the mode 0 slots. */
void camera_blend_pose_to_world(s32 player) {
    u8 *blend = camera_blend_states + player * 0x460;
    if (blend[2] != 0) {
        *(u128_t *)(blend + 0x50) = *(u128_t *)(blend + 0xC0);
        *(u128_t *)(blend + 0x60) = *(u128_t *)(blend + 0xD0);
    }
}
/* localdecomp:end func_00383BD8 */

/* localdecomp:start func_00383C10 */
typedef struct { f32 f0,f4,f8,fC,f10,f14,f18,f1C; } CameraBlendProgress;
typedef struct { s32 pad[3]; s32 ticks; f32 rate; s32 counter; } CameraBlendTiming;
typedef struct { s16 state; u8 previous, mode; u8 pad[12]; CameraBlendProgress a; u128_t q30,q40,q50,q60; CameraBlendTiming r; } State_00383C10;
/* Sets up the current blend for the player of camera cam. A newly requested blend (state 1)
   records cam's pose as the target of its mode; a change of mode on a running blend converts the
   stored pose. The blend is then marked running, and the pending progress values (mode 0) or the
   frame count (modes 1 and 2) are set. */
void camera_blend_start(u8 *cam) {
    extern void camera_blend_to_hero_relative(s32);
    extern void camera_blend_pose_from_world(s32);
    extern void camera_blend_pose_to_world(s32);
    extern void vec_set_length(s32, s32, f32);
    extern void camera_blend_orbit_setup();
    extern void matrix_rotation_to_quaternion(void *, void *);
    u128_t axes[3];
    s32 player = *(s32 *)(cam+0x94);
    u8 *camera = (u8 *)&camera_views[player];
    State_00383C10 *blend = (State_00383C10 *)(camera+0x2A0);
    if (blend->state == 1) {
        if (blend->mode == 0) {
            *(u128_t *)(camera+0x2F0)=*(u128_t *)(cam+0x30);
            matrix_rotation_to_quaternion(camera+0x300,cam);
        } else if (blend->mode == 2) {
            *(u128_t *)(camera+0x360)=*(u128_t *)(cam+0x30);
            matrix_rotation_to_quaternion(camera+0x370,cam);
            camera_blend_to_hero_relative(player);
        } else {
            vec_set_length((s32)&axes[0],*(s32 *)(camera+0x240)+0xC0,1.0f);
            vec_set_length((s32)&axes[1],*(s32 *)(camera+0x240)+0xD0,1.0f);
            vec_set_length((s32)&axes[2],*(s32 *)(camera+0x240)+0xE0,1.0f);
            camera_blend_orbit_setup(camera+0x310,cam+0x30,*(s32 *)(camera+0x50)+0x30,&axes[0],&axes[1],&axes[2]);
            matrix_rotation_to_quaternion(camera+0x350,cam);
            *(u128_t *)(camera+0x370)=*(u128_t *)(camera+0x350);
        }
    } else {
        if (blend->mode==2) {
            camera_blend_pose_from_world(player);
            camera_blend_to_hero_relative(player);
        } else if (blend->mode==1) {
            camera_blend_pose_from_world(player);
            *(u128_t *)(camera+0x350)=*(u128_t *)(camera+0x370);
        } else if (blend->mode==0) {
            camera_blend_pose_to_world(player);
        }
    }
    blend->state=3;
    blend->previous=blend->mode;
    if(blend->mode==0) {
        CameraBlendProgress *pending=&blend->a;
        pending->f10=pending->f1C;
        pending->f14=pending->f18;
        pending->f1C=0;
        blend->q40=blend->q50;
        blend->a.f0=pending->fC;
        pending->fC=0;
        pending->f4=pending->f8;
        blend->q30=blend->q60;
    } else {
        CameraBlendTiming *timing=&blend->r;
        /* The duration grows by 5/6 of a frame per request, rounded up: the 60 to 50 Hz ratio,
           probably. */
        timing->counter++;
        timing->ticks=(timing->counter*5+2)/6;
        timing->rate=1.0f/timing->ticks;
    }
}
/* localdecomp:end func_00383C10 */
