#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/camera_publish_view.h"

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
typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; u16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } E_0037E568;
extern E_0037E568 camera_views_00382BF0[];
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
typedef struct { u8 p0[0x5D0]; s32 f5D0; u8 p5D4[0x5E0 - 0x5D4]; s32 f5E0; u8 p5E4[0x690 - 0x5E4]; s32 f690; u8 p694[0x6A0 - 0x694]; s32 f6A0; u8 p6A4[0x25CC - 0x6A4]; s32 f25CC; } A_37EE80;
typedef struct { u8 p0[0x24C]; s32 f24C; u8 p250[0x460 - 0x250]; } E_37EE80;
extern u8 *level_cameras_00383508;
typedef struct { u8 p0[0x10]; s32 f10; u8 p14[0xC]; } G2_37EE80;
extern G2_37EE80 *D_001D9E50;
extern A_37EE80 hero;
extern E_37EE80 camera_views_00383508[];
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
typedef int Q_3801C0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3801C0;
typedef union { V_3801C0 v; u128_t q; f32 f[4]; } U_3801C0;
typedef struct { u8 p0[0x86]; s16 h86; } P_3801C0;
typedef struct {
    f32 f0, f4, f8, fC;
    f32 f10[4];
    U_3801C0 u20;
    u128_t q30;
    u128_t q40;
    U_3801C0 u50;
    U_3801C0 u60;
    V_3801C0 v70;
    V_3801C0 v80;
    u128_t q90;
    f32 fA0, fA4, fA8;
    f32 fAC[5];
    u8 pC0[0x30];
} CameraHeroTrack;
typedef struct {
    u8 p0[0x40];
    U_3801C0 u40;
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
    P_3801C0 *f50;
    u8 p54[0xC];
    CameraHeroTrack b;
    CameraViewHeroInfo a;
} E_3801C0;
extern f32 camera_track_damping, camera_track_stiffness, camera_track_state32_stiffness;
extern E_3801C0 camera_views_00384878[];
extern void vec_scale(f32 *, void *, f32);
extern f32 camera_spring(f32 *, f32, f32, f32, f32, f32);
typedef struct { f32 x, y, z, w; } V_3804A0;
typedef union { u128_t q; V_3804A0 v; } Q_3804A0;
typedef struct { Q_3804A0 q0; u8 pad10[0x40]; u8 *f50; u8 pad54[0x3FC]; s32 f450; u8 pad454[0xC]; } E_3804A0;
extern E_3804A0 camera_views_00384B58[];
extern s32 game_mode;
extern u128_t collision_hit_position[];
extern s32 coll_line();
extern s32 collision_hit_material(void);
extern f32 surface_height_at(void *, s32);
typedef struct { u8 p0[8]; f32 f8; u8 pC[0x460 - 0xC]; } E_00380600;
typedef struct { u8 p0[0x40]; f32 f40, f44; u8 p48[0x100 - 0x48]; s32 f100, f104; u8 p108[0x118 - 0x108]; f32 f118; u8 p11C[0x12E - 0x11C]; u8 b12E, b12F, b130, b131, b132; } R_00380600;
typedef struct { u8 p0[0xC0]; s32 fC0; } Q_00380600;
extern E_00380600 camera_views_00384CB8[];
extern s32 camera_collision_flags[2];
extern s32 camera_collision_query_flags[2];
extern s32 camera_collision_query_base_flags[2];

/* localdecomp:start func_00384EA8 */
extern f32 screen_fade_black; __asm__(".extern D_001D9BD0_00384EA8, 16");
typedef struct { u8 pad[0xC8]; f32 fC8; f32 fCC; u8 fD0[0x460 - 0xD0]; } CameraBlackFadeTrack;
extern f32 approach_float(f32 *, f32, f32);
extern s32 timer_tick(void *);
/* Moves the player's eased value `screen_fade_black` towards a target (camera+0x12C) by at most the step
   at camera+0x128. After reaching it, waits out a timer (+0x130) and then sets the target to 0;
   once both are back to zero or below, the step is cleared. Does nothing while the step is 0. */
void front_camera_black_fade_update(s32 player) {
    CameraBlackFadeTrack *track = (CameraBlackFadeTrack *)(camera_view_hero_tracks + player * 0x460);
    if (track->fC8 != 0.0f) {
        approach_float(&screen_fade_black + player, track->fCC, track->fC8);
        if ((&screen_fade_black)[player] == track->fCC) {
            if (timer_tick(track->fD0) == 1) {
                track->fCC = 0.0f;
            }
        }
        if (track->fCC <= 0.0f && (&screen_fade_black)[player] <= 0.0f) {
            track->fC8 = 0.0f;
        }
    }
}
/* localdecomp:end func_00384EA8 */
TEXT_PADDING(2);

/* localdecomp:start func_00384F98 */
extern f32 screen_fade_white; __asm__(".extern D_001D9BD8_00384F98, 16");
typedef struct { u8 pad[0xD4]; f32 fD4; f32 fD8; f32 fDC; u8 fE0[0x460 - 0xE0]; } CameraWhiteFlashTrack;
extern f32 approach_float(f32 *, f32, f32);
extern s32 timer_tick(void *);
/* Like `front_camera_black_fade_update` for a second value, `screen_fade_white`, with separate steps for moving towards a
   nonzero target (camera+0x134) and back to zero (+0x138). */
void front_camera_white_flash_update(s32 player) {
    CameraWhiteFlashTrack *track = (CameraWhiteFlashTrack *)(camera_view_hero_tracks + player * 0x460);
    if (track->fD4 != 0.0f) {
        if (track->fDC != 0.0f) {
            approach_float(&screen_fade_white + player, track->fDC, track->fD4);
        } else {
            approach_float(&screen_fade_white + player, track->fDC, track->fD8);
        }
        if ((&screen_fade_white)[player] == track->fDC) {
            if (timer_tick(track->fE0) == 1) {
                track->fDC = 0.0f;
            }
        }
        if (track->fDC <= 0.0f && (&screen_fade_white)[player] <= 0.0f) {
            track->fD4 = 0.0f;
        }
    }
}
/* localdecomp:end func_00384F98 */

/* localdecomp:start func_003850A8 */
typedef struct { u128_t q0; u128_t q1; u8 pad[0x360]; f32 f380[4]; f32 f390[4]; f32 f3a0[4]; f32 f3b0[4]; f32 f3c0[4]; f32 f3d0[4]; u128_t q3e0; u8 pad2[0x70]; } PublishedCameraView;
extern PublishedCameraView camera_views_003850A8[];
extern u128_t camera_eye_position[];
extern void copy_qwords();
/* Builds the camera-to-view axis matrix from the player's camera axes, then copies the camera
   position, angles and three axis rows to the global view record at `camera_eye_position`. */
void camera_publish_view(s32 player) {
    PublishedCameraView *camera = &camera_views_003850A8[player];
    u128_t position;
    camera->f3b0[0] = -camera->f390[0];
    camera->f3c0[0] = -camera->f390[1];
    camera->f3d0[0] = -camera->f390[2];
    camera->f3b0[1] = -camera->f3a0[0];
    camera->f3c0[1] = -camera->f3a0[1];
    camera->f3d0[1] = -camera->f3a0[2];
    camera->f3b0[2] = camera->f380[0];
    camera->f3c0[2] = camera->f380[1];
    camera->f3d0[2] = camera->f380[2];
    position = camera->q0;
    camera->q3e0 = position;
    camera_eye_position[0] = position;
    camera_eye_position[1] = camera_views_003850A8[player].q1;
    copy_qwords(&camera_eye_position[2], camera_views_003850A8[player].f380, 0x30);
}
/* localdecomp:end func_003850A8 */

extern u8 camera_views_00383C18[];
extern u8 *camera_ignored_mobys[2];
extern s32 camera_view_positions[2];
extern s32 split_screen_mode;
extern s32 D_001D90B8;
extern s32 D_001D90B0;
extern void camera_collision_flags_update(s32);
extern void camera_track_hero_update(s32, s32);
extern void camera_select(s32);
extern void matrix_to_angles();
extern void fog_update_from_volume();
extern void update_camera_fov(s32);
/* localdecomp:start func_00385168 */
#include "vu0.h"
typedef int Q_00385168 __attribute__((mode(TI)));
extern u8 *camera_ignored_mobys[2];
__asm__(".extern D_001D9B40, 64");
extern s32 camera_view_positions[2];
__asm__(".extern D_001D9B00, 32");
extern s32 split_screen_mode __attribute__((section(".data")));
extern s32 D_001D90B8 __attribute__((section(".data")));
extern s32 D_001D90B0;
extern u8 camera_views_00385168[];
/* Per-frame camera update. Zeroes a field (+0x98, probably collision) of the listed mobys for
   the duration, runs the player's tracking, blend or direct copy from the active camera, shakes,
   underwater and fog checks, then restores the field and publishes the view. */
void camera_manager_update(void) {
    extern void front_camera_black_fade_update(s32);
    extern void front_camera_white_flash_update(s32);
    extern void camera_collision_flags_update(s32);
    extern void camera_track_hero_update(s32,s32);
    extern void camera_select(s32);
    extern void camera_blend_start(s32);
    extern void camera_blend_step(void *);
    extern void matrix_to_angles();
    extern void camera_shake_apply(s32,void *,s32);
    extern void camera_underwater_update(s32);
    extern void fog_update_from_volume();
    extern void update_camera_fov(s32);
    extern s32 timer_tick(void *);
    extern void camera_publish_view(s32);
    s32 saved_collision[16];
    s32 i;
    {
    s32 j;
    for(j=0;j<16;j++) {
        u8 *moby=camera_ignored_mobys[j];
        if(moby) {
            if(moby[0x20]==0xFE) {
                camera_ignored_mobys[j]=0;
            } else if(moby[0x20]==0xFD) {
                camera_ignored_mobys[j]=0;
            } else {
                saved_collision[j]=*(s32 *)(moby+0x98);
                *(s32 *)(moby+0x98)=0;
            }
        }
    }
    }
    for(i=0;i<=0;i++) {
        u8 *camera=camera_views_00385168+i*0x460;
        u8 *hero_info=camera+0x150;
        u8 *active_cam;
        if(*(s32 *)(hero_info+0x100)==0x31) {
            u8 *moby=*(u8 **)(hero_info+0xF4);
            if(moby) *(s32 *)(moby+0x98)=0;
        }
        (*(s32 *)(camera+0x454))++;
        front_camera_black_fade_update(i);
        front_camera_white_flash_update(i);
        camera_collision_flags_update(i);
        camera_track_hero_update(i,0);
        camera_select(i);
        active_cam=*(u8 **)(camera+0x50);
        if(*(s32 *)(camera+0x458)>0) *(s16 *)(camera+0x2A0)=0;
        if((u32)(*(u16 *)(camera+0x2A0)-1)<2)camera_blend_start(*(s32 *)(camera+0x54));
        if(*(s16 *)(camera+0x2A0)==3) {
            camera_blend_step(active_cam);
        } else {
            *(Q_00385168 *)camera=*(Q_00385168 *)(active_cam+0x30);
            *(Q_00385168 *)(camera+0x380)=*(Q_00385168 *)active_cam;
            *(Q_00385168 *)(camera+0x390)=*(Q_00385168 *)(active_cam+0x10);
            *(Q_00385168 *)(camera+0x3A0)=*(Q_00385168 *)(active_cam+0x20);
        }
        matrix_to_angles(camera+0x380,camera+0x10);
        camera_shake_apply(i,camera+0x20,0);
        camera_shake_apply(i,camera+0x30,1);
        camera_shake_apply(i,camera+0x40,2);
        camera_underwater_update(i);
        fog_update_from_volume(camera);
        update_camera_fov(i);
        qzero(camera+0x410);
        if(*(s32 *)(hero_info+0x100)==0x31) {
            u8 *moby=*(u8 **)(hero_info+0xF4);
            if(moby) *(s32 *)(moby+0x98)=*(s32 *)(*(u8 **)(moby+0x24)+0x10);
        }
        *(Q_00385168 *)(camera_view_positions+i*4)=*(Q_00385168 *)camera;
        timer_tick(camera+0x458);
    }
    if(!split_screen_mode) {
        D_001D90B0=D_001D90B8;
        camera_publish_view(0);
    }
    {
    s32 k;
    for(k=0;k<16;k++) {
        if(camera_ignored_mobys[k]) *(s32 *)(camera_ignored_mobys[k]+0x98)=saved_collision[k];
    }
    }
}
/* localdecomp:end func_00385168 */
TEXT_PADDING(2);

LINKER_REMNANT("asm/boot_elf/remnants", func_003853E0);

typedef struct { u8 p0[0x10]; u8 pos[0x10]; u8 b20; } LensFlareSource;
typedef struct {
    LensFlareSource *obj; s32 state; f32 f8; s32 pC;
    s16 h10[16]; s16 h30[16]; s32 c50[16]; f32 f90[16]; f32 fD0[16];
} LensFlare;
extern LensFlare lens_flare;
extern s32 screen_center_x, screen_center_y, screen_offset_x, screen_offset_y;
extern f32 vec_distance(void *, void *);
extern void world_to_screen(f32 *, void *);
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
/* localdecomp:start func_00385400 */
__asm__(".extern D_001D4BC8_00385400, 16");
__asm__(".extern D_001D4BCC_00385400, 16");
__asm__(".extern D_001D4BD0_00385400, 16");
__asm__(".extern D_001D4BD4_00385400, 16");
/* Draws a lens flare while `lens_flare` is active and a strength was requested this frame: 16
   sprites spaced along the line between the screen center and the source object's screen
   position, fading near the screen edges and when the camera is close. Clears the request
   afterwards. */
void lens_flare_draw(void) {
    f32 source_screen[2];
    f32 center[2];
    f32 to_center[2];
    f32 offset[2];
    f32 sprite_pos[2];
    f32 dist, fade, fade_x, fade_y, half, max_alpha;
    s32 i, size, width, color;
    long tex;
    if (lens_flare.state != 1 || (lens_flare.obj->b20 & 0x80)) {
        lens_flare.state = 0;
        return;
    }
    if (lens_flare.f8 <= 0.0f) return;
    dist = vec_distance(camera_views, lens_flare.obj->pos);
    center[0] = (f32)screen_center_x;
    center[1] = (f32)screen_center_y;
    world_to_screen(source_screen, lens_flare.obj->pos);
    source_screen[0] = (source_screen[0] - (f32)screen_offset_x) * 0.0625f;
    source_screen[1] = (source_screen[1] - (f32)screen_offset_y) * 0.0625f;
    to_center[0] = center[0] - source_screen[0];
    to_center[1] = center[1] - source_screen[1];
    for (i = 0; i < 16; i++) {
        tex = fx_tex0(lens_flare.h30[i] + 6);
        offset[0] = to_center[0] * lens_flare.f90[i];
        offset[1] = to_center[1] * lens_flare.f90[i];
        sprite_pos[0] = center[0] + offset[0];
        sprite_pos[1] = center[1] + offset[1];
        size = 0x40;
        if (i != 0) size = 0x20;
        fade = dist - 5.0f;
        if (fade > 1.0f) fade = 1.0f;
        else if (fade < 0.0f) fade = 0.0f;
        fade_x = __builtin_fabsf(to_center[0]) / center[0] * -5.0f + 5.5f;
        if (fade_x > 1.0f) fade_x = 1.0f;
        else if (fade_x < 0.0f) fade_x = 0.0f;
        fade_y = __builtin_fabsf(to_center[1]) / center[1] * -5.0f + 5.5f;
        if (fade_y > 1.0f) fade_y = 1.0f;
        else if (fade_y < 0.0f) fade_y = 0.0f;
        fade *= fade_x * fade_y;
        max_alpha = (f32)lens_flare.h10[i];
        color = lens_flare.c50[i] & 0xFFFFFF;
        width = (s32)((f32)size * lens_flare.fD0[i]);
        half = (f32)(width >> 1);
        fx_screen_rect_textured((s32)(sprite_pos[0] - half), (s32)(sprite_pos[1] - half), width, width, 0, 0, size, size,
                      ((s32)(fade * max_alpha) << 24) | color, tex);
    }
    lens_flare.f8 = 0.0f;
}
/* localdecomp:end func_00385400 */
