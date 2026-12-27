#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `vehicle_aim_shell` in
 * src/levels/24_insomniac_museum/vehicles/vehicle_seat_hero.c. Constants changed from PAL to
 * NTSC-U: 0.02 -> 0.0166667; 0.0004 -> 0.000277778.
 */
extern f32 angle_add_us(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern f32 vehicle_shell_speed_us;
extern f32 vehicle_shell_gravity_us;

/* localdecomp:start func_L24_0034F270 */
#include "vu0.h"
extern s32 throw_landing_find_us(f32, void *, void *, void *, void *, void *, s32, s32);
__asm__(".extern D_L24_001DD518, 4");
__asm__(".extern D_L24_001DD51C, 4");

/* Computes a throw velocity from the moby's tuning (`point_in_cuboid` and angle fields), takes the
 * point of joint 2 with `moby_point_position`, and stores the result of throw_landing_find at offset 0x1A4
 * of the moby's data. */
void vehicle_aim_shell_us(struct Moby *obj) {
    struct Vehicle2Vars *s = obj->pvar;
    f32 out[4];
    f32 a[4];
    f32 b[4];
    f32 k;

    *(vu0_q *)a = 0;
    qzero(b);
    b[2] = angle_add_us(s->angle, obj->rotation.z);
    b[1] = s->unk_148;
    k = vehicle_shell_speed_us * 0.0166666675f;
    func_00382760(a, k, angle_add_us(s->angle, obj->rotation.z), -s->unk_148);
    vec_add_ba(a, a, &s->unk_100);
    moby_point_position_us(obj, 2, out);
    s->unk_1A4 = throw_landing_find_us(vehicle_shell_gravity_us * 0.000277777785f, out, a, &s->out_direction, s->unk_180, obj, 0, 0);
}
/* localdecomp:end func_L24_0034F270 */
