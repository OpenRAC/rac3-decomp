#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern void moby_sounds_stop(void *, s32);

/* localdecomp:start func_L30_003501B0 */
typedef struct { u8 pad[0x4]; s32 explosion_frames_left; f32 x8; f32 xC; u8 pad10[0x30 - 0x10]; u8 velocity[1]; } VidcomicMissileVars;
typedef struct { u8 pad[0x10]; u8 pos[0x10]; u8 state; u8 pad21[0x34 - 0x21]; u16 flags; u8 pad36[0x68 - 0x36]; VidcomicMissileVars *pvars; u8 pad6C[0x98 - 0x6C]; s32 x98; } VidcomicMissile;
typedef struct { u8 pad[0x20]; f32 x20; u8 pad24[4]; s32 x28; s32 x2C; } VidcomicMissileCameraView;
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
extern VidcomicMissileCameraView camera_transform_vidcomic;
extern void vidcomic_missile_move(VidcomicMissile *);
extern void vidcomic_missile_trail(VidcomicMissile *);
extern s32 vidcomic_point_in_view(void *, f32);
extern void vidcomic_missile_remove(u8 *);
extern s32 moby_state_entered(void *);
extern void moby_sounds_stop(void *, s32);
extern void vidcomic_ball_damage(u8 *, void *, s32, s32, s32, s32, f32, f32);
extern void vidcomic_missile_explosion_draw(VidcomicMissile *);
extern s32 timer_tick(void *);

/* Update for a vid-comic exploding shot. In flight it moves, leaves a trail and is removed once
   it leaves the camera's view; after a hit it hides, deals damage, shakes the camera (probably),
   draws the explosion and is removed when the explosion timer ends. */
void vidcomic_missile_update(VidcomicMissile *moby) {
    VidcomicMissileVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        vidcomic_missile_move(moby);
        vidcomic_missile_trail(moby);
        if (vidcomic_point_in_view(moby->pos, vidcomic_missile_view_margin) == 0) {
            vidcomic_missile_remove((u8 *)moby);
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby->x98 = 0;
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
            vars->explosion_frames_left = vidcomic_explosion_frames;
            vidcomic_ball_damage((u8 *)moby, vars->velocity, 0, -1, 0, 0, vidcomic_missile_damage, vidcomic_missile_blast_radius);
            camera_transform_vidcomic.x20 = D_L30_001DD754;
            camera_transform_vidcomic.x28 = D_L30_001DD758;
            camera_transform_vidcomic.x2C = 0;
            vars->x8 = vars->xC = 0.0f;
        }
        vidcomic_missile_explosion_draw(moby);
        if (timer_tick(&vars->explosion_frames_left) != 0) {
            vidcomic_missile_remove((u8 *)moby);
        }
        break;
    }
}
/* localdecomp:end func_L30_003501B0 */
