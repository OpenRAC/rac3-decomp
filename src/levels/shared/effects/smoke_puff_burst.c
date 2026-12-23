#include "common.h"

/* localdecomp:start func_L41_0041B350 */
__asm__(".extern D_00241120, 16");
extern s32 *D_00241120;
extern s32 D_L41_002412DC;
__asm__(".extern D_L41_00247700, 4");
__asm__(".extern D_L41_002476FC, 4");
extern s32 D_L41_00247700;
extern s32 D_L41_002476FC;
extern u8 *D_L41_0029B21C[];
extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_00443B88(f32 *, f32, f32);
extern f32 func_L39_005B4410(f32, f32);
extern s32 func_L39_005B4398(s32);
extern s32 func_L39_005B43C8(s32, s32);

/* smoke_puff_burst: spawns count sprite particles (smoke or dust) at a moby, each with a random
   velocity, size and life, and a color that depends on the current map. With 3 or more local
   players it spawns a third as many. size_gain is the growth of the sprite, size_min/max its
   size range, speed_min/max the speed range and rise_min/max the upward speed range. */
void func_L41_0041B350(void *moby, s32 count, f32 size_gain, f32 size_min, f32 size_max, f32 speed_min, f32 speed_max, f32 rise_min, f32 rise_max) {
    f32 velocity[4];
    s32 i;
    u8 *particle;
    s32 colour;
    f32 size;
    f32 k;

    s32 spawn_count = count;
    if (*D_00241120 >= 3) {
        spawn_count = count / 3;
    }
    count = spawn_count;
    i = 0;
    if (count > i) do {
        k = 0.020000001f;
        func_L01_00443B88(velocity, speed_min * k, speed_max * k);
        velocity[2] = func_L39_005B4410(rise_min, rise_max) * k;
        k = 0.0f;
        size = func_L39_005B4410(size_min, size_max);
        colour = func_L39_005B4398(3) != 0 ? D_L41_00247700 : D_L41_002476FC;
        switch (D_L41_002412DC) {
        case 0x2A:
        case 0x34:
            colour = func_L39_005B4398(3) != 0 ? 0x273538 : 0x263438;
            break;
        case 0x29:
        case 0x2D:
        case 0x33:
        case 0x37:
            colour = func_L39_005B4398(3) != 0 ? 0x282720 : 0x272418;
            break;
        }
        particle = func_L01_004713C8(moby, velocity, (func_L39_005B43C8(0x5A, 0x96) * 5 + 2) / 6, colour, -2, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, size_gain * 0.00040000002f, 0);
        if (particle != 0) {
            u8 b = D_L41_0029B21C[0][func_L39_005B4398(3) + 0xA];
            particle[3] = 0x44;
            particle[2] = b;
        }
        i++;
    } while (i < count);
}
/* localdecomp:end func_L41_0041B350 */

/* localdecomp:start func_L41_0041B578 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) GeV4;
typedef struct { u8 pad0[0x2C]; f32 f2C; } GePart;
__asm__(".extern D_L41_0024824C, 4");
extern f32 D_L41_0024824C;
extern f32 func_L39_005B44C8(void);
extern void func_00382760(GeV4 *, f32, f32, f32);
extern GePart *func_L01_003298C8(void *, GeV4 *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
/* debris_chunk_spawn: spawns one debris chunk (debris_spawn) at a moby, thrown in a random
   upward direction, with a life of 100 to 125 and a random size factor between lo and hi. scale
   multiplies its speed. Does nothing with 3 or more local players. */
void func_L41_0041B578(void *moby, f32 scale, f32 lo, f32 hi) {
    GeV4 velocity;
    GePart *chunk;
    s32 flag;
    f32 speed;
    f32 yaw;

    if (*D_00241120 >= 3) {
        return;
    }
    flag = 0;
    speed = func_L39_005B4410(10.0f, 20.0f) * 0.020000001f * scale;
    yaw = func_L39_005B44C8();
    func_00382760(&velocity, speed, yaw, func_L39_005B4410(0.43633232f, 0.7853982f));
    if (func_L39_005B4398(3) != 0 && D_L41_0024824C < 0.8f) {
        flag = 1;
    }
    chunk = func_L01_003298C8(moby, &velocity, func_L39_005B43C8(100, 125), 3, flag, 0x80808080, 0, 1, 0x32, 0x78, 1.0f, 14.6f);
    if (chunk != 0) {
        chunk->f2C *= func_L39_005B4410(lo, hi);
    }
}
/* localdecomp:end func_L41_0041B578 */

/* localdecomp:start func_L41_0041B6F0 */
typedef int u128_41B6F0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_41B6F0;

extern f32 func_L39_005B4410(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L39_005C5FC8(void *, void *, s32, s32, s32, s32, s32, s32);

extern s32 D_L01_001DC020;
__asm__(".extern D_L01_001DC020, 4");
extern f32 D_L01_001DC024;
__asm__(".extern D_L01_001DC024, 4");
extern f32 D_L01_001DC028;
__asm__(".extern D_L01_001DC028, 4");
extern f32 D_L01_001DC02C;
__asm__(".extern D_L01_001DC02C, 4");
extern f32 D_L01_001DC030;
__asm__(".extern D_L01_001DC030, 4");
extern f32 D_L01_001DC034;
__asm__(".extern D_L01_001DC034, 4");
extern s32 D_L01_001DC014;
__asm__(".extern D_L01_001DC014, 4");
extern s32 D_L01_001DC018;
__asm__(".extern D_L01_001DC018, 4");
extern s32 D_L01_001DC01C;
__asm__(".extern D_L01_001DC01C, 4");

extern s32 *D_00241120;
extern s32 D_L41_002412DC;
/* spark_burst_emit: emits sparks from a moby, as many as the tuning count D_L01_001DC020 (a
   fifth with 3 or more players), each in a random direction and in the map's color pair. Maps
   0x2D and 0x37 use a paler pair and skip every other spark. */
void func_L41_0041B6F0(void *moby) {
    V4_41B6F0 dir;
    V4_41B6F0 raw;
    s32 i;
    s32 n;
    s32 flag;
    s32 colour_a;
    s32 colour_b;

    flag = 0;
    if (D_L41_002412DC == 0x2D || D_L41_002412DC == 0x37) {
        colour_a = 0x7FE9D09F;
        colour_b = 0xE9D09F;
        flag = 1;
    } else {
        colour_a = 0x7F325C66;
        colour_b = 0x4C6C74;
    }
    n = D_L01_001DC020;
    if (*D_00241120 >= 3) {
        n = n / 5;
    }
    for (i = 0; i < n; i++) {
        if (flag == 0 || (i & 1) != 0) {
            *(u128_41B6F0 *)&raw = 0;
            raw.x = func_L39_005B4410(D_L01_001DC028, D_L01_001DC02C);
            raw.y = func_L39_005B4410(D_L01_001DC028, D_L01_001DC02C);
            raw.z = func_L39_005B4410(D_L01_001DC030, D_L01_001DC034);
            *(u128_41B6F0 *)&dir = *(u128_41B6F0 *)&raw;
            func_0038CF68(&dir, &dir, D_L01_001DC024 * 0.020000001f);
            func_L39_005C5FC8(moby, &dir, colour_a, colour_b, D_L01_001DC014, D_L01_001DC018, D_L01_001DC01C, 0);
        }
    }
}
/* localdecomp:end func_L41_0041B6F0 */
