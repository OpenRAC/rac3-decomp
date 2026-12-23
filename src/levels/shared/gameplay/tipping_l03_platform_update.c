#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B0F10 */
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_set_facing_target(u8 *a0);
extern void moby_set_state(void *, s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void tipping_platform_tilt(u8 *);

/* Update of a tipping platform (probably): on the first frame records its facing and a point
   ahead of it; afterwards it turns toward that point and tips under the hero. */
void tipping_l03_platform_update(u8 *moby) {
    u8 *vars;
    vu0_v4 to_target;
    f32 target_yaw;

    vars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        *(vu0_q *)(vars + 0x20) = *(vu0_q *)(moby + 0xC0);
        moby_set_facing_target(moby);
        if (*(s16 *)(moby + 0xAA) == 0x1DD1) {
            *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        vec_sub_ba(&to_target, vars + 0x10, moby + 0x10);
        target_yaw = fast_atan2(to_target.x, to_target.y);
        angle_approach(moby + 0xF8, target_yaw, vars, 0.0012566372f, 0.0025132743f, 0.14660767f, 0);
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        tipping_platform_tilt(moby);
        break;
    }
}
/* localdecomp:end func_L03_003B0F10 */

/* localdecomp:start func_L03_003B1018 */
extern u8 hero[];
extern f32 vec3_dot(void *, void *);
extern f32 spring_step_scalar(f32 *x, f32 *y, f32 a, f32 b, f32 c);
extern void vec_rotate_axis(void *, void *, void *, f32);

/* While the hero stands on the moby, springs its pitch toward a tilt set by where he stands and
   carries him round with it; otherwise springs it back level. */
void tipping_platform_tilt(u8 *moby) {
    u8 *vars;
    vu0_v4 to_hero;
    vu0_v4 offset;
    f32 tilt;
    u8 *ratchet;

    ratchet = hero;
    vars = *(u8 **)(moby + 0x68);
    if (*(u8 **)(ratchet + 0x35C) == moby && *(s32 *)(ratchet + 0x360) != 0) {
        vec_sub_ba(&to_hero, ratchet + 0x80, moby + 0x10);
        tilt = vec3_dot(&to_hero, moby + 0xC0) * 0.34906584f;
        if (*(s32 *)(vars + 8) != 0 && tilt < 0.08726646f && -0.08726646f < tilt) {
            *(s32 *)(vars + 8) = 0;
            *(f32 *)(vars + 4) = (0.0f < tilt) ? 0.013962635f : -0.013962635f;
        }
        tilt = spring_step_scalar((f32 *)(moby + 0xF4), (f32 *)(vars + 4), tilt, 1.0f, 0.96f);
        vec_sub_ba(&offset, hero + 0x80, moby + 0x10);
        vec_rotate_axis(&offset, &offset, moby + 0xD0, tilt);
        vec_add_ba(hero + 0x80, &offset, moby + 0x10);
    } else {
        spring_step_scalar((f32 *)(moby + 0xF4), (f32 *)(vars + 4), 0.0f, 1.0f, 0.96f);
        *(s32 *)(vars + 8) = 1;
    }
}
/* localdecomp:end func_L03_003B1018 */
