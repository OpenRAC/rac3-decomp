#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/camera_publish_view.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "structs/globals_render.h"
#include "structs/camera_types.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

void copy_qwords(void *, void *, s32);
extern struct CameraViews camera_views[];
s32 func_00381C88(void *, s32, s32, s32);
extern u8 camera_view_hero_tracks[];
extern f32 camera_track_damping, camera_track_stiffness, camera_track_state32_stiffness;

/* localdecomp:start func_00384EA8 */
extern f32 screen_fade_black; __asm__(".extern D_001D9BD0_00384EA8, 16");
extern f32 approach_float(f32 *, f32, f32);
extern s32 timer_tick(void *);
/*
 * Moves the player's eased value `screen_fade_black` towards a target (camera+0x12C) by at most
 * the step at camera+0x128. After reaching it, waits out a timer and then sets the target to 0;
 * once both are back to zero or below, the step is cleared. Does nothing while the step is 0.
 */
void front_camera_black_fade_update(s32 player) {
    CameraBlackFadeTrack *track = (CameraBlackFadeTrack *)(camera_view_hero_tracks + player * 0x460);
    if (track->max_step != 0.0f) {
        approach_float(&screen_fade_black + player, track->target, track->max_step);
        if ((&screen_fade_black)[player] == track->target) {
            if (timer_tick(track->unk_D0) == 1) {
                track->target = 0.0f;
            }
        }
        if (track->target <= 0.0f && (&screen_fade_black)[player] <= 0.0f) {
            track->max_step = 0.0f;
        }
    }
}
/* localdecomp:end func_00384EA8 */
TEXT_PADDING(2);

/* localdecomp:start func_00384F98 */
extern f32 screen_fade_white; __asm__(".extern D_001D9BD8_00384F98, 16");
/*
 * Like `front_camera_black_fade_update` for a second value, `screen_fade_white`, with separate
 * steps for moving towards a nonzero target (camera+0x134) and back to zero.
 */
void front_camera_white_flash_update(s32 player) {
    CameraWhiteFlashTrack *track = (CameraWhiteFlashTrack *)(camera_view_hero_tracks + player * 0x460);
    if (track->max_step != 0.0f) {
        if (track->target != 0.0f) {
            approach_float(&screen_fade_white + player, track->target, track->max_step);
        } else {
            approach_float(&screen_fade_white + player, track->target, track->max_step2);
        }
        if ((&screen_fade_white)[player] == track->target) {
            if (timer_tick(track->unk_E0) == 1) {
                track->target = 0.0f;
            }
        }
        if (track->target <= 0.0f && (&screen_fade_white)[player] <= 0.0f) {
            track->max_step = 0.0f;
        }
    }
}
/* localdecomp:end func_00384F98 */

/* localdecomp:start func_003850A8 */
extern struct CameraViews camera_views_003850A8[];
extern vu0_q camera_eye_position[];
extern void copy_qwords();
/* Builds the camera-to-view axis matrix from the player's camera axes, then copies the camera
   position, angles and three axis rows to the global view record at `camera_eye_position`. */
void camera_publish_view(s32 player) {
    struct CameraViews *camera = &camera_views_003850A8[player];
    vu0_q position;
    camera->unk_3B0 = -camera->unk_390;
    camera->unk_3C0 = -camera->unk_394;
    camera->unk_3D0 = -camera->unk_398;
    camera->unk_3B4 = -camera->unk_3A0;
    camera->unk_3C4 = -camera->unk_3A4;
    camera->unk_3D4 = -camera->unk_3A8;
    camera->unk_3B8 = camera->unk_380;
    camera->unk_3C8 = camera->unk_384;
    camera->unk_3D8 = camera->unk_388;
    position = camera->unk_00;
    camera->unk_3E0 = position;
    camera_eye_position[0] = position;
    camera_eye_position[1] = camera_views_003850A8[player].unk_10;
    copy_qwords(&camera_eye_position[2], (&camera_views_003850A8[player].unk_380), 0x30);
}
/* localdecomp:end func_003850A8 */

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
__asm__(".extern D_001D9B40, 64");
__asm__(".extern D_001D9B00, 32");
extern s32 split_screen_mode __attribute__((section(".data")));
extern s32 D_001D90B8 __attribute__((section(".data")));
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
        struct Moby *moby=(struct Moby *)camera_ignored_mobys[j];
        if(moby) {
            if(moby->state==0xFE) {
                camera_ignored_mobys[j]=0;
            } else if(moby->state==0xFD) {
                camera_ignored_mobys[j]=0;
            } else {
                saved_collision[j]=moby->collision;
                moby->collision=0;
            }
        }
    }
    }
    for(i=0;i<=0;i++) {
        struct FogUpdateFromCamera *camera=camera_views_00385168+i*0x460;
        struct CameraBlendOrbitHeroInfo *hero_info=(struct CameraBlendOrbitHeroInfo *)&camera->unk_58[248];
        struct CameraBlendCam *active_cam;
        if(hero_info->unk_100==0x31) {
            struct Moby *moby=hero_info->moby;
            if(moby) moby->collision=0;
        }
        (camera->unk_454)++;
        front_camera_black_fade_update(i);
        front_camera_white_flash_update(i);
        camera_collision_flags_update(i);
        camera_track_hero_update(i,0);
        camera_select(i);
        active_cam=camera->active_cam;
        if(camera->timer>0) camera->unk_2A0=0;
        if((u32)((u16)camera->unk_2A0-1)<2)camera_blend_start(camera->cam);
        if(camera->unk_2A0==3) {
            camera_blend_step(active_cam);
        } else {
            camera->unk_00=active_cam->centre;
            camera->matrix=active_cam->cam;
            camera->unk_390=active_cam->unk_10;
            camera->unk_3A0=active_cam->unk_20;
        }
        matrix_to_angles(&camera->matrix,camera->unk_10);
        camera_shake_apply(i,camera->unk_20,0);
        camera_shake_apply(i,camera->unk_30,1);
        camera_shake_apply(i,camera->unk_40,2);
        camera_underwater_update(i);
        fog_update_from_volume(camera);
        update_camera_fov(i);
        qzero(&camera->unk_410);
        if(hero_info->unk_100==0x31) {
            struct Moby *moby=hero_info->moby;
            if(moby) moby->collision=((struct MobyClass *)moby->pclass)->collision;
        }
        *(vu0_q *)&camera_view_positions[i * 4]=*(vu0_q *)&camera->unk_00;
        timer_tick(&camera->timer);
    }
    if(!split_screen_mode) {
        D_001D90B0=D_001D90B8;
        camera_publish_view(0);
    }
    {
    s32 k;
    for(k=0;k<16;k++) {
        if(camera_ignored_mobys[k]) ((struct Moby *)camera_ignored_mobys[k])->collision=saved_collision[k];
    }
    }
}
/* localdecomp:end func_00385168 */
TEXT_PADDING(2);

LINKER_REMNANT("asm/boot_elf/remnants", func_003853E0);

extern OcclusionCellLookupLensFlare lens_flare;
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
    if (lens_flare.state != 1 || (lens_flare.obj->unk_20 & 0x80)) {
        lens_flare.state = 0;
        return;
    }
    if (lens_flare.unk_08 <= 0.0f) return;
    dist = vec_distance(camera_views, lens_flare.obj->pos);
    center[0] = (f32)screen_center_x;
    center[1] = (f32)screen_center_y;
    world_to_screen(source_screen, lens_flare.obj->pos);
    source_screen[0] = (source_screen[0] - (f32)screen_offset_x) * 0.0625f;
    source_screen[1] = (source_screen[1] - (f32)screen_offset_y) * 0.0625f;
    to_center[0] = center[0] - source_screen[0];
    to_center[1] = center[1] - source_screen[1];
    for (i = 0; i < 16; i++) {
        tex = fx_tex0(lens_flare.unk_30[i] + 6);
        offset[0] = to_center[0] * lens_flare.unk_90[i];
        offset[1] = to_center[1] * lens_flare.unk_90[i];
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
        max_alpha = (f32)lens_flare.unk_10[i];
        color = lens_flare.unk_50[i] & 0xFFFFFF;
        width = (s32)((f32)size * lens_flare.unk_D0[i]);
        half = (f32)(width >> 1);
        fx_screen_rect_textured((s32)(sprite_pos[0] - half), (s32)(sprite_pos[1] - half), width, width, 0, 0, size, size,
                      ((s32)(fade * max_alpha) << 24) | color, tex);
    }
    lens_flare.unk_08 = 0.0f;
}
/* localdecomp:end func_00385400 */
