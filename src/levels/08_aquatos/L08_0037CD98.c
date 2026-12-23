#include "common.h"

/* localdecomp:start func_L08_0037CD98 */
typedef int Quad_0037CD98 __attribute__((mode(TI)));
typedef struct G_0037CD98 {
    u8 pad00[0x25C0];
    u8 *x25C0;
} G_0037CD98;

extern void func_L01_004450F0(void *, s32, s32);
extern void func_L08_0037CE30(void *);
extern G_0037CD98 D_001A4BE0;

/* Update of a particle emitter moby: on the first frame it copies the orientation of the hero's
   moby, then it emits every frame while the flag at pvars +0x24 is set. */
void func_L08_0037CD98(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    switch (moby[0x20]) {
    case 0:
        func_L01_004450F0(moby, 1, -1);
        moby[0x30] = 0xFF;
        *(Quad_0037CD98 *)(moby + 0xC0) = *(Quad_0037CD98 *)(D_001A4BE0.x25C0 + 0xC0);
        *(Quad_0037CD98 *)(moby + 0xD0) = *(Quad_0037CD98 *)(D_001A4BE0.x25C0 + 0xD0);
        *(Quad_0037CD98 *)(moby + 0xE0) = *(Quad_0037CD98 *)(D_001A4BE0.x25C0 + 0xE0);
        break;
    case 1:
        if (*(s32 *)(pvars + 0x24) != 0) {
            func_L08_0037CE30(moby);
        }
        break;
    }
}
/* localdecomp:end func_L08_0037CD98 */

/* localdecomp:start func_L08_0037CE30 */
#include "vu0.h"

typedef struct V_0037CE30 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0037CE30;

extern u8 *D_L08_0021EBA0[];

extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_00382498(s32, s32);
extern void func_0038D000(void *, void *, void *);
extern u8 *func_L01_0046C470(void *, void *, u32, s32, f32, s32, s32, s32, s32);

/* On one frame in N (N at pvars +0x20), spawns a drifting particle at a random point of a disc
   around the moby, moving along its axes. Speed, radius, size and lifetime are each drawn from a
   min/max pair in pvars. */
void func_L08_0037CE30(void *moby_ptr) {
    u8 *moby = moby_ptr;
    V_0037CE30 position;
    V_0037CE30 velocity;
    u8 *pvars;
    u8 *particle;
    f32 angle;
    f32 radius;
    f32 size;
    s32 lifetime;
    s32 vis;

    pvars = *(u8 **)(moby + 0x68);
    if (func_00382468(*(s32 *)(pvars + 0x20)) != 0) {
        return;
    }
    qzero(&velocity);
    velocity.z = func_003824E0(*(f32 *)pvars, *(f32 *)(pvars + 4)) * 0.020000001f;
    func_0038D000(&velocity, &velocity, moby + 0xC0);
    angle = func_00382538();
    radius = func_003824E0(*(f32 *)(pvars + 0x18), *(f32 *)(pvars + 0x1C));
    position.x = func_0038D098(angle) * radius;
    position.y = func_0038D0B0(angle) * radius;
    position.z = 0.0f;
    func_0038D000(&position, &position, moby + 0xC0);
    vec_add_ba(&position, &position, moby + 0x10);
    lifetime = ((func_00382498(*(s32 *)(pvars + 0x10), *(s32 *)(pvars + 0x14)) * 5) + 2) / 6;
    size = func_003824E0(*(f32 *)(pvars + 8), *(f32 *)(pvars + 0xC));
    particle = func_L01_0046C470(&position, &velocity, 0x4F808080, lifetime, size, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
    if (particle != 0) {
        particle[2] = *D_L08_0021EBA0[0];
        particle[9] = ((*(s32 *)(pvars + 0x28) >> 5) << 4) + 4;
    }
}
/* localdecomp:end func_L08_0037CE30 */
