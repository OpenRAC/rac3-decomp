#include "common.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"

typedef struct {
    void (*f0)(u8 *);
    void (*f4)(u8 *);
} TurretHandlerIface;
typedef struct {
    s32 a;
    f32 b;
    s32 c;
    f32 d;
} Src_3D1EB8;

typedef struct {
    u8 pad0[0x19E0];
    u8 *f19E0;
    u8 pad19E4[0x25C0 - 0x19E4];
    s32 f25C0;
} TurretHeroView;
typedef struct {
    u8 pad0[0x140];
    s32 f140;
    u8 pad144[0x160 - 0x144];
    u8 f160[0x1C8 - 0x160];
    f32 f1C8;
    u8 pad1CC[0x1E0 - 0x1CC];
    u8 f1E0[0x240 - 0x1E0];
    f32 f240;
    u8 pad244[0x274 - 0x244];
    f32 f274;
    f32 f278;
} TurretAimVars;

/* declared by functions of L12_003D2E60.c, which this file was cut from */
extern void turret_l12_destroy(u8 *, u8 *, s32);

/* localdecomp:start func_L12_003D3538 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003D3538;
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_break_apart(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                              f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern void moby_killed(void *, s32, s32);
extern u8 zero_vector[];

/* Kills the turret. With flag set it first spawns an explosion, plays a sound and throws debris. */
void turret_l12_destroy(u8 *moby, u8 *pvars, s32 explode) {
    V_003D3538 pos;

    if (explode) {
        pos = *(V_003D3538 *)(moby + 0x10);
        pos.z += *(f32 *)(pvars + 0x40);
        explosion_spawn(&pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2,
                          *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24), 0.0f, 0.0f, 2.0f,
                          1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                          0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_play_sound(1, 0, moby);
        moby_break_apart(moby, 0x1F, zero_vector, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f,
                          0xFF, -1.0f, -1.0f, 0xB4, 0);
    }
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L12_003D3538 */
