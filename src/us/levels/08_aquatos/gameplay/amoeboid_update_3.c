#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
extern f32 vec_distance_xy_us(void *, void *);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L08_003A5990 */
#include "vu0.h"
extern s32 D_L08_001DEDC0_003A5990;
__asm__(".extern D_L08_001DEDC0_003A5990, 16");
extern u8 D_L08_001E1D40_003A5990[];
extern f32 D_001DE2E0_sda;
__asm__(".extern D_001DE2E0_sda, 4");
extern f32 D_001DE2E4_sda;
__asm__(".extern D_001DE2E4_sda, 4");
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern f32 rand_range_us(f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern s32 rand_int_us(s32, s32);
extern void *particle_spawn_smoke_puff(void *, void *, u32, u32, s32, s32, s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void joint_layer_target_scale_by_flag_us(u8 *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);

/* Runs the enemy's per-frame upkeep: counts down its timers, emits two particles at joint point
   1, updates its joint layers and ground probe, and bobs it up and down. */
void amoeboid_upkeep_us(void *arg) {
    struct Moby *m = arg;
    AmoeboidUpkeepVars *p = m->pvar;
    vu0_v4 out;
    vu0_v4 vel;
    vu0_v4 v;
    s32 t;

    timer_tick_us(&p->timer);
    timer_tick_short_us(&p->timer2);
    if (m->state_time < 0xFFFF) m->state_time++;
    *(vu0_q *)&v = 0;
    v.z = -(rand_range_us(2.5f, 3.5f) * NTSC_FRAME_TIME);
    vel = v;
    moby_point_position_us(m, 1, &out);
    out.z -= 0.25f;
    if (D_L08_001DEDC0_003A5990 & 1) {
        particle_spawn_smoke_puff(&out, &vel, 0xCF0000FF, 0xCF, rand_int_us(0x12, 0x16), 0xA0, -10, 1);
    } else {
        particle_spawn_smoke_puff(&out, &vel, 0x6000FFFF, 0x80, rand_int_us(0x14, 0x18), 0xD2, -10, 1);
    }
    t = rand_int_us(0x14, 0x5A);
    particle_spawn_smoke_puff(&out, &vel, 0xEFFF7F4F, 0xFF0000, rand_int_us(0xA, 0xF), t, -t, 1);
    if ((m->prev_seq == 0x14 || m->prev_seq == 0x16) && m->behavior == 2) {
        moby_point_position_us(m, 3, &v);
        p->unk_3B4 = -fast_atan2_us(vec_distance_xy_us(&v, &p->target_info.position), p->target_info.position.z - v.z);
    }
    joint_layer_drive(m, p->layer2, 3, 0.03f, 0.3f);
    joint_layer_target_scale_by_flag_us((u8 *)m, p->layer, 4, 1, 2.5f);
    if (m->in_view != 0 && vec_distance_squared(D_L08_001E1D40_003A5990, &m->position) < 576.0f) {
        moby_ground_probe(m);
        m->shadow_range = 0x16;
    }
    moby_bob(m, &p->unk_310, &p->offset_x, D_001DE2E0_sda, D_001DE2E4_sda * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, -1.0f);
}
/* localdecomp:end func_L08_003A5990 */
