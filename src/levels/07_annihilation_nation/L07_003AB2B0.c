#include "common.h"

/* localdecomp:start func_L07_003AB2B0 */
#include "vu0.h"

typedef struct {
    u8 pad[0x18];
    u8 kind;
    u8 flags;
    u16 id;
    u8 rest[0x14];
} Hit_003AB2B0;

typedef struct {
    u8 pad[0x18];
    u8 *object;
    s32 result;
    vu0_v4 position;
} HitResult_003AB2B0;

extern HitResult_003AB2B0 D_L07_001E8C00;
extern u8 *D_001A71A0[];

/* Deals the beam's damage: casts a line from the firing arm along the current beam, shortens the
   beam to where it hits and notes in pvars when it hits the hero. A hit moby of class 0x186D is
   put into state 4. */
void func_L07_003AB2B0(void *moby_ptr) {
    extern void func_003C2F58(u8 *, s32, f32 *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_00446760(void *, void *, s32, f32, void *);
    extern void func_L01_004CB320(void);
    extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
    extern void func_L01_004CB358(void);
    extern f32 func_0038CF00(void *, void *);
    vu0_v4 start, end, direction;
    Hit_003AB2B0 hit;
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 result;
    f32 fraction, full_length;

    func_003C2F58(moby, pvars[0x533], &start.x);
    if (*(f32 *)(pvars + 0x538) == 1.0f) {
        *(vu0_q *)&end = *(vu0_q *)(pvars + 0x520);
    } else {
        vec_sub_ba(&end, pvars + 0x520, &start);
        func_0038CE20(&end, &end, *(f32 *)(pvars + 0x538));
        vec_add_ab(&end, &start, &end);
    }
    vec_sub_ab(&direction, &end, &start);
    direction.z = 0.0f;
    func_0038CF68(&direction, &direction, 1.0f);
    direction.z = 1.0f;
    direction.w = 5627.9248046875f;
    func_L01_00446760(&hit, moby, 0x10001, (f32)pvars[0x44], &direction);
    hit.kind = 5;
    hit.id = *(u16 *)(moby + 0xAA);
    hit.flags = 2;
    func_L01_004CB320();
    result = func_003D3CB0(&start, &end, 0, moby, &hit);
    if (result != 0) {
        u8 *hit_moby = D_L07_001E8C00.object;
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    func_L01_004CB358();
    if (result != 0) {
        fraction = func_0038CF00(&start, &D_L07_001E8C00.position);
        full_length = func_0038CF00(&start, pvars + 0x520);
        fraction /= full_length;
        *(f32 *)(pvars + 0x538) = fraction;
        if (fraction > 1.0f) {
            *(f32 *)(pvars + 0x538) = 1.0f;
        }
        if (D_L07_001E8C00.object == D_001A71A0[0]) {
            pvars[0x532] = 1;
        }
    }
}
/* localdecomp:end func_L07_003AB2B0 */
