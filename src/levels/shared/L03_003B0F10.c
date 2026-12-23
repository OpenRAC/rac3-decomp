#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B0F10 */
extern void func_0038D308(void *, void *);
extern void func_L03_003B11A8(u8 *a0);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern void func_L03_003B1018(u8 *);

/* Update of a tipping platform (probably): on the first frame records its facing and a point
   ahead of it; afterwards it turns toward that point and tips under the hero. */
void func_L03_003B0F10(u8 *moby) {
    u8 *vars;
    vu0_v4 to_target;
    f32 target_yaw;

    vars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        func_0038D308(moby + 0xC0, moby + 0xF0);
        *(vu0_q *)(vars + 0x20) = *(vu0_q *)(moby + 0xC0);
        func_L03_003B11A8(moby);
        if (*(s16 *)(moby + 0xAA) == 0x1DD1) {
            *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        vec_sub_ba(&to_target, vars + 0x10, moby + 0x10);
        target_yaw = func_0038D160(to_target.x, to_target.y);
        func_L01_00448890(moby + 0xF8, target_yaw, vars, 0.0012566372f, 0.0025132743f, 0.14660767f, 0);
        func_0038D308(moby + 0xC0, moby + 0xF0);
        func_L03_003B1018(moby);
        break;
    }
}
/* localdecomp:end func_L03_003B0F10 */

/* localdecomp:start func_L03_003B1018 */
extern u8 D_001A4BE0[];
extern f32 func_0038CE68(void *, void *);
extern f32 func_L03_00435A08(f32 *x, f32 *y, f32 a, f32 b, f32 c);
extern void func_0038D890(void *, void *, void *, f32);

/* While the hero stands on the moby, springs its pitch toward a tilt set by where he stands and
   carries him round with it; otherwise springs it back level. */
void func_L03_003B1018(u8 *moby) {
    u8 *vars;
    vu0_v4 to_hero;
    vu0_v4 offset;
    f32 tilt;
    u8 *hero;

    hero = D_001A4BE0;
    vars = *(u8 **)(moby + 0x68);
    if (*(u8 **)(hero + 0x35C) == moby && *(s32 *)(hero + 0x360) != 0) {
        vec_sub_ba(&to_hero, hero + 0x80, moby + 0x10);
        tilt = func_0038CE68(&to_hero, moby + 0xC0) * 0.34906584f;
        if (*(s32 *)(vars + 8) != 0 && tilt < 0.08726646f && -0.08726646f < tilt) {
            *(s32 *)(vars + 8) = 0;
            *(f32 *)(vars + 4) = (0.0f < tilt) ? 0.013962635f : -0.013962635f;
        }
        tilt = func_L03_00435A08((f32 *)(moby + 0xF4), (f32 *)(vars + 4), tilt, 1.0f, 0.96f);
        vec_sub_ba(&offset, D_001A4BE0 + 0x80, moby + 0x10);
        func_0038D890(&offset, &offset, moby + 0xD0, tilt);
        vec_add_ba(D_001A4BE0 + 0x80, &offset, moby + 0x10);
    } else {
        func_L03_00435A08((f32 *)(moby + 0xF4), (f32 *)(vars + 4), 0.0f, 1.0f, 0.96f);
        *(s32 *)(vars + 8) = 1;
    }
}
/* localdecomp:end func_L03_003B1018 */
