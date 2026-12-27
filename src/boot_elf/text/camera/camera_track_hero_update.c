#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/camera_track_hero_update.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/globals_render.h"
#include "structs/render_types.h"
#include "structs/camera_types.h"
#include "structs/globals_camera.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 382780.c's earlier functions (tools/port_from_us.py) */
void copy_qwords(void *, void *, s32);
s32 func_00381C88(void *, s32, s32, s32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void vec_set_length(s32 a, s32 b, f32 x);

typedef union {
    vu0_v4 v;
    vu0_q q;
    f32 f[4];
} CameraVector;
typedef struct {
    f32 unk_00, unk_04, unk_08, unk_0C;
    f32 velocity[4];
    CameraVector unk_20;
    vu0_q unk_30;
    vu0_q unk_40;
    CameraVector unk_50;
    CameraVector unk_60;
    vu0_v4 unk_70;
    vu0_v4 unk_80;
    vu0_q unk_90;
    f32 length, length2, unk_A8;
    f32 unk_AC[5];
    u8 unk_C0[0x30];
} CameraHeroTrack;
typedef struct {
    u8 unk_00[0x40];
    CameraVector unk_40;
    u8 unk_50[8];
    f32 unk_58;
    u8 unk_5C[0x24];
    vu0_v4 unk_80;
    u8 unk_90[0x6C];
    s32 unk_FC;
    s32 unk_100;
    u8 unk_104[0x460 - 0x150 - 0x104];
} CameraViewHeroInfo;
typedef struct {
    u8 unk_00[0x50];
    TrackedCameraMode *unk_50;
    u8 unk_54[0xC];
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
/*
 * Updates the player's camera tracking data from the hero: a smoothed down direction, the hero's
 * movement since last frame split into parts along and across it, a smoothed height, and a
 * five-frame history of one hero value. reset snaps the down direction instead of smoothing it.
 */
void camera_track_hero_update(s32 player,s32 reset) {
 CameraHeroTrackView *camera=&camera_views_00384878[player];
 CameraViewHeroInfo *hero_info=&camera->a;
 CameraHeroTrack *track=&camera->b;
 CameraVector down,along_vec;
 f32 damping,stiffness;
 s32 i;
 vec_set_length((s32)&down,(s32)&hero_info->unk_80,-1.0f);
 camera->b.unk_40=camera->b.unk_30;
 camera->b.unk_30=down.q;
 if(reset) {
  camera->b.unk_20.q=down.q;
  qzero(&camera->b.unk_50);
 } else {
  /* Nearly opposite directions: nudge the target so the spring has a way to turn. */
  if(vec3_dot(&track->unk_20,&down)<-0.98f) {
   down.v.x+=0.2f;down.v.y+=0.2f;down.v.z+=0.2f;
  }
  stiffness=camera_track_stiffness;damping=camera_track_damping;
  if(camera->unk_50->unk_86==32) stiffness=damping=camera_track_state32_stiffness;
  track->unk_20.v.x=camera_spring(&track->unk_50.v.x,track->unk_20.v.x,down.v.x,stiffness,damping,0.0f);
  track->unk_20.v.y=camera_spring(&track->unk_50.v.y,track->unk_20.v.y,down.v.y,stiffness,damping,0.0f);
  track->unk_20.v.z=camera_spring(&track->unk_50.v.z,track->unk_20.v.z,down.v.z,stiffness,damping,0.0f);
  vec_set_length((s32)&track->unk_20,(s32)&track->unk_20,1.0f);
 }
 vec_sub_ba(&track->unk_70,&hero_info->unk_40,&track->unk_60);
 track->length=vec_length(&track->unk_70);
 track->unk_A8=vec3_dot(&track->unk_70,&down);
 vec_set_length((s32)&along_vec,(s32)&down,track->unk_A8);
 track->unk_90=along_vec.q;
 vec_sub_ba(&track->unk_80,&track->unk_70,&along_vec);
 track->length2=vec_length(&track->unk_80);
 vec_scale((f32 *)&track->unk_80,&track->unk_80,1.0f/track->length2);
 track->unk_60.q=hero_info->unk_40.q;
 if(hero_info->unk_FC!=80 || hero_info->unk_100==17) {
  track->unk_00=hero_info->unk_40.v.x;
  track->unk_04=hero_info->unk_40.v.y;
  track->unk_08=camera_spring(track->velocity,track->unk_08,hero_info->unk_40.v.z,0.0075f,0.175f,0.0f);
  track->unk_0C=hero_info->unk_40.v.z;
 } else {track->unk_00=hero_info->unk_40.v.x;track->unk_04=hero_info->unk_40.v.y;}
 for(i=0;i<4;i++) track->unk_AC[i]=track->unk_AC[i+1];
 track->unk_AC[i]=hero_info->unk_58;
}
/* localdecomp:end func_00384878 */

/* localdecomp:start func_00384B58 */
typedef union {
    vu0_q q;
    Vec4f v;
} CameraProbePoint;
typedef struct {
    /* 0x000 */ CameraProbePoint unk_00;
    /* 0x010 */ u8 pad10[0x40];
    /* 0x050 */ u8 *unk_50;
    /* 0x054 */ u8 pad54[0x3FC];
    /* 0x450 */ s32 unk_450;
    /* 0x454 */ u8 pad454[0xC];
} CameraUnderwaterView;
extern CameraUnderwaterView camera_views_00384B58[];
extern s32 game_mode;
extern vu0_q collision_hit_position[];
extern s32 coll_line();
extern s32 collision_hit_material(void);
extern f32 surface_height_at(void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x86];
    /* 0x86 */ s16 unk_86;
} CameraUnderwaterViewUnk50;

/* Sets the player's underwater flag (camera+0x450) by casting a short vertical line through the
   camera position, following up to six hits until one is of surface type 0 (probably water), and
   checking whether the camera is below the surface there. struct CameraTransform type 6, or `game_mode`, clears
   it. */
void camera_underwater_update(s32 player) {
    CameraUnderwaterView *camera = &camera_views_00384B58[player];
    CameraProbePoint top, bottom;
    s32 i;
    if (((CameraUnderwaterViewUnk50 *)camera->unk_50)->unk_86 == 6 || game_mode != 0) {
        camera->unk_450 = 0;
        return;
    }
    top.q = camera->unk_00.q;
    bottom.q = camera->unk_00.q;
    bottom.v.z -= 0.75f;
    top.v.z += 0.75f;
    i = 0;
    while (i < 6 && coll_line(&top, &bottom, 0x12, 0, 0)) {
        if (collision_hit_material() == 0) {
            f32 surface_z = surface_height_at(collision_hit_position, 0);
            if (camera_views_00384B58[player].unk_00.v.z < surface_z + 0.04f) {
                camera_views_00384B58[player].unk_450 = 1;
            } else {
                camera_views_00384B58[player].unk_450 = 0;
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
typedef struct {
    /* 0x000 */ u8 unk_00[8];
    /* 0x008 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x54];
    /* 0x60 */ u8 unk_60[0xF0];
    /* 0x150 */ u8 unk_150[0x310];
} CameraCollisionView;
extern CameraCollisionView camera_views_00384CB8[];
extern s32 camera_collision_flags[2];
extern s32 camera_collision_query_flags[2];
extern s32 camera_collision_query_base_flags[2];
/*
 * Chooses the player's camera collision flag words (`camera_collision_flags`,
 * `camera_collision_query_flags`, `camera_collision_query_base_flags`) from the hero's state,
 * height and surroundings. Level 6 has a special rectangular area, and hero flags select an extra
 * mask that stays until another flag replaces it.
 */
void camera_collision_flags_update(s32 player) {
    CameraCollisionView *camera = (CameraCollisionView *)(player * 0x460 + (s32)camera_views_00384CB8);
    CameraCollisionHeroState *hero_info = (CameraCollisionHeroState *)(camera->unk_150);
    CameraCollisionTrack *track = (CameraCollisionTrack *)(camera->unk_60);
    s32 base_flags;
    s32 *flags = &camera_collision_query_flags[player];

    *flags = 0x14;
    if ((u32)(hero_info->unk_104 - 0x11) < 2 || hero_info->unk_100 == 0x75) {
        *flags = 0x34;
    }
    if (hero_info->unk_104 != 0x11 && hero_info->unk_118 < camera->unk_08) {
        camera_collision_query_flags[player] = 0x14;
    }
    if (level_current == 6) {
        if (hero_info->unk_40 > 485.7f && hero_info->unk_40 < 570.7f) {
            if (hero_info->unk_44 > 250.0f && hero_info->unk_44 < 334.5f) {
                camera_collision_query_flags[player] = 0x34;
            }
        }
    }
    base_flags = camera_collision_query_flags[player];
    camera_collision_query_flags[player] = base_flags | 0x80;
    camera_collision_query_base_flags[player] = base_flags;
    camera_collision_flags[player] = 0xB4;
    if (hero_info->unk_12E != 0) {
        track->unk_C0 = 0x100;
        camera_collision_flags[player] = 0x100 | 0xB4;
    } else if (hero_info->unk_12F != 0) {
        track->unk_C0 = 0xB00;
        camera_collision_flags[player] = 0xB00 | 0xB4;
    } else if (hero_info->unk_130 != 0) {
        track->unk_C0 = 0x300;
        camera_collision_flags[player] = 0x300 | 0xB4;
    } else if (hero_info->unk_131 != 0) {
        track->unk_C0 = 0xD00;
        camera_collision_flags[player] = 0xD00 | 0xB4;
    } else if (hero_info->unk_132 != 0) {
        camera_collision_flags[player] = 0xB4;
        track->unk_C0 = 0;
    } else {
        camera_collision_flags[player] = track->unk_C0 | 0xB4;
    }
}
/* localdecomp:end func_00384CB8 */
TEXT_PADDING(2);
