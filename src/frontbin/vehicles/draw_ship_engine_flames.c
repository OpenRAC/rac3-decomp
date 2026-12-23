#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003C0720();


typedef int Q_3BAE98 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BAE98;
extern f32 D_001D8E60;
extern f32 D_001D8FC8;
extern s32 D_001D8F94;
extern s32 D_001D8E80;
extern s32 D_001D8F9C;
extern s32 D_001D8F98;
extern f32 D_001D8FA0;
extern f32 D_001D8FA4;
extern f32 D_001D8FA8;
extern f32 D_001D8FAC;
extern f32 D_001D8FB8;
extern f32 D_001D8FBC;
extern f32 D_001D8FC0;
extern f32 D_001D8FC4;
extern s32 D_001D8FB0;
extern s32 D_001D8FB4;
extern s32 D_001D8F90;
extern f32 D_001DA334;
extern s32 D_001D9D00;
extern void func_003A9440(s32, unsigned long);
extern void func_0038C750(void);
extern void func_0038D028();
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_0038CE20(f32 *, void *, f32);
extern void func_003D9740(void *, s32, s32, s32, s32, f32);
/* localdecomp:start func_003C03A8 */
/* from the NTSC decomp's func_003C0658 (the US draft in nonmatching/boot_elf/) */
#include "vu0.h"
__asm__(".extern D_001D8E60, 4");
__asm__(".extern D_001D8FC8, 4");
__asm__(".extern D_001D8F94, 4");
__asm__(".extern D_001D8E80, 4");
__asm__(".extern D_001D8F9C, 4");
__asm__(".extern D_001D8F98, 4");
__asm__(".extern D_001D8FA0, 4");
__asm__(".extern D_001D8FA4, 4");
__asm__(".extern D_001D8FA8, 4");
__asm__(".extern D_001D8FAC, 4");
__asm__(".extern D_001D8FB8, 4");
__asm__(".extern D_001D8FBC, 4");
__asm__(".extern D_001D8FC0, 4");
__asm__(".extern D_001D8FC4, 4");
__asm__(".extern D_001D8FB0, 4");
__asm__(".extern D_001D8FB4, 4");
__asm__(".extern D_001D8F90, 4");
extern s32 D_001DA338;
extern f32 D_001DA334;
extern s32 D_001D9D00;
extern void func_003C2EC0();
extern void func_003A9440(s32, unsigned long);
extern void func_0038C750(void);
extern void func_0038D028();
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_0038CE20(f32 *, void *, f32);
extern void func_003D9740(void *, s32, s32, s32, s32, f32);
/* When the flame strength is above a threshold, draws the animated flames at four points of a
   moby: layered textured shapes whose length, width, color and alpha change as they travel. The
   two points with odd index run half a cycle out of step. */
void func_003C03A8(void *moby) {
    V4_3BAE98 m0[3];
    V4_3BAE98 nozzle_pos;
    V4_3BAE98 m40[3];
    V4_3BAE98 m70;
    V4_3BAE98 moby_matrix[4];
    f32 strength, scroll, age, side_scale, length_scale;
    s32 i, j, n, color, alpha, lo;
    u8 odd;
    strength = D_001DA334 / (D_001D8E60 * 0.020000001f);
    if (D_001D8FC8 < strength) {
        func_003C2EC0(moby, 0, moby_matrix);
        strength = 1.0f;
        scroll = (f32)(D_001D9D00 % D_001D8F94) / (f32)D_001D8F94;
        func_003A9440(8, 0);
        func_003A9440(0x14, 0xFF9000000260UL);
        func_003A9440(0x47, 0x533F1);
        func_0038C750();
        for (i = 0; i < 4; i++) {
            m0[0] = moby_matrix[1];
            m0[1] = moby_matrix[2];
            m0[2] = moby_matrix[0];
            func_0038D028(&nozzle_pos, (V4_3BAE98 *)&D_001D8E80 + i, moby_matrix);
            for (j = 0; j < D_001D8F9C; j++) {
                n = D_001D8F98;
                age = (f32)((D_001DA338 + n / D_001D8F9C * j) % n) / (f32)n;
                odd = i & 1;
                if (odd) {
                    age += 0.5f;
                    if (1.0f < age) age -= 1.0f;
                }
                age = age * age;
                if (i < 2) {
                    length_scale = (D_001D8FA4 - D_001D8FA0) * age * strength + D_001D8FA0;
                    side_scale = (D_001D8FAC - D_001D8FA8) * age + D_001D8FA8;
                } else {
                    length_scale = (D_001D8FBC - D_001D8FB8) * age * strength + D_001D8FB8;
                    side_scale = (D_001D8FC4 - D_001D8FC0) * age + D_001D8FC0;
                }
                color = func_0038DBD8(D_001D8FB0, D_001D8FB4, age);
                lo = color & 0xFFFFFF;
                alpha = (s32)((f32)((u32)(color & 0xFF000000) >> 24) * strength);
                color = lo | (alpha << 24);
                func_0038CE20((f32 *)&m40[0], &m0[0], side_scale);
                func_0038CE20((f32 *)&m40[1], &m0[1], side_scale);
                func_0038CE20((f32 *)&m40[2], &m0[2], length_scale);
                vec_sub_ab(&m70, &nozzle_pos, &m40[2]);
                func_003D9740(m40, D_001D8F90, color, 4, 1, scroll + age + (f32)(i & 1) * 0.5f);
            }
        }
        func_003A9440(0x47, 0x5360B);
    }
}
/* localdecomp:end func_003C03A8 */

/* localdecomp:start func_003C0720 */
/* from boot_elf func_003C0AD8 (twin), callees renamed through config/frontend_pairs.tsv */
#include "vu0.h"
extern f32 D_001DA340;
extern u8 D_001DA33C;
extern s32 D_001D8E40;
__asm__(".extern D_001D8E40, 4");
extern vu0_v4 D_00222400[];
extern void func_003C09E8(void *);
extern void func_00389D60(void (*)(), s32);
extern void func_003C2EC0();
extern f32 func_0038CEA8(void *);
extern f32 func_003824E0(f32, f32);
extern void func_003BF988(void *, void *, void *);
/* Update function of the class 0x1E01 moby: queues its effect drawing, computes a fade for when
   it is far from the camera relative to its size, and spawns two exhaust particles. */
void func_003C0720(u8 *moby) {
    vu0_v4 matrix[4], to_camera, exhaust_position, exhaust_velocity;
    vu0_v4 *exhaust_offsets;
    vu0_v4 *velocity, *position;
    f32 scale, relative_distance;
    s32 i;
    func_00389D60(func_003C09E8,(s32)moby);
    func_003C2EC0(moby,0,(u8 *)matrix);
    D_001DA33C=0;
    *(f32 *)(&D_001DA33C+4)=1.0f;
    scale=func_0038CEA8(matrix);
    vec_sub_ab(&to_camera,moby+0x10,D_00222400);
    relative_distance=func_0038CEA8(&to_camera)/scale;
    /* The fade goes from 1 at a ratio of 20 down to 0 at 60. */
    if(relative_distance>20.0f) {
        D_001DA33C=1;
        *(f32 *)(&D_001DA33C+4)=1.0f-(relative_distance-20.0f)/40.0f;
        if(*(f32 *)(&D_001DA33C+4)<0.0f) *(f32 *)(&D_001DA33C+4)=0.0f;
    }
    velocity=&exhaust_velocity;
    position=&exhaust_position;
    exhaust_offsets=(vu0_v4 *)&D_001D8E40;
    for(i=1;i>=0;i--) {
        func_0038D028(position,exhaust_offsets++,matrix);
        exhaust_velocity.x=0;
        exhaust_velocity.y=0;
        exhaust_velocity.z=func_003824E0(0.007f,0.015f);
        func_003BF988(moby,position,velocity);
    }
}
/* localdecomp:end func_003C0720 */
