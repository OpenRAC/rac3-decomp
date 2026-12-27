#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

#include "vu0.h"
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void moby_point_position_us(void *, s32, void *);

/* localdecomp:start func_L24_0034ECE0 */
#include "vu0.h"
extern s32 lobbed_shell_spawn_us(void *, void *, void *, s32, s32, f32, f32, f32, f32);
__asm__(".extern D_L24_001DD518, 4");
__asm__(".extern D_L24_001DD51C, 4");
__asm__(".extern D_L24_001DD520, 4");
__asm__(".extern D_L24_001DD524, 2");
extern f32 vehicle_shell_speed_us;
extern f32 vehicle_shell_gravity_us;
extern f32 vehicle_shell_damage_us;
extern u16 vehicle_shell_fire_delay_us;

/* Builds a position from the moby's angles and offsets stored in its vars, takes a joint position
 * of the moby, and calls `lobbed_shell_spawn_us` with it, storing a timer when that returns nonzero. */
void vehicle_fire_shell_us(struct Moby *obj) {
    struct Vehicle2Vars *s = obj->pvar;
    f32 out[4];
    f32 a[4];
    f32 b[4];
    f32 k;

    *(vu0_q *)a = 0;
    qzero(b);
    b[2] = angle_add_us(s->angle, obj->rotation.z);
    b[1] = s->unk_148;
    k = vehicle_shell_speed_us * 0.016666668f;
    dir_from_angles_us(a, k, angle_add_us(s->angle, obj->rotation.z), -s->unk_148);
    vec_add_ab(a, a, &s->unk_100);
    moby_point_position_us(obj, 2, out);
    if (lobbed_shell_spawn_us(out, obj, a, 2, 3, vehicle_shell_gravity_us, vehicle_shell_damage_us, 2.0f, 2.0f) != 0) {
        s->vehicle_shell_fire_delay = vehicle_shell_fire_delay_us;
    }
}
/* localdecomp:end func_L24_0034ECE0 */
