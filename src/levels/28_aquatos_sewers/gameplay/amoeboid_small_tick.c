#include "common.h"
#include "names/levels/data_28.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L28_0039D280 */
extern u8 camera_position[];
extern void draw_callback2_add(void *, void *);
extern void triple_beam_joint_glows_draw(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(f32, u32, u32);
/* Per-frame upkeep of the small amoeboid: counts frames in the state (+0x96), probes the ground
   when visible and within 32 units of the point at `camera_position` (probably the camera), queues
   its extra draw callback unless dormant, and pulses its color. */
void amoeboid_small_tick(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 pulse_phase;
    if (*(u16 *)(moby + 0x96) <= 0xFFFE) *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_position, moby + 0x10) < 1024.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x1E;
        }
    }
    if (moby[0x20] != 1 && moby[0x31] != 0) draw_callback2_add(triple_beam_joint_glows_draw, moby);
    pulse_phase = angle_add(*(f32 *)(pvars + 0x1CC), 0.15358898f);
    *(f32 *)(pvars + 0x1CC) = pulse_phase;
    *(s32 *)(moby + 0x78) = colour_lerp((fast_sin(pulse_phase) + 1.0f) * 0.5f, 0x8000A0A0, 0x80005050);
}
/* localdecomp:end func_L28_0039D280 */
