#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/shared_enemies_records.h"

/* NTSC-U version of `moby_bank_to_velocity`. Constants changed from PAL to NTSC-U: 0.12 -> 0.1. */
/* localdecomp:start func_L02_003A1AB8 */
extern f32 flying_enemy_max_bank_degrees_us;
__asm__(".extern D_L02_001DDD58, 4");
extern f32 D_L02_001DDD5C;
__asm__(".extern D_L02_001DDD5C, 4");
extern f32 D_L02_001DDD60;
__asm__(".extern D_L02_001DDD60, 4");
extern f32 vec3_dot_us(void *, void *);

/*
 * Banks a moby into its sideways motion: moves its x angle toward a lean proportional to the
 * velocity along its left axis, full lean at 0.1 units a frame, after first pushing it against the
 * turn rate.
 */
void moby_bank_to_velocity_us(struct FlyingEnemyEndRecord *obj, void *other, f32 x) {
    f32 s;
    f32 r;
    f32 t;

    s = flying_enemy_max_bank_degrees_us * DEG_TO_RAD(1.0f);
    obj->unk_F0 = obj->unk_F0 - x * D_L02_001DDD5C * D_L02_001DDD60;
    r = vec3_dot_us(other, obj->unk_D0) / 0.100000009f;
    if (r < 1.0f) {
        t = s * (vec3_dot_us(other, obj->unk_D0) / 0.100000009f);
    } else {
        t = s;
    }
    obj->unk_F0 = obj->unk_F0 * (1.0f - D_L02_001DDD60) + t * D_L02_001DDD60;
}
/* localdecomp:end func_L02_003A1AB8 */
