#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00449088 */
typedef struct { vu0_v4 a; vu0_v4 b; } Rec_446480;
typedef struct { u8 pad[0x10]; f32 f10; } Hdr_446480;
extern u8 D_L01_001D66B0;
__asm__(".extern D_L01_001D66B0, 16");
extern u8 *D_L01_00221098[];
extern s32 func_003C2B88(void *, s32);
extern Hdr_446480 *func_00382348(void *);
extern s32 func_L01_00447938(void *, s32, void *, void *, f32);
extern void func_00382580(void *, f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CDF8(void *, void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CE68(void *, void *);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns a frame's flame particles over a moby: one per collision volume record in the
   scratchpad, or else up to 8 at random points in its class volumes, living longer where they
   lie along the direction at +0xE0. Without records, nothing happens when the word at +0x10 of
   its damage record exceeds 5. */
void func_L01_00449088(u8 *moby, s32 unused, void *mask) {
    vu0_v4 position;
    vu0_v4 offset;
    vu0_v4 point;
    vu0_v4 points[8];
    s32 volume_count;
    s32 point_count;

    volume_count = func_003C2B88(moby, 0);
    if (volume_count != 0) {
        volatile Rec_446480 *scratch = (volatile Rec_446480 *)0x70000000;
        Rec_446480 *volume = (Rec_446480 *)scratch;
        s32 i;
        for (i = 0; i < volume_count; i++, volume++) {
            u8 *particle;
            if (volume->b.w == 0.0f) {
                position = volume->a;
                position.w = 1.0f;
                func_00382580(&offset, 0.0f, volume->a.w);
                vec_add_ab(&position, &position, &offset);
                {
                s32 life = (func_00382498(10, 20) * 5 + 2) / 6;
                s32 spin = func_00382498(-10, 10);
                particle = func_L01_0046FB40(&position, &D_L01_001D66B0, life, 0x808080, spin, 0x40, 0, 0,
                                      volume->a.w * 189000.0f, volume->a.w * 420000.0f,
                                      func_003824E0(-4.0f, -10.0f) * 0.0004000000189f);
                }
                if (particle != 0) {
                    if (func_00382468(3) != 0) {
                        particle[2] = D_L01_00221098[0x16C / 4][4];
                        particle[3] = func_00382468(4) != 0 ? 0x44 : 0x48;
                    } else {
                        particle[2] = *D_L01_00221098[0x16C / 4];
                        particle[3] = 0x48;
                    }
                }
            } else {
                position = volume->a;
                offset = volume->b;
                position.w = 1.0f;
                offset.w = 1.0f;
                func_0038CDF8(&point, &position, &offset, func_003824E0(0.0f, 1.0f));
                point.x += func_003824E0(-volume->a.w * 0.4f, volume->a.w * 0.4f);
                point.y += func_003824E0(-volume->a.w * 0.4f, volume->a.w * 0.4f);
                point.z += func_003824E0(-volume->a.w * 0.4f, volume->a.w * 0.4f);
                {
                s32 life = (func_00382498(10, 20) * 5 + 2) / 6;
                s32 spin = func_00382498(-10, 10);
                particle = func_L01_0046FB40(&point, &D_L01_001D66B0, life, 0x808080, spin, 0x40, 0, 0,
                                      volume->a.w * 189000.0f, volume->a.w * 420000.0f,
                                      func_003824E0(-4.0f, -10.0f) * 0.0004000000189f);
                }
                if (particle != 0) {
                    if (func_00382468(3) != 0) {
                        particle[2] = D_L01_00221098[0x16C / 4][4];
                        particle[3] = func_00382468(4) != 0 ? 0x44 : 0x48;
                    } else {
                        particle[2] = *D_L01_00221098[0x16C / 4];
                        particle[3] = 0x48;
                    }
                }
            }
        }
    } else {
        Hdr_446480 *record = func_00382348(moby);
        if (record != 0 && record->f10 > 5.0f) {
            return;
        }
        point_count = func_L01_00447938(moby, 8, points, mask, 6.0f);
        if (point_count != 0) {
            s32 i;
            for (i = 0; i < point_count; i++) {
                s32 extra_life;
                s32 j;
                vec_sub_ba(&position, &points[i], moby + 0x10);
                func_0038CEA8(&position);
                func_0038CE20(&position, &position, 0.8f);
                vec_add_ab(&points[i], &position, moby + 0x10);
                func_0038CF68(&offset, &position, 1.0f);
                {
                    f32 d = func_0038CE68(&offset, moby + 0xE0);
                    extra_life = (s32)(d * d * d * d * d * d * 20.0f);
                }
                for (j = 0; j >= 0; j--) {
                    u8 *particle;
                    {
                s32 life = ((func_00382498(10, 20) + extra_life) * 5 + 2) / 6;
                    s32 spin = func_00382498(-10, 10);
                    particle = func_L01_0046FB40(&points[i], &D_L01_001D66B0, life, 0x808080, spin, 0x40, 0, 0,
                                          63000.004f, 210000.0f,
                                          func_003824E0(-4.0f, -10.0f) * 0.0004000000189f);
                }
                    if (particle != 0) {
                        if (func_00382468(3) != 0) {
                            particle[2] = D_L01_00221098[0x16C / 4][4];
                            particle[3] = func_00382468(4) != 0 ? 0x44 : 0x48;
                        } else {
                            particle[2] = *D_L01_00221098[0x16C / 4];
                            particle[3] = 0x48;
                        }
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00449088 */
