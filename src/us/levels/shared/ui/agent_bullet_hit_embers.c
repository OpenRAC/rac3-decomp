#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0035EB20 (src/levels/shared/L01_0035E450.c). */
#include "common.h"
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;
#include "vu0.h"

/* localdecomp:start func_L01_0035DDD0 */
#include "vu0.h"
extern S_38C110v D_L01_001E2A40_0035DDD0;
/* agent_bullet_hit_embers: twenty embers thrown from where an agent's bullet hit. */
void agent_bullet_hit_embers_us(S_38C110v *origin) {
    extern f32 func_00388A28(f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern void func_0037E4B8(void *, f32, f32, f32);
    extern void particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    S_38C110v direction;
    S_38C110v velocity;
    S_38C110v position;
    f32 heading;
    f32 factor, elevation, yaw;
    s32 kind;
    s32 i;
    f32 lifetime_scale;
    vec_sub_ab(&direction, &D_L01_001E2A40_0035DDD0, origin);
    heading = func_00388A28(direction.x, direction.y);
    for (i = 19; i >= 0; i--) {
        factor = func_0037E250(0.5f, 1.0f);
        kind = (s32)rand_range_signed(1.0f, 2.0f);
        func_0037E250(0.05f, 0.2f);
        lifetime_scale = 210000.0f;
        elevation = func_0037E250(0.0f, 1.3962634f);
        yaw = func_00389380(heading, rand_range_signed(0.0f, 1.3962634f));
        func_0037E4B8(&velocity, factor * 0.0166666675f, yaw, elevation);
        position.x = origin->x + rand_range_signed(0.0f, 0.1f);
        position.y = origin->y + rand_range_signed(0.0f, 0.1f);
        position.z = origin->z + rand_range_signed(0.0f, 0.1f);
        particle_spawn_ember_us(&position, &velocity, 30, 127, 0x7F7F7F, kind,
                         func_0037E250(0.05f, 0.2f) * lifetime_scale, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}
/* localdecomp:end func_L01_0035DDD0 */
