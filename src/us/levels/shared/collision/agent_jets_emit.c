#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/*
 * NTSC-U version of `agent_jets_emit` in
 * src/levels/shared/collision/collision_material_is_hazard.c: 1/60.0f for 0.02f, its $gp tables
 * moved.
 */
/* localdecomp:start func_L01_003C1D38 */
typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ u8 unk_20;
} M_003C1D38;
extern s32 game_mode_current_us;
extern s32 D_L01_001DEC08;
__asm__(".extern D_L01_001DEC08, 8");
extern s32 ship_ramp_half_width;
__asm__(".extern D_L01_001DEC18, 8");
extern s32 ship_ramp_angle_accel;
__asm__(".extern D_L01_001DEC28, 8");
extern void moby_point_position_us(M_003C1D38 *, s32, vu0_q *);
extern void vec_jitter_us(vu0_q *, f32);
extern f32 rand_range_us(f32 a, f32 b);
extern void particle_spawn_jet(M_003C1D38 *, vu0_q *, vu0_q *, s32 *, s32);

/*
 * An agent's jets (V4 and up) while it hovers and lands: three type 0x4A particles a frame at its
 * point 0.
 */
void agent_jets_emit_us(M_003C1D38 *agent)
{
    vu0_q q[5];

    if (game_mode_current_us == 2)
        return;
    q[0] = 0;
    moby_point_position_us(agent, 0, &q[1]);
    ((f32 *)&q[1])[3] = 0.0f;
    q[2] = q[1];
    q[3] = q[1];
    q[4] = q[1];
    vec_jitter_us(&q[1], 0.025f);
    vec_jitter_us(&q[2], 0.025f);
    vec_jitter_us(&q[3], 0.025f);
    vec_jitter_us(&q[4], 0.025f);
    ((f32 *)&q[0])[2] = -(rand_range_us(30.0f, 40.0f) * 0.016666668f) * 0.1f;
    particle_spawn_jet(agent, &q[2], &q[0], &D_L01_001DEC08, 1);
    ((f32 *)&q[0])[2] = -(rand_range_us(30.0f, 40.0f) * 0.016666668f) * 0.1f;
    particle_spawn_jet(agent, &q[3], &q[0], &ship_ramp_half_width, 1);
    ((f32 *)&q[0])[2] = -(rand_range_us(30.0f, 40.0f) * 0.016666668f) * 0.1f;
    particle_spawn_jet(agent, &q[4], &q[0], &ship_ramp_angle_accel, 1);
}
/* localdecomp:end func_L01_003C1D38 */
