#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/globals_camera.h"
#include "structs/moby.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern void moby_sounds_stop(void *, s32);

/* localdecomp:start func_L30_003501B0 */
typedef struct {
    /* 0x00 */ u8 pad[0x4];
    /* 0x04 */ s32 explosion_frames_left;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad10[0x30 - 0x10];
    /* 0x30 */ u8 velocity[1];
} VidcomicMissileVars;
__asm__(".extern D_L30_001DD734, 4");
__asm__(".extern D_L30_001DD738, 4");
__asm__(".extern D_L30_001DD73C, 4");
__asm__(".extern D_L30_001DD740, 4");
__asm__(".extern D_L30_001DD754, 4");
__asm__(".extern D_L30_001DD758, 4");
extern f32 vidcomic_missile_damage;
extern f32 vidcomic_missile_view_margin;
extern f32 vidcomic_missile_blast_radius;
extern s32 vidcomic_explosion_frames;
extern s32 D_L30_001DD754;
extern s32 D_L30_001DD758;
extern struct CameraTransform camera_transform_vidcomic;
extern void vidcomic_missile_move(struct Moby *);
extern void vidcomic_missile_trail(struct Moby *);
extern s32 vidcomic_point_in_view(void *, f32);
extern void vidcomic_missile_remove(u8 *);
extern s32 moby_state_entered(void *);
extern void vidcomic_ball_damage(u8 *, void *, s32, s32, s32, s32, f32, f32);
extern void vidcomic_missile_explosion_draw(struct Moby *);
extern s32 timer_tick(void *);

/* Update for a vid-comic exploding shot. In flight it moves, leaves a trail and is removed once
   it leaves the camera's view; after a hit it hides, deals damage, shakes the camera (probably),
   draws the explosion and is removed when the explosion timer ends. */
void vidcomic_missile_update(struct Moby *moby) {
    VidcomicMissileVars *vars = moby->pvar;

    switch (moby->state) {
    case 0:
        vidcomic_missile_move(moby);
        vidcomic_missile_trail(moby);
        if (vidcomic_point_in_view((u8 *)&moby->position, vidcomic_missile_view_margin) == 0) {
            vidcomic_missile_remove((u8 *)moby);
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
            vars->explosion_frames_left = vidcomic_explosion_frames;
            vidcomic_ball_damage((u8 *)moby, vars->velocity, 0, -1, 0, 0, vidcomic_missile_damage, vidcomic_missile_blast_radius);
            camera_transform_vidcomic.shake = D_L30_001DD754;
            camera_transform_vidcomic.timer = D_L30_001DD758;
            camera_transform_vidcomic.timer_2C = 0;
            vars->unk_08 = vars->unk_0C = 0.0f;
        }
        vidcomic_missile_explosion_draw(moby);
        if (timer_tick(&vars->explosion_frames_left) != 0) {
            vidcomic_missile_remove((u8 *)moby);
        }
        break;
    }
}
/* localdecomp:end func_L30_003501B0 */
