#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/camera_track_hero_update.h"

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
typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; s16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } E_0037E630;
extern E_0037E630 camera_views_00382CB8[];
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
typedef struct { u8 p0[0x2B8]; f32 f2B8; u8 p2BC[0xC]; f32 f2C8; u8 p2CC[0x58]; s32 f324; u8 p328[0x138]; } E_37EB68;
extern E_37EB68 camera_views_003831F0[];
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
typedef int u128_37F420 __attribute__((mode(TI)));
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void camera_blend_orbit_setup();
extern u8 camera_views_00383AA8[];
typedef int u128_37F4F8 __attribute__((mode(TI)));
typedef struct { u8 p0[2]; u8 b2; u8 b3; u8 p4[0x50 - 4]; u128_37F4F8 q50; u128_37F4F8 q60; u8 p70[0xC0 - 0x70]; u128_37F4F8 qC0; u128_37F4F8 qD0; u8 pE0[0x460 - 0xE0]; } CameraBlendState;
extern CameraBlendState camera_blend_states_00383B80[];
typedef int u128_t __attribute__((mode(TI)));
extern u8 camera_blend_states[];
extern u8 camera_blend_states[];
extern u8 camera_views_00384598[];
extern s32 camera_blend_orbit();

typedef struct { u8 p0[0x86]; s16 h86; } P_37FF90;
typedef struct { u8 p0[0x50]; P_37FF90 *p50; u8 p54[0x380 - 0x54]; u8 v380[0x20]; u8 v3A0[0x460 - 0x3A0]; } E_37FF90;
typedef struct { f32 f0, f4; s32 f8, fC; } A_37FF90;
extern E_37FF90 camera_views_00384620[];
extern f32 camera_shake_roll_frequency_degrees;
extern s32 timer_tick(void *);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void quaternion_from_axis_sine(void *, void *, f32);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);
typedef int Q_3801C0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3801C0;
typedef union { V_3801C0 v; u128_t q; f32 f[4]; } CameraVector;
typedef struct { u8 p0[0x86]; s16 h86; } TrackedCameraMode;
typedef struct {
    f32 f0, f4, f8, fC;
    f32 f10[4];
    CameraVector u20;
    u128_t q30;
    u128_t q40;
    CameraVector u50;
    CameraVector u60;
    V_3801C0 v70;
    V_3801C0 v80;
    u128_t q90;
    f32 fA0, fA4, fA8;
    f32 fAC[5];
    u8 pC0[0x30];
} CameraHeroTrack;
typedef struct {
    u8 p0[0x40];
    CameraVector u40;
    u8 p50[8];
    f32 f58;
    u8 p5C[0x24];
    V_3801C0 v80;
    u8 p90[0x6C];
    s32 iFC;
    s32 i100;
    u8 p104[0x460 - 0x150 - 0x104];
} CameraViewHeroInfo;
typedef struct {
    u8 p0[0x50];
    TrackedCameraMode *f50;
    u8 p54[0xC];
    CameraHeroTrack b;
    CameraViewHeroInfo a;
} CameraHeroTrackView;
extern f32 camera_track_damping, camera_track_stiffness, camera_track_state32_stiffness;
extern CameraHeroTrackView camera_views_00384878[];
extern void vec_scale(f32 *, void *, f32);
extern f32 camera_spring(f32 *, f32, f32, f32, f32, f32);
/* localdecomp:start func_00384878 */
#include "vu0.h"
__asm__(".extern D_001D57B8, 4");
__asm__(".extern D_001D57BC, 4");
__asm__(".extern D_001D57C4, 4");
/* Updates the player's camera tracking data from the hero: a smoothed down direction, the hero's
   movement since last frame split into parts along and across it, a smoothed height, and a
   five-frame history of one hero value (+0x58). reset snaps the down direction instead of
   smoothing it. */
void camera_track_hero_update(s32 player,s32 reset) {
 CameraHeroTrackView *camera=&camera_views_00384878[player];
 CameraViewHeroInfo *hero_info=&camera->a;
 CameraHeroTrack *track=&camera->b;
 CameraVector down,along_vec;
 f32 damping,stiffness;
 s32 i;
 vec_set_length((s32)&down,(s32)&hero_info->v80,-1.0f);
 camera->b.q40=camera->b.q30;
 camera->b.q30=down.q;
 if(reset) {
  camera->b.u20.q=down.q;
  qzero(&camera->b.u50);
 } else {
  /* Nearly opposite directions: nudge the target so the spring has a way to turn. */
  if(vec3_dot(&track->u20,&down)<-0.98f) {
   down.v.x+=0.2f;down.v.y+=0.2f;down.v.z+=0.2f;
  }
  stiffness=camera_track_stiffness;damping=camera_track_damping;
  if(camera->f50->h86==32) stiffness=damping=camera_track_state32_stiffness;
  track->u20.v.x=camera_spring(&track->u50.v.x,track->u20.v.x,down.v.x,stiffness,damping,0.0f);
  track->u20.v.y=camera_spring(&track->u50.v.y,track->u20.v.y,down.v.y,stiffness,damping,0.0f);
  track->u20.v.z=camera_spring(&track->u50.v.z,track->u20.v.z,down.v.z,stiffness,damping,0.0f);
  vec_set_length((s32)&track->u20,(s32)&track->u20,1.0f);
 }
 vec_sub_ba(&track->v70,&hero_info->u40,&track->u60);
 track->fA0=vec_length(&track->v70);
 track->fA8=vec3_dot(&track->v70,&down);
 vec_set_length((s32)&along_vec,(s32)&down,track->fA8);
 track->q90=along_vec.q;
 vec_sub_ba(&track->v80,&track->v70,&along_vec);
 track->fA4=vec_length(&track->v80);
 vec_scale((f32 *)&track->v80,&track->v80,1.0f/track->fA4);
 track->u60.q=hero_info->u40.q;
 if(hero_info->iFC!=80 || hero_info->i100==17) {
  track->f0=hero_info->u40.v.x;
  track->f4=hero_info->u40.v.y;
  track->f8=camera_spring(track->f10,track->f8,hero_info->u40.v.z,0.0075f,0.175f,0.0f);
  track->fC=hero_info->u40.v.z;
 } else {track->f0=hero_info->u40.v.x;track->f4=hero_info->u40.v.y;}
 for(i=0;i<4;i++) track->fAC[i]=track->fAC[i+1];
 track->fAC[i]=hero_info->f58;
}
/* localdecomp:end func_00384878 */

/* localdecomp:start func_00384B58 */
typedef struct { f32 x, y, z, w; } V_3804A0;
typedef union { u128_t q; V_3804A0 v; } CameraProbePoint;
typedef struct { CameraProbePoint q0; u8 pad10[0x40]; u8 *f50; u8 pad54[0x3FC]; s32 f450; u8 pad454[0xC]; } CameraUnderwaterView;
extern CameraUnderwaterView camera_views_00384B58[];
extern s32 game_mode;
extern u128_t collision_hit_position[];
extern s32 coll_line();
extern s32 collision_hit_material(void);
extern f32 surface_height_at(void *, s32);
/* Sets the player's underwater flag (camera+0x450) by casting a short vertical line through the
   camera position, following up to six hits until one is of surface type 0 (probably water), and
   checking whether the camera is below the surface there. Camera type 6, or `game_mode`, clears
   it. */
void camera_underwater_update(s32 player) {
    CameraUnderwaterView *camera = &camera_views_00384B58[player];
    CameraProbePoint top, bottom;
    s32 i;
    if (*(s16 *)(camera->f50 + 0x86) == 6 || game_mode != 0) {
        camera->f450 = 0;
        return;
    }
    top.q = camera->q0.q;
    bottom.q = camera->q0.q;
    bottom.v.z -= 0.75f;
    top.v.z += 0.75f;
    i = 0;
    while (i < 6 && coll_line(&top, &bottom, 0x12, 0, 0)) {
        if (collision_hit_material() == 0) {
            f32 surface_z = surface_height_at(collision_hit_position, 0);
            if (camera_views_00384B58[player].q0.v.z < surface_z + 0.04f) {
                camera_views_00384B58[player].f450 = 1;
            } else {
                camera_views_00384B58[player].f450 = 0;
            }
            return;
        }
        i++;
        top.q = collision_hit_position[0];
        top.v.z -= 0.01f;
    }
}
/* localdecomp:end func_00384B58 */

/* localdecomp:start func_00384CB8 */
extern s32 level_current;
typedef struct { u8 p0[8]; f32 f8; u8 pC[0x460 - 0xC]; } CameraCollisionView;
typedef struct { u8 p0[0x40]; f32 f40, f44; u8 p48[0x100 - 0x48]; s32 f100, f104; u8 p108[0x118 - 0x108]; f32 f118; u8 p11C[0x12E - 0x11C]; u8 b12E, b12F, b130, b131, b132; } CameraCollisionHeroState;
typedef struct { u8 p0[0xC0]; s32 fC0; } CameraCollisionTrack;
extern CameraCollisionView camera_views_00384CB8[];
extern s32 camera_collision_flags[2];
extern s32 camera_collision_query_flags[2];
extern s32 camera_collision_query_base_flags[2];
/* Chooses the player's camera collision flag words (`camera_collision_flags`, `camera_collision_query_flags`, `camera_collision_query_base_flags`) from the
   hero's state, height and surroundings. Level 6 has a special rectangular area, and hero flags
   at +0x12E to +0x132 select an extra mask that stays until another flag replaces it. */
void camera_collision_flags_update(s32 player) {
    CameraCollisionView *camera = (CameraCollisionView *)(player * 0x460 + (s32)camera_views_00384CB8);
    CameraCollisionHeroState *hero_info = (CameraCollisionHeroState *)((u8 *)camera + 0x150);
    CameraCollisionTrack *track = (CameraCollisionTrack *)((u8 *)camera + 0x60);
    s32 base_flags;
    s32 *flags = &camera_collision_query_flags[player];

    *flags = 0x14;
    if ((u32)(hero_info->f104 - 0x11) < 2 || hero_info->f100 == 0x75) {
        *flags = 0x34;
    }
    if (hero_info->f104 != 0x11 && hero_info->f118 < camera->f8) {
        camera_collision_query_flags[player] = 0x14;
    }
    if (level_current == 6) {
        if (hero_info->f40 > 485.7f && hero_info->f40 < 570.7f) {
            if (hero_info->f44 > 250.0f && hero_info->f44 < 334.5f) {
                camera_collision_query_flags[player] = 0x34;
            }
        }
    }
    base_flags = camera_collision_query_flags[player];
    camera_collision_query_flags[player] = base_flags | 0x80;
    camera_collision_query_base_flags[player] = base_flags;
    camera_collision_flags[player] = 0xB4;
    if (hero_info->b12E != 0) {
        track->fC0 = 0x100;
        camera_collision_flags[player] = 0x100 | 0xB4;
    } else if (hero_info->b12F != 0) {
        track->fC0 = 0xB00;
        camera_collision_flags[player] = 0xB00 | 0xB4;
    } else if (hero_info->b130 != 0) {
        track->fC0 = 0x300;
        camera_collision_flags[player] = 0x300 | 0xB4;
    } else if (hero_info->b131 != 0) {
        track->fC0 = 0xD00;
        camera_collision_flags[player] = 0xD00 | 0xB4;
    } else if (hero_info->b132 != 0) {
        camera_collision_flags[player] = 0xB4;
        track->fC0 = 0;
    } else {
        camera_collision_flags[player] = track->fC0 | 0xB4;
    }
}
/* localdecomp:end func_00384CB8 */
TEXT_PADDING(2);
