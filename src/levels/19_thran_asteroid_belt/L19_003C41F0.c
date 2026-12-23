#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_003C41F0 */
typedef int u128_t_3C41F0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C41F0;
__asm__(".extern D_L19_001DE908, 4");
__asm__(".extern D_L19_001DE910, 4");
__asm__(".extern D_L19_001DE914, 4");
__asm__(".extern D_L19_001DE918, 4");
__asm__(".extern D_L19_001DE91C, 4");
__asm__(".extern D_L19_001DE920, 4");
__asm__(".extern D_L19_001DE924, 4");
__asm__(".extern D_L19_001DE928, 4");
extern s32 D_L19_001DE908;
extern s32 D_L19_001DE90C;
extern f32 D_L19_001DE910;
extern f32 D_L19_001DE914;
extern f32 D_L19_001DE918;
extern f32 D_L19_001DE91C;
extern f32 D_L19_001DE920;
extern f32 D_L19_001DE924;
extern f32 D_L19_001DE928;
extern V4_3C41F0 D_L19_001E2080;
extern V4_3C41F0 D_001A4EC0;
extern u8 *D_L19_0021EED8[];
extern f32 func_L01_00443A18(f32, f32);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038D890(void *, f32, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern u8 *func_L01_004708C8(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);

/* Impact effect at a point: sparks thrown within 60 degrees of the direction to the camera,
   puffs of dark smoke and two glows. The glows move the caller's point towards the camera as
   they are placed. A non-zero flag picks the lower of two ranges for one glow argument (probably
   its life). The last argument is unused. */
void func_L19_003C41F0(void *position, s32 smoke_count, s32 spark_count, s32 flag, u8 *moby) {
    V4_3C41F0 *point = position;
    V4_3C41F0 axis;
    V4_3C41F0 velocity;
    V4_3C41F0 to_camera;
    V4_3C41F0 spawn;
    V4_3C41F0 offset;
    V4_3C41F0 glow_pos;
    s32 spin;
    s32 k;
    s32 i, j;
    s32 one;
    s32 life;
    f32 size;
    f32 yaw;
    f32 pitch;
    u8 *smoke;
    u8 *smoke_data;
    u8 *glow;

    *(u128_t_3C41F0 *)&axis = 0;
    axis.z = 1.0f;
    axis.w = 1.0f;
    vec_sub_ab(&to_camera, &D_L19_001E2080, point);
    for (i = 0; i < spark_count; i++) {
        {
            spawn = *point;
            spawn.x += func_L01_00443A18(0.0f, 0.05f);
            spawn.y += func_L01_00443A18(0.0f, 0.05f);
            spawn.z += func_L01_00443A18(0.0f, 0.05f);
            spin = func_00382468(2);
            if (spin == 0)
                spin--;
            func_0038D890(&velocity, func_003824E0(-1.0471976f, 1.0471976f), &to_camera, &axis);
            func_0038CF68(&velocity, &velocity, func_003824E0(D_L19_001DE910, D_L19_001DE914) * 0.020000001f);
            velocity.z = func_003824E0(D_L19_001DE918, D_L19_001DE91C) * 0.020000001f;
            func_L01_0046B458((u8 *)&spawn, 0x32, func_003824E0(D_L19_001DE924, D_L19_001DE928), D_L19_001DE928,
                              D_L19_001DE908, 0, spin, &velocity, D_L19_001DE920 * 1.44f, 0);
        }
    }
    for (j = 0; j < smoke_count; j++) {
        {
            func_0038CE20(&spawn, &D_001A4EC0, -(func_003824E0(0.1f, 1.5f) * 0.020000001f));
            k = (s32)func_L01_00443A18(1.0f, 2.0f);
            size = func_003824E0(0.15f, 0.35f) * 210000.0f;
            offset.x = point->x + func_L01_00443A18(0.0f, 0.1f);
            offset.y = point->y + func_L01_00443A18(0.0f, 0.1f);
            offset.z = point->z + func_L01_00443A18(0.0f, 0.1f);
            smoke = func_L01_004669B0(&offset, 0.0f, 1.0f, 1.01f, size, k, &spawn, 0x7F202020, 0);
            if (smoke != 0) {
                *(s16 *)(smoke + 0xA) = 0x4B;
                smoke_data = smoke + 0x20;
                smoke[0x3] = 0x44;
                smoke[0x9] = 0x44;
                *(f32 *)(smoke_data + 0x1C) = 4.0f;
                *(s32 *)(smoke_data + 0x4) = 3;
                smoke_data[0xA] = 0x30;
                smoke_data[0xB] = smoke[0xA];
            }
        }
    }
    one = 1;
    for (j = 0; j < 2; j++) {
        pitch = func_003824E0(-0.9599311f, -1.3962634f);
        yaw = func_00382538();
        func_00382760(&spawn, func_003824E0(0.0f, 0.5f) * 0.020000001f, yaw, pitch);
        vec_sub_ab(&offset, &D_L19_001E2080, point);
        func_0038CF68(&offset, &offset, 0.3f);
        vec_add_ba(point, point, &offset);
        size = func_003824E0(20000.0f, 75000.0f);
        glow_pos.x = point->x + func_L01_00443A18(0.0f, 0.02f);
        glow_pos.y = point->y + func_L01_00443A18(0.0f, 0.02f);
        glow_pos.z = point->z + func_L01_00443A18(0.01f, 0.05f);
        if (flag)
            glow = func_L01_004708C8(&glow_pos, &spawn, D_L19_001DE908, D_L19_001DE90C, size, 0.1f, func_00382498(8, 0x11), 1, 1, -1, one);
        else
            glow = func_L01_004708C8(&glow_pos, &spawn, D_L19_001DE908, D_L19_001DE90C, size, 0.1f, func_00382498(0x15, 0x32), 1, 1, -1, one);
        if (glow != 0)
            glow[2] = D_L19_0021EED8[0x16C / 4][1];
    }
}
/* localdecomp:end func_L19_003C41F0 */
