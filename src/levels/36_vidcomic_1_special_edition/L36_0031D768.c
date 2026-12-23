#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L36_0031D768 */
#include "vu0.h"
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, u8 *, s32);
extern s32 func_0038CAD0(u8 *);
extern void func_L36_0031D878(u8 *);
extern u8 D_L36_001E9540[];
/* Moves the bomb by its velocity and applies gravity. It explodes when its path hits a moby or
   solid surface, or when its timer runs out. */
void func_L36_0031D768(u8 *moby) {
    u8 *velocity = *(u8 **)(moby + 0x68);
    vu0_v4 old_pos;
    vu0_v4 gravity;
    u8 *pos;
    u8 *hit;
    if (velocity != 0) {
        pos = moby + 0x10;
        {
            vu0_q qp, qd, qs;
            __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)pos));
            old_pos = *(vu0_v4 *)pos;
            __asm__("vmr32.xyzw %0, $vf0" : "=j"(qd));
            __asm__("lqc2 %0, %1" : "=j"(qs) : "m"(*(vu0_v4 *)velocity));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qs) : "j"(qs), "j"(qp));
            __asm__("sqc2 %1, %0" : "=m"(gravity) : "j"(qd));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)pos) : "j"(qs));
        }
        func_0038CE20(&gravity, &gravity, 0.0044f);
        vec_sub_ab(velocity, velocity, &gravity);
        if (func_003D3CB0(&old_pos, pos, 0x10, moby, 0) != 0) {
            hit = D_L36_001E9540;
            if (*(s32 *)(hit + 0x18) != 0 || *(s32 *)(hit + 0x1C) > 0) {
                *(vu0_q *)pos = *(vu0_q *)(hit + 0x20);
                *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + 1.0f;
                func_L36_0031D878(moby);
            }
        } else if (func_0038CAD0(velocity + 0x18) != 0) {
            func_L36_0031D878(moby);
        }
    }
}
/* localdecomp:end func_L36_0031D768 */

/* localdecomp:start func_L36_0031D878 */
__asm__(".extern D_L36_001DC7C8, 4");
__asm__(".extern D_L36_001DC7CC, 4");
__asm__(".extern D_L36_001DC7D0, 4");
__asm__(".extern D_L36_001DC7D4, 4");
__asm__(".extern D_L36_001DC7D8, 4");
__asm__(".extern D_L36_001DC7DC, 4");
__asm__(".extern D_L36_001DC7E0, 2");
__asm__(".extern D_L36_001DC7E4, 2");
__asm__(".extern D_L36_001DC7E8, 2");
__asm__(".extern D_L36_001DC7EC, 2");
__asm__(".extern D_L36_001DC7F0, 2");
__asm__(".extern D_L36_001DC7C0, 4");
__asm__(".extern D_L36_001DC7BC, 4");
__asm__(".extern D_L36_001DC7B8, 4");
extern f32 D_L36_001DC7C8;
extern s32 D_L36_001DC7CC;
extern s32 D_L36_001DC7D0;
extern s32 D_L36_001DC7D4;
extern s32 D_L36_001DC7D8;
extern s32 D_L36_001DC7DC;
extern s16 D_L36_001DC7E0;
extern s16 D_L36_001DC7E4;
extern s16 D_L36_001DC7E8;
extern s16 D_L36_001DC7EC;
extern s16 D_L36_001DC7F0;
extern f32 D_L36_001DC7C0;
extern f32 D_L36_001DC7BC;
extern f32 D_L36_001DC7B8;
extern u8 D_001A4C60[];
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446760(void *, u8 *, s32, f32, void *);
extern s32 func_003D4D00(u8 *, s32, u8 *, void *, f32);
extern void func_003C2880(u8 *);
extern s32 func_L01_003303B8(f32, f32, f32, f32, u8 *, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Explodes the bomb: spawns the explosion, damages what is around it with a push toward the
   hero's side, and removes the moby. */
void func_L36_0031D878(u8 *moby) {
    u8 hit_record[0x30];
    vu0_v4 push;
    func_L01_003303B8(D_L36_001DC7C8, 0.0f, 0.0f, 0.0f, 
                      moby + 0x10, D_L36_001DC7CC, D_L36_001DC7D0, D_L36_001DC7D4, D_L36_001DC7D8, D_L36_001DC7DC, D_L36_001DC7E0, D_L36_001DC7E4,
                      D_L36_001DC7E8, D_L36_001DC7EC, D_L36_001DC7F0, 0, 1, 0, 0, 0,
                      0x804020, 0x806040, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F804020, 0x28802020, 0x602010, 0);
    vec_sub_ab(&push, D_001A4C60, moby + 0x10);
    func_0038CF68(&push, &push, D_L36_001DC7C0);
    func_L01_00446760(hit_record, moby, 0x10001, D_L36_001DC7BC, &push);
    func_003D4D00(moby + 0x10, 0x10001, moby, hit_record, D_L36_001DC7B8);
    func_003C2880(moby);
}
/* localdecomp:end func_L36_0031D878 */
