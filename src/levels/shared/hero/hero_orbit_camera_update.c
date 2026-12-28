#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L04_003E3978 */
extern f32 moby_anim_frame_number(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern struct Hero hero;

/* Places the scripted camera 5 units from the hero and 1 up, facing back at him. The angle
   around him sweeps from -20 to +20 degrees of his heading, and the pitch tilts, as the moby's
   animation runs from frame 0 to 170. */
void hero_orbit_camera_update(struct Moby *moby) {
    vu0_v4 camera_pos;
    vu0_v4 camera_angles;
    f32 progress;
    f32 frame;
    f32 yaw;
    struct Hero *hero_data;

    if (moby->prev_seq == 1) {
        frame = moby_anim_frame_number(moby);
    } else {
        frame = 170.0f;
    }
    progress = frame / 170.0f;
    hero_data = &hero;
    yaw = angle_add(progress * DEG_TO_RAD(40.0f) - DEG_TO_RAD(20.0f), hero_data->rot.z);
    camera_pos.x = fast_cos(yaw) * 5.0f;
    camera_pos.y = fast_sin(yaw) * 5.0f;
    camera_pos.z = 0.0f;
    vec_add_ba(&camera_pos, &camera_pos, &hero_data->pos);
    camera_pos.z += 1.0f;
    qzero(&camera_angles);
    camera_angles.z = angle_add(yaw, 3.1415927f);
    camera_angles.y = progress * -0.17f;
    camera_scripted_set_position(0, &camera_pos);
    camera_scripted_set_angles(0, &camera_angles);
}
/* localdecomp:end func_L04_003E3978 */
