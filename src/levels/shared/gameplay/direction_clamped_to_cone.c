#include "common.h"

/* localdecomp:start func_L39_005FFB78 */
#include "vu0.h"
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D098(f32);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(f32 *, void *, f32);

/* Writes to out the direction from v to the object's point at +0x12B0, limited to an angle of y
   radians from its axis at +0x3B0, with length x. */
void func_L39_005FFB78(u8 *hero, f32 *out, void *from, f32 length, f32 unused_f13, f32 max_angle) {
    f32 axis[4];
    f32 cos_angle;

    vec_sub_ba(out, hero + 0x12B0, from);
    func_0038CF68(out, out, 1.0f);
    cos_angle = func_0038CE68(out, hero + 0x3B0);
    if (cos_angle < func_0038D098(max_angle)) {
        func_0038CE90(axis, out, hero + 0x3B0);
        func_0038D890(out, hero + 0x3B0, axis, max_angle);
        func_0038CF68(out, out, length);
    } else {
        func_0038CE20(out, out, length);
    }
}
/* localdecomp:end func_L39_005FFB78 */
