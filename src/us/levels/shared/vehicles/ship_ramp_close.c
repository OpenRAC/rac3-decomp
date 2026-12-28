#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_collision.h"

/*
 * NTSC-U version of `ship_ramp_close`. Constants changed from PAL to NTSC-U: 0.0004 ->
 * 0.000277778; 0.02 -> 0.0166667.
 */
/* localdecomp:start func_L01_003C5CE0 */
extern s32 D_L01_001DFBC0_003C5CE0;
extern s32 ship_ramp_close_delay_frames_us;
extern f32 D_L01_001DEC68_003C5CE0;
extern f32 D_L01_001DEC6C_003C5CE0;
extern f32 D_L01_001DEC64_003C5CE0;
extern f32 D_L01_001DEC84_003C5CE0;
extern f32 D_L01_001DEC88_003C5CE0;
extern f32 D_L01_001DEC80_003C5CE0;
__asm__(".extern D_L01_001DFBC0_003C5CE0, 16");
__asm__(".extern D_L01_001DEC74, 4");
__asm__(".extern D_L01_001DEC68_003C5CE0, 4");
__asm__(".extern D_L01_001DEC6C_003C5CE0, 4");
__asm__(".extern D_L01_001DEC64_003C5CE0, 4");
__asm__(".extern D_L01_001DEC84_003C5CE0, 4");
__asm__(".extern D_L01_001DEC88_003C5CE0, 4");
__asm__(".extern D_L01_001DEC80_003C5CE0, 4");
extern s32 ship_ramp_open_us(void *, void *);
extern f32 angle_approach(void *, f32, void *, s32, f32, f32, f32);
extern f32 approach_eased_us(f32 *, void *, f32, f32, f32, f32);

/* Raises the ship's ramp by one frame: keeps opening it for a short delay after the close was
   asked (vars +0xA4), then eases its angle and extension back to 0. Returns 1 when both are fully
   closed. */
s32 ship_ramp_close_us(void *m, struct TransportVars *v) {
    if (D_L01_001DFBC0_003C5CE0 - ship_ramp_close_delay_frames_us < v->frame) {
        ship_ramp_open_us(m, v);
    } else {
        angle_approach(&v->wanted_angle, 0.0f, &v->goal_98, 0,
                          D_L01_001DEC68_003C5CE0 * DEG_TO_RAD(1.0f) * 0.000277777785f,
                          D_L01_001DEC6C_003C5CE0 * DEG_TO_RAD(1.0f) * 0.000277777785f,
                          D_L01_001DEC64_003C5CE0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        v->unk_694 = v->wanted_angle;
    }
    approach_eased_us(&v->unk_6A8, v->unk_9C, 0.0f,
                  D_L01_001DEC84_003C5CE0 * DEG_TO_RAD(1.0f) * 0.000277777785f,
                  D_L01_001DEC88_003C5CE0 * DEG_TO_RAD(1.0f) * 0.000277777785f,
                  D_L01_001DEC80_003C5CE0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    if (v->wanted_angle == 0.0f && v->unk_6A8 == 0.0f) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003C5CE0 */
