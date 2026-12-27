#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/camera.h"
#include "structs/camera_types.h"

/* localdecomp:start func_L39_00569868 */
/* from rac3 `camera_vertical_modes` (story version of the same camera code) */


__asm__(".extern D_L39_0024B6A4, 4");
extern s32 camera_vertical_skip_frame;
extern struct GameCamera mp_game_cameras[];
extern void camera_rise_target(struct GameCamera *entry, vu0_q *target, f32 height, s32 from_ground);
extern s32 timer_tick_short(u8 *);

/* camera_vertical_modes: the follow point's vertical mode (follow +0x144) by the hero's
   state: 1 falls, 2 jump hold, 3 heli (15), 5 rocket and double jump (13, 14), 6/7 flip (11),
   8 crouch flip (12), 9/10 jump attack (20); 3, 5, 6 and 7 are timed rises. */
void camera_vertical_modes_mp(CameraVerticalModesMpVerticalCamera *cam) {
    MpFollowData *follow = cam->follow;
    CameraVerticalState *v = &follow->v;
    struct GameCamera *entry = &mp_game_cameras[cam->player];
    CameraVerticalHeroView *ratchet = (CameraVerticalHeroView *)(entry->hero_data);

    if (camera_vertical_skip_frame != 0) { /* skip one frame */
        camera_vertical_skip_frame = 0;
        return;
    }
    if (v->mode == 0) {
        if (ratchet->type == 2 || ratchet->type == 30) {
            v->old_mode = v->mode;
            v->mode = 1;
            v->blend_frames = 10;
            v->blend_rate = 1.0f / v->blend_frames;
        } else if (ratchet->state == 15) {
            v->old_mode = v->mode;
            v->rise_tick = 0;
            v->mode = 3;
            v->rise_frames = 71;
            v->rise_rate = 1.0f / v->rise_frames;
            v->blend_frames = 30;
            v->blend_rate = 1.0f / v->blend_frames;
            v->rise_height = 3.0f;
            camera_rise_target(entry, &follow->v.rise_target, 3.0f, 1);
            follow->v.height_start = follow->v.height;
        } else if (ratchet->state == 12) {
            v->old_mode = v->mode;
            v->mode = 8;
            v->blend_frames = 30;
            v->blend_rate = 1.0f / v->blend_frames;
        } else if (ratchet->state == 11) {
            /* not while strafing with the right stick's y above 0.3 */
            if (ratchet->strafe_active == 0 || ratchet->pad->right_y <= 0.3f) {
                v->old_mode = v->mode;
                v->rise_tick = 0;
                v->mode = 6;
                v->rise_frames = 29;
                v->rise_rate = 1.0f / v->rise_frames;
                v->blend_frames = 30;
                v->blend_rate = 1.0f / v->blend_frames;
                v->rise_height = 1.0f;
                camera_rise_target(entry, &follow->v.rise_target, 1.0f, 0);
                follow->v.height_start = follow->v.height;
            }
        } else if (ratchet->state == 13 || ratchet->state == 14) {
            v->old_mode = v->mode;
            v->rise_tick = 0;
            v->mode = 5;
            v->rise_frames = 37;
            v->rise_rate = 1.0f / v->rise_frames;
            v->blend_frames = 30;
            v->blend_rate = 1.0f / v->blend_frames;
            v->rise_height = 3.5f;
            camera_rise_target(entry, &follow->v.rise_target, 3.5f, 1);
            follow->v.height_start = follow->v.height;
        } else if (ratchet->type == 4) {
            v->old_mode = v->mode;
            v->mode = 2;
            v->blend_frames = 30;
            v->blend_rate = 1.0f / v->blend_frames;
        }
        return;
    }
    if (v->mode == 2 && (ratchet->state == 131 || ratchet->state == 666)) {
        v->old_mode = v->mode;
        v->mode = 1;
        v->blend_frames = 10;
        v->blend_rate = 1.0f / v->blend_frames;
        return;
    }
    if (v->mode != 9 && v->mode != 1 && ratchet->state == 20) {
        v->old_mode = v->mode;
        v->mode = 9;
        v->blend_frames = 0;
        v->rise_tick = 0;
        v->rise_frames = 25;
        v->rise_rate = 1.0f / v->rise_frames;
        v->blend_rate = 1.0f;
        v->rise_height = 1.5f;
        camera_rise_target(entry, &v->rise_target, 1.5f, 1);
        v->height_start = v->height;
        return;
    }
    if ((v->mode == 1 || v->mode == 2) && ratchet->type != 4 && ratchet->type != 2 && ratchet->type != 30 &&
        ratchet->state != 131) {
        v->mode = 0;
        v->blend_frames = 0;
        v->blend_rate = 1.0f;
        return;
    }
    if (v->mode == 7) { /* a flip's way back down */
        if (ratchet->past_apex == 0) {
            goto flip;
        }
        if (ratchet->type == 2) {
            v->old_mode = v->mode;
            v->mode = 1;
            v->blend_frames = 17;
            v->blend_rate = 1.0f / v->blend_frames;
            return;
        }
    }
    if (v->mode == 4 && ratchet->type != 4) {
        if (ratchet->type == 2) {
            v->old_mode = 4;
            v->mode = 1;
            v->blend_frames = 17;
            v->blend_rate = 1.0f / v->blend_frames;
        } else {
            v->old_mode = 4;
            v->mode = 0;
            v->blend_frames = 17;
            v->blend_rate = 1.0f / v->blend_frames;
        }
        return;
    }
    if (v->mode == 3 && ratchet->state == 11) {
    flip:
        v->old_mode = v->mode;
        v->rise_tick = 0;
        v->mode = 6;
        v->rise_frames = 29;
        v->rise_rate = 1.0f / v->rise_frames;
        v->blend_frames = 30;
        v->blend_rate = 1.0f / v->blend_frames;
        v->rise_height = 1.0f;
        camera_rise_target(entry, &v->rise_target, 1.0f, 1);
        v->height_start = v->height;
        return;
    }
    if (v->mode == 5 && ratchet->state == 12) {
        v->old_mode = v->mode;
        v->mode = 8;
        v->blend_frames = 30;
        v->blend_rate = 1.0f / v->blend_frames;
        return;
    }
    if (v->mode == 8 && ratchet->state != 12) {
        v->old_mode = v->mode;
        v->mode = 0;
        v->blend_frames = 17;
        v->blend_rate = 1.0f / v->blend_frames;
        return;
    }
    if (v->mode == 6 && ratchet->state != 11) {
        v->old_mode = v->mode;
        v->mode = 0;
        v->blend_frames = 17;
        v->blend_rate = 1.0f / v->blend_frames;
        return;
    }
    if ((v->mode == 3 || v->mode == 5) && ratchet->type != 4) {
        v->old_mode = v->mode;
        v->mode = 0;
        v->blend_frames = 17;
        v->blend_rate = 1.0f / v->blend_frames;
        return;
    }
    /* a jump attack ends falling or after 46 frames off the ground */
    if ((v->mode == 9 && (ratchet->type == 2 || ratchet->air_frames >= 46)) ||
        (v->mode == 10 && (ratchet->type == 2 || ratchet->air_frames >= 46))) {
        v->old_mode = v->mode;
        v->mode = 1;
        v->blend_frames = 17;
        v->blend_rate = 1.0f / v->blend_frames;
        {
            MpFollowData *f = cam->follow;
            f->view_ease_frames = 75;
            f->view_ease_rate = 1.0f / f->view_ease_frames;
        }
        cam->view_from = cam->position;
        return;
    }
    if (v->mode == 9 && ratchet->state != 20) {
        v->old_mode = v->mode;
        v->mode = 10;
        v->blend_frames = 30;
        v->blend_rate = 1.0f / v->blend_frames;
        return;
    }
    if (v->mode == 10 && timer_tick_short((u8 *)&v->rise_frames)) {
        v->old_mode = v->mode;
        v->mode = 0;
        v->blend_frames = 17;
        v->blend_rate = 1.0f / v->blend_frames;
    }
}
/* localdecomp:end func_L39_00569868 */
