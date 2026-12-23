#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct V_003A8330 {
    f32 x, z, y, w;
} __attribute__((aligned(16))) V_003A8330;

/* localdecomp:start func_L08_003AA088 */
typedef struct ThrownExplosiveSpawnMoby {
    u8 pad0[0x10];
    u128_t pos;
    u8 state;
    u8 pad21[2];
    u8 b23;
    u8 *p24;
    u8 pad28[4];
    f32 f2C;
    u8 b30;
    u8 b31;
    u16 h32;
    u16 h34;
    u8 pad36[0x68 - 0x36];
    u8 *p68;
    u8 pad6C[0xB8 - 0x6C];
    u8 *pB8;
    u8 padBC[0xF0 - 0xBC];
    f32 rot[3];
    s32 fFC;
} ThrownExplosiveSpawnMoby;

typedef struct ThrownExplosiveVars {
    u128_t pos;
    s32 color_timer;
    s32 i14;
    s32 fuse_timer;
    s32 pad1C;
    f32 damage;
    s32 pad24;
    f32 gravity;
} ThrownExplosiveVars;

extern ThrownExplosiveSpawnMoby *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_update_bounds(ThrownExplosiveSpawnMoby *);
extern s32 thrown_explosive_tint_frames;
__asm__(".extern D_L08_001DE2B0, 4");
extern s32 thrown_explosive_fuse_frames;
__asm__(".extern D_L08_001DE2A8, 4");

/* Spawns a thrown explosive (moby class 0x1A98) at a position with a velocity, random
   orientation and the given owner, which its collision ignores. f12 is probably its damage and
   f13 its gravity. Returns the moby, or 0 if none was free. */
ThrownExplosiveSpawnMoby *thrown_explosive_spawn(u8 *position, u8 *velocity, u8 *owner, f32 damage, f32 gravity) {
    ThrownExplosiveSpawnMoby *moby = moby_spawn(0x1A98, 0x80);
    ThrownExplosiveVars *pvars;

    if (moby != 0) {
        moby->b30 = 0xFF;
        moby->h32 = 0x1FF;
        moby->h34 |= 0x2000;
        moby->b31 = 1;
        moby->b23 = 0x70;
        moby->state = 0;
        pvars = (ThrownExplosiveVars *)moby->p68;
        moby->f2C = *(f32 *)(moby->p24 + 0x24) * 0.35f;
        if (owner != 0) {
            moby->pB8 = owner;
        }
        moby->pos = *(u128_t *)position;
        *(u128_t *)pvars = *(u128_t *)velocity;
        pvars->color_timer = (thrown_explosive_tint_frames * 5 + 2) / 6;
        pvars->fuse_timer = thrown_explosive_fuse_frames;
        pvars->gravity = gravity;
        pvars->damage = damage;
        pvars->i14 = 0;
        moby->rot[0] = rand_range(-3.14159274f, 3.14159274f);
        moby->rot[1] = rand_range(-3.14159274f, 3.14159274f);
        moby->rot[2] = rand_range(-3.14159274f, 3.14159274f);
        moby->fFC = 0;
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L08_003AA088 */
