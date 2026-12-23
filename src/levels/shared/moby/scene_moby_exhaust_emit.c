#include "common.h"

typedef struct { u8 pad[0x34]; s32 frame; } S_Game;
typedef struct { u8 pad[0xB0]; } S_Rec;

/* localdecomp:start func_L10_00407268 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00407268;

extern V4_00407268 D_L10_001E1B60[];
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
extern void func_003C4C18(void *, f32);

/* Draws two billboards of different size and color at joint 0 of the moby, shifted 2 units
   against the vector at D_L10_001E1B60; probably the glow of an engine nozzle. */
void func_L10_00407268(void *moby) {
    V4_00407268 joint[4];
    V4_00407268 pos;

    func_003C2EC0(moby, 0, joint);
    func_0038CF68(&pos, D_L10_001E1B60, -2.0f);
    vec_add_ab(&pos, &pos, &joint[3]);
    func_003D9508(&pos, 0xB, 0x80404080, 1, func_003824E0(1.7f, 1.9f), 0.08f, 0.0f);
    func_003C4C18(&pos, 0.3f);
    func_003D9508(&pos, 0xB, 0x80001080, 1, func_003824E0(0.9f, 1.0f), 0.08f, 0.0f);
}
/* localdecomp:end func_L10_00407268 */

/* localdecomp:start func_L10_00407378 */
#include "vu0.h"

typedef struct {
    s16 h30;
    s16 h32;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    s32 i44;
    s32 i48;
    s32 n4C;
} S_00407378;

extern vu0_q D_L10_001D6C20 __attribute__((section(".sdata")));
__asm__(".extern D_L10_001D6C20, 8");
extern f32 D_L10_001D6C2C;
extern S_00407378 D_L10_001D6C30;
typedef struct { u8 pad[0x188]; u8 *p188; } G_00407378;
extern G_00407378 D_L10_0021EB98;
typedef struct { u8 pad[0x1A0]; u8 *a[1]; } T_00407378;
extern T_00407378 D_L10_001E5F00;
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038D028(void *, void *, void *);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4098(void *, void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_00404808(void *, void *);
extern void func_L10_00407268_00407378(void);

/* from func_L20_003F53A8 */
/* Emits a trail of exhaust particles behind the scene moby at moby_index, spread between the
   nozzle position of the last frame and the current one (D_L10_001D6C2C = 9999 restarts the
   trail). scale sizes the particles; a non-zero draw_glow also queues the nozzle glow draw. */
void func_L10_00407378(s32 moby_index, f32 scale, s32 draw_glow) {
    vu0_v4 offset;
    vu0_v4 zero_offset;
    vu0_v4 backward;
    S_00407378 config;
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 nozzle;
    vu0_v4 world_offset;
    vu0_v4 joint[4];
    u8 *moby;
    u8 *particle;
    s32 i;

    moby = D_L10_001E5F00.a[moby_index];
    if (moby == 0) {
        return;
    }
    if (D_L10_001D6C2C == 9999.0f) {
        D_L10_001D6C20 = *(vu0_q *)(moby + 0x10);
        D_L10_001D6C2C = 0.0f;
    }
    *(vu0_q *)&offset = 0;
    offset.y = -2.0f;
    *(vu0_q *)&backward = 0;
    backward.y = 1.0f;
    *(vu0_q *)&zero_offset = 0;
    config = D_L10_001D6C30;
    func_003C2EC0(moby, 0, joint);
    func_0038D028(&world_offset, &offset, joint);
    vec_add_ab(&nozzle, &world_offset, &joint[3]);
    func_0038D028(&world_offset, &zero_offset, joint);
    qzero(&velocity);
    func_0038D028(&velocity, &backward, joint);
    func_0038CF68(&velocity, &velocity, func_003824E0(config.f40, config.f3C));
    for (i = 0; i < config.n4C; i++) {
        func_003C4098(&pos, &D_L10_001D6C20, &nozzle, (f32)i / (f32)config.n4C);
        particle = func_L01_00475C60(&pos, &velocity, func_00382498(config.h32, config.h30), 0, config.i44, config.i48,
                              (s32)(scale * (config.f34 + func_003824E0(0.0f, 0.1f)) * 210000.0f),
                              (s32)(scale * config.f38 * 210000.0f), 0.0f, 1);
        if (particle != 0) {
            particle[9] = 0xF2;
            particle[2] = D_L10_0021EB98.p188[4];
        }
    }
    D_L10_001D6C20 = *(vu0_q *)&nozzle;
    if (draw_glow != 0) {
        func_L01_00404808(func_L10_00407268_00407378, moby);
    }
}
/* localdecomp:end func_L10_00407378 */
