#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct V_003A8330 {
    f32 x, z, y, w;
} __attribute__((aligned(16))) V_003A8330;

/* localdecomp:start func_L08_003AA088 */
typedef struct S_003AA088 {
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
} S_003AA088;

typedef struct T_003AA088 {
    u128_t pos;
    s32 color_timer;
    s32 i14;
    s32 fuse_timer;
    s32 pad1C;
    f32 damage;
    s32 pad24;
    f32 gravity;
} T_003AA088;

extern S_003AA088 *func_003C24B0(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_003C7C38(S_003AA088 *);
extern s32 D_L08_001DE2B0;
__asm__(".extern D_L08_001DE2B0, 4");
extern s32 D_L08_001DE2A8;
__asm__(".extern D_L08_001DE2A8, 4");

/* Spawns a thrown explosive (moby class 0x1A98) at a position with a velocity, random
   orientation and the given owner, which its collision ignores. f12 is probably its damage and
   f13 its gravity. Returns the moby, or 0 if none was free. */
S_003AA088 *func_L08_003AA088(u8 *position, u8 *velocity, u8 *owner, f32 damage, f32 gravity) {
    S_003AA088 *moby = func_003C24B0(0x1A98, 0x80);
    T_003AA088 *pvars;

    if (moby != 0) {
        moby->b30 = 0xFF;
        moby->h32 = 0x1FF;
        moby->h34 |= 0x2000;
        moby->b31 = 1;
        moby->b23 = 0x70;
        moby->state = 0;
        pvars = (T_003AA088 *)moby->p68;
        moby->f2C = *(f32 *)(moby->p24 + 0x24) * 0.35f;
        if (owner != 0) {
            moby->pB8 = owner;
        }
        moby->pos = *(u128_t *)position;
        *(u128_t *)pvars = *(u128_t *)velocity;
        pvars->color_timer = (D_L08_001DE2B0 * 5 + 2) / 6;
        pvars->fuse_timer = D_L08_001DE2A8;
        pvars->gravity = gravity;
        pvars->damage = damage;
        pvars->i14 = 0;
        moby->rot[0] = func_003824E0(-3.14159274f, 3.14159274f);
        moby->rot[1] = func_003824E0(-3.14159274f, 3.14159274f);
        moby->rot[2] = func_003824E0(-3.14159274f, 3.14159274f);
        moby->fFC = 0;
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L08_003AA088 */
