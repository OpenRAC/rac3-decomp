#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L03_003A1EB0 (src/levels/shared/L03_003A1D48.c). */
#include "common.h"
extern s32 func_0037E1D8(s32);
extern f32 func_0037E250(f32, f32);
extern void flame_burst_spawn_us(void *);

/* localdecomp:start func_L03_003A06C8 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003A1EB0;

typedef struct {
    u8 pad0[0x164];
    u8 *sounds;
} ParticleTextureTable;
extern ParticleTextureTable particle_texture_lists_l03_us;
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
extern void func_0037E4B8(void *, f32, f32, f32);
extern void func_003BF6A8(void *, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

void flame_burst_spawn_us(void *arg) {
    V4_003A1EB0 *origin = arg;
    V4_003A1EB0 pos;
    V4_003A1EB0 vel;
    s32 n;
    s32 i;
    s32 spin;
    s32 life;
    u8 tint;
    f32 speed;
    f32 heading;
    f32 elevation;
    f32 size;
    u8 *p;

    n = func_0037E208(1, 3);
    for (i = 0; i < n; i++) {
        pos = *origin;
        func_003BF6A8(&pos, 0.3f);
        tint = 0;
        speed = func_0037E250(3.0f, 5.5f) * 0.0166666675f;
        heading = func_0037E2A8();
        elevation = func_0037E250(1.0471976f, 3.1415927f);
        func_0037E4B8(&vel, speed, heading, elevation);
        spin = func_0037E1D8(2) == 0 ? 3 : 0xFD;
        life = (func_0037E208(20, 40));
        size = func_0037E250(0.25f, 0.75f) * 210000.0f;
        p = particle_spawn_flame(&pos, &vel, life, 0x808020, spin, 0x7F, 0, size, size, 0.00272222236f, 0);
        if (p != 0) {
            p[2] = particle_texture_lists_l03_us.sounds[0];
            tint = p[8] + 0x20;
        }
        size *= 0.3f;
        p = particle_spawn_flame(&pos, &vel, life, 0xFFFFFF, spin, 0x7F, 0x40, size, size, 0.00272222236f, 0);
        if (p != 0) {
            p[8] = tint;
            p[2] = particle_texture_lists_l03_us.sounds[0];
        }
    }
}
/* localdecomp:end func_L03_003A06C8 */
