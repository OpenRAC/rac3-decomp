#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/shared_movie_records.h"
#include "vu0.h"

/* localdecomp:start func_L39_00596E58 */
extern f32 angle_add(f32, f32);
extern void camera_scripted_set_position(void *, void *);
extern void camera_scripted_set_angles(void *, void *);

/*
 * Copies this camera's position and angles, with the pitch and yaw offsets added, into a player's
 * scripted camera.
 */
void fps_cam_apply_to_scripted_mp(struct FpsCamApplyRecord *cam, struct MpHero *player) {
    f32 angles[4];
    f32 zeroed[4];
    *(vu0_q *)zeroed = 0;
    zeroed[1] = cam->unk_60;
    zeroed[2] = cam->unk_40;
    *(vu0_q *)angles = *(vu0_q *)zeroed;
    angles[1] = angle_add(angles[1], cam->angle);
    angles[2] = angle_add(angles[2], cam->angle2);
    camera_scripted_set_position(player, cam->position);
    camera_scripted_set_angles(player, angles);
}
/* localdecomp:end func_L39_00596E58 */

/* localdecomp:start func_L39_00596EE0 */
extern void mp_sce_gs_reset_path(void), sce_gs_reset_graph(s32, s32, s32, s32);
extern s32 mp_player_settings[];
extern s32 mp_video_mode_flag;

/* Resets the GS for the video mode: progressive 480p when that setting is on (never on PAL),
   otherwise interlaced PAL or NTSC. From rac4-decomp's func_00458670. */
void video_mode_apply_mp(void)
{
    s32 is_pal;
    mp_sce_gs_reset_path();
    is_pal = mp_player_settings[0];
    if (is_pal)
        mp_video_mode_flag = 0;
    if (mp_video_mode_flag)
        sce_gs_reset_graph(0, 0, 80, 1);
    else
        sce_gs_reset_graph(0, 1, is_pal ? 3 : 2, 0);
}
/* localdecomp:end func_L39_00596EE0 */
