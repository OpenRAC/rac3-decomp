#include "common.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L39_00542B88 */
#include "vu0.h"

typedef int Q_00530490 __attribute__((mode(TI)));

extern f32 func_00388770(void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00389468(f32, f32);
extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void hover_vehicle_move(u8 *);
extern void hover_vehicle_collide_move(u8 *);
extern void vehicle_check_fallen(void *, f32);

/* Moves a moby toward its target object (a parent record at +0x384): eases its position and turns
 * its heading with StepAngleTowardTarget, and when the linked flag 2 is set, instead tracks the
 * offset and springs its three rotation angles. */
void hover_vehicle_sync(u8 *a0) {
    vu0_v4 v;
    u8 *g;
    u8 *c;
    u8 *t;
    f32 len;
    f32 sc;
    f32 k;
    f32 ang;

    g = *(u8 **)(a0 + 0x68);
    c = *(u8 **)(g + 0x384);
    if (!(*(s32 *)(c + 0x2F8) & 2)) {
        t = *(u8 **)(c + 0x2D8);
        if (t != 0 && t[0x1A14] == 0 && (*(s32 *)(*(u8 **)(t + 0x2558) + 0x1AC) & 4)) {
            vec_sub_ab(&v, t + 0x4D30, a0 + 0x10);
            len = func_00388770(&v);
            sc = 0.0f;
            if (len < 1.5f) {
                sc = 1.0f;
            } else if (len < 3.0f) {
                sc = 1.75f;
            } else if (len < 5.0f) {
                sc = 2.5f;
            }
            if (0.0f < sc) {
                func_003886E8(&v, &v, sc / 10.0f);
            }
            vec_add_ab(a0 + 0x10, a0 + 0x10, &v);
            *(f32 *)(g+0x368)=*(f32 *)(a0+0x18);
            ang = func_00389468(*(f32 *)(a0 + 0xF8), *(f32 *)(c + 0x208));
            k = 10.0f;
            if (0.7853982f < ang) {
                k = 120.0f;
            }
            StepAngleTowardTarget(a0 + 0xF8, 0, *(f32 *)(t + 0x4D68), k * 0.017453292f * 0.0166666675f);
        } else {
            vec_sub_ba(&v, c + 0x1F0, a0 + 0x10);
            func_003886E8(&v, &v, 0.1f);
            vec_add_ab(a0 + 0x10, a0 + 0x10, &v);
            *(f32 *)(g+0x368)=*(f32 *)(a0+0x18);
            ang = func_00389468(*(f32 *)(a0 + 0xF8), *(f32 *)(c + 0x208));
            k = 10.0f;
            if (0.7853982f < ang) {
                k = 120.0f;
            }
            StepAngleTowardTarget(a0 + 0xF8, 0, *(f32 *)(c + 0x208), k * 0.017453292f * 0.0166666675f);
        }
    }
    if (*(s32 *)(c + 0x2F8) & 2) {
        vec_sub_ab(g+0x290,c+0xB0,a0+0x10);
        *(Q_00530490 *)(c+0x270)=*(Q_00530490 *)(g+0x290);
        *(f32 *)(c+0x310)=func_00388770(g+0x290);
        if (*(f32 *)(c+0x310)<0.0016666668234393f) *(f32 *)(c+0x310)=0.0f;
        hover_vehicle_collide_move(a0);
        vehicle_check_fallen(c,50.0f);
        angle_spring(a0+0xF0,*(f32 *)(c+0x200),c+0x280,0.002036217600107193f,0.009999999776482582f,0.1745329350233078f,0);
        angle_spring(a0+0xF4,*(f32 *)(c+0x204),c+0x284,0.002036217600107193f,0.009999999776482582f,0.1745329350233078f,0);
        angle_spring(a0+0xF8,*(f32 *)(c+0x208),c+0x288,0.002036217600107193f,0.009999999776482582f,0.1745329350233078f,0);
    } else {
        hover_vehicle_move(a0);
    }
}
/* localdecomp:end func_L39_00542B88 */
