#include "common.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/shared_hero_records.h"

/* declared by functions of L39_00637D38.c, which this file was cut from */
extern void hero_face_camera_mp(void *);

/* localdecomp:start func_L39_00637E10 */
extern void hero_turn_towards_mp(void *, s32, f32, f32, f32);


/*
 * Turns the multiplayer hero towards the camera's yaw: makes it his move angle with the camera's
 * forward row as move vector, runs hero_turn_towards_mp, and counts the frames with no turn error
 * left. Does nothing for a local hero whose camera target has 0x21.
 */
void hero_face_camera_mp(void *hero_ptr) {
    struct MpHero *ratchet = hero_ptr;
    f32 turn_rate;
    f32 turn_error;
    vu0_q forward;

    if (ratchet->is_local != 0 && ((struct HeroFaceCameraRecord *)((struct HeroCameraRecord *)ratchet->own_camera)->cam_target)->unk_86 == 0x21) {
        return;
    }
    forward = *(vu0_q *)&ratchet->forward_23C0;
    ratchet->move_yaw = ratchet->look_angles.z;
    ratchet->yaw_rate = ratchet->lockon_strafe_turn_rate;
    *(vu0_q *)&ratchet->move_dir = forward;
    hero_turn_towards_mp(ratchet, 0, 0.1296f, 0.36f, 0.45378562808f);
    turn_error = ratchet->yaw_error;
    turn_rate = ratchet->yaw_rate;
    ratchet->turn_error_41C = turn_error;
    ratchet->lockon_strafe_turn_rate = turn_rate;
    if (turn_error == 0.0f) {
        ratchet->unk_3FC = ratchet->unk_3FC + 1;
    } else {
        ratchet->unk_3FC = 0;
    }
}
/* localdecomp:end func_L39_00637E10 */
