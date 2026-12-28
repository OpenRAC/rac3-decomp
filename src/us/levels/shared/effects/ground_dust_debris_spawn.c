#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_camera.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
/* localdecomp:start func_L01_003D5BB0 */
#include "vu0.h"
extern f32 explosion_debris_speed_scale_us, explosion_debris_scale_min_us, explosion_debris_scale_max_us, frame_load_veldin_us;
extern s32 explosion_center_smoke_start_size, explosion_center_smoke_end_size, explosion_center_smoke_speed_spread, explosion_ring_scale_min;
extern s32 D_001D545C_003D5BB0;
__asm__(".extern D_L01_001DF478,4");
__asm__(".extern D_L01_001DF47C,4");
__asm__(".extern D_L01_001DF480,4");

__asm__(".extern D_L01_001DF484,4");
__asm__(".extern D_L01_001DF488,4");
__asm__(".extern D_L01_001DF48C,4");
__asm__(".extern D_L01_001DF490,4");
/* Throws one debris chunk from a point with a random upward velocity, tinted per level and given
   a random scale. */
void explosion_debris_chunk_throw_us(struct Moby *obj, vu0_q *point) {
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern void vec_scale_us(void *, void *, f32);
    extern s32 rand_below_us(s32);
    extern s32 rand_int_us(s32, s32);
    extern u8 *debris_spawn_us(void *,void *,s32,s32,s32,u32,void *,s32,s32,s32,f32,f32);
    vu0_v4 velocity;
    vu0_v4 position;
    union {vu0_v4 temp; DebrisSpawnParams params;} work;
    struct ExplosionVars *state = obj->pvar;
    struct Moby *particle;
    f32 speed, yaw, tilt, scale;
    u32 color;
    s32 low, cheap;
    *(vu0_q *)&position = *point;
    speed = rand_range_us(3.0f, 5.0f) * NTSC_FRAME_TIME * explosion_debris_speed_scale_us;
    yaw = rand_angle_us();
    tilt = rand_range_us(DEG_TO_RAD(25.0f), DEG_TO_RAD(45.0f));
    dir_from_angles_us(&velocity, speed, yaw, tilt);
    if (state->own_gravity == 0) {
        velocity.z = fabs_asm(velocity.z) + rand_range_us(state->height * 2.75f, state->height * 3.75f) * NTSC_FRAME_TIME;
    } else {
        vec_scale_us(&work.temp, state, rand_range_us(state->height * 2.75f, state->height * 3.75f) * NTSC_FRAME_TIME);
        vec_add_ab(&velocity, &work.temp, &velocity);
    }
    if (state->unk_B4 & 0x40) {
        velocity.y *= 0.35f;
    }
    scale = 14.600000381469727f;
    color = 0;
    switch (D_001D545C_003D5BB0) {
    case 32:
        color = rand_below_us(3) ? 0x96B3B4 : 0x699A9C;
        scale = state->unk_A8;
        break;
    case 41: color = rand_below_us(3) ? 0x605129 : 0x5A523E; break;
    case 42: color = rand_below_us(3) ? 0x263438 : 0x273538; break;
    }
    low = 0;
    work.params = (DebrisSpawnParams){explosion_center_smoke_start_size,explosion_center_smoke_end_size,explosion_center_smoke_speed_spread,explosion_ring_scale_min};
    cheap = 0;
    if (frame_load_veldin_us < 0.8f) {
        low = 1;
        if (!(state->unk_B4 & 4) && rand_below_us(3)) cheap = 1;
    }
    particle = debris_spawn_us(&position, &velocity, rand_int_us(120,150), cheap, low, color, &work.params, 0, 40, 60, 1.0f, scale);
    if (particle) {
        f32 r = rand_range_us(explosion_debris_scale_min_us, explosion_debris_scale_max_us);
        particle->scale = particle->pclass->scale * r;
    }
}
/* localdecomp:end func_L01_003D5BB0 */
