#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"

/*
 * NTSC-U version of `side_fighter_face_attack_dir`. Constants changed from PAL to NTSC-U: 0.314159
 * -> 0.261799; 0.349066 -> 0.290888.
 */
/* localdecomp:start func_L24_003550C8 */
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);

/*
 * Eases the moby's angle toward 180 deg when the data counter is positive, else toward 0, using
 * `angle_approach` with fixed step limits.
 */
void side_fighter_face_attack_dir_us(u8 *a0, struct SideFighterVars *a1) {
    if (a1->dir > 0) {
        a1->goal = DEG_TO_RAD(180.0f);
    } else {
        a1->goal = 0.0f;
    }
    angle_approach(a0 + 0xF8, a1->unk_8E8, 0, a1->goal, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME);
}
/* localdecomp:end func_L24_003550C8 */
