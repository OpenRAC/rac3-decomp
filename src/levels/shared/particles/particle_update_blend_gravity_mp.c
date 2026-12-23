#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D5840 */
#include "vu0.h"

typedef struct BlendGravityUpVector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) BlendGravityUpVector;

extern s32 timer_tick_short(void *);
extern void particle_free(void *);
extern s32 colour_lerp(s32, s32, f32);
extern void vec_copy_unless_flag_mp(void *, void *);
extern void gravity_up_mp(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 non_flat_gravity_mp;
__asm__(".extern D_L39_002429BC, 16");

/* Updates a type 127 particle: blends its color over its life, moves it by its velocity, applies
   gravity, and advances its roll and size. Frees it when its lifetime ends. */
void particle_update_blend_gravity_mp(u8 *particle) {
    BlendGravityUpVector up;
    u8 *data;
    u8 *position;

    if (timer_tick_short(particle + 0xA)) {
        particle_free(particle);
        return;
    }
    data = particle + 0x20;
    position = particle + 0x10;
    *(s32 *)(particle + 4) = colour_lerp(*(s32 *)(data + 0x1C), *(s32 *)(data + 0x18), (f32)*(s16 *)(particle + 0xA) * *(f32 *)(data + 0xC));
    vec_add_ab(particle + 0x10, particle + 0x10, particle + 0x20);
    vec_copy_unless_flag_mp(position, position);
    if (non_flat_gravity_mp == 0) {
        *(f32 *)(data + 8) -= (f32)*(s16 *)(data + 0x16) * 0.0078125f * 0.00040000002f;
    } else {
        gravity_up_mp(0, position, &up);
        vec_set_length(&up, &up, -((f32)*(s16 *)(data + 0x16) * 0.0078125f * 0.00040000002f));
        vec_add_ab(particle + 0x10, particle + 0x10, &up);
    }
    particle[8] += data[0x14];
    *(f32 *)(particle + 0xC) += *(f32 *)(data + 0x10);
}
/* localdecomp:end func_L39_005D5840 */
