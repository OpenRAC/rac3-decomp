#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* declared by functions of L39_005CDCF0.c, which this file was cut from */
extern s32 timer_tick_short(void *);
extern s32 colour_lerp(s32, s32, f32);
extern void particle_free(u8 *);

/* localdecomp:start func_L39_005CDFD8 */
#include "vu0.h"
extern s32 timer_tick_short(void *);
extern void particle_free(u8 *);
extern s32 colour_lerp(s32, s32, f32);

/* Updates a type 60 particle: moves it by its velocity (relative to its target in follow mode
   1), frees it when it leaves the 2 to 1021 world box or its lifetime ends, and fades its alpha
   out once under 250 frames remain. */
void particle_update_drift_follow_mp(u8 *particle) {
    vu0_v4 velocity;
    vu0_v4 target_pos;
    u8 *data = particle + 0x20;
    s32 life;

    velocity.w = 0.0f;
    velocity.x = *(f32 *)(particle + 0x20);
    velocity.y = *(f32 *)(data + 4);
    velocity.z = *(f32 *)(data + 8);
    if (*(s32 *)(data + 0x1C) == 1) {
        vu0_v4 *target = *(vu0_v4 **)(data + 0xC);

        qzero(&target_pos);
        if (target != 0) {
            target_pos = target[1];
        }
        *(f32 *)(particle + 0x10) = target_pos.x + *(f32 *)(data + 0x10);
        *(f32 *)(particle + 0x14) = target_pos.y + *(f32 *)(data + 0x14);
        *(f32 *)(particle + 0x18) = target_pos.z + *(f32 *)(data + 0x18);
        vec_add_ab(particle + 0x10, particle + 0x10, &velocity);
        *(f32 *)(data + 0x10) = *(f32 *)(particle + 0x10) - target_pos.x;
        *(f32 *)(data + 0x14) = *(f32 *)(particle + 0x14) - target_pos.y;
        *(f32 *)(data + 0x18) = *(f32 *)(particle + 0x18) - target_pos.z;
    } else {
        vec_add_ab(particle + 0x10, particle + 0x10, &velocity);
    }
    if (*(f32 *)(particle + 0x10) < 2.0f || 1021.0f < *(f32 *)(particle + 0x10) ||
        *(f32 *)(particle + 0x14) < 2.0f || 1021.0f < *(f32 *)(particle + 0x14) ||
        *(f32 *)(particle + 0x18) < 2.0f || 1021.0f < *(f32 *)(particle + 0x18) ||
        timer_tick_short(particle + 0xA) != 0) {
        particle_free(particle);
        return;
    }
    life = *(s16 *)(particle + 0xA);
    if (life < 250) {
        *(s32 *)(particle + 4) = colour_lerp(*(s32 *)(particle + 4) & 0xFFFFFF, *(s32 *)(particle + 4), (f32)(life - 1) / (f32)life);
    }
}
/* localdecomp:end func_L39_005CDFD8 */
